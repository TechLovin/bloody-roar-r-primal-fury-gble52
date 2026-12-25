/* 0x800B083C-0x800B3848. Original file name unknown; boundaries from constant pools. */
#include "common.h"

extern u8 lbl_80200009;
extern f32 PSVECMag(void *);
typedef struct N12B8 { u8 pad0[4]; struct N12B8 *next; struct N12B8 *f8; u8 padC[4]; struct N12B8 *child; } N12B8;

static inline f32 absBits(f32 x) {
    *(u32 *)&x &= 0x7FFFFFFF;
    return x;
}

extern f32 PSVECMag(void *);
extern void PSMTXConcat(void *, void *, void *);
extern f32 PSVECMag(void *);
extern f32 lbl_802011BC;
extern void PSMTXConcat(void *, void *, void *);
typedef struct { u8 pad0[4]; f32 f4, f8, fC, f10, f14, f18; u8 pad1c[8]; u32 f24; u8 pad28[0x2C]; f32 f54, f58; } Blk_801A8C74;
extern f32 PSVECMag(void *);
extern f32 lbl_802011B8;

static inline f32 fabs_bits(f32 v) {
    *(u32 *)&v &= 0x7FFFFFFF;
    return v;
}

extern u16 inputMapButtons(void *, s32);
typedef struct BufState { u32 flags; u32 *data; s32 count; u16 hi; u16 lo; s32 pos; s32 rem; } BufState;
typedef struct Unk911F8 { struct Unk911F8 *prev; struct Unk911F8 *next; s32 a; u32 flags; s32 (*cb)(void); } Unk911F8;
typedef struct LblEnt { f32 v0, v1, v2, v3; } LblEnt;
typedef struct LblObj { s32 state; s16 unk4; u16 flags; u16 unk8; u8 unkA; u8 unkB; s16 unkC; u16 unkE; LblEnt e[4]; } LblObj;
typedef struct LblObjB { s32 state; s16 unk4; u16 flags; u16 unk8; u8 unkA; u8 unkB; u16 unkC; u16 unkE; LblEnt e[4]; } LblObjB;
typedef struct Node800B { u8 pad0[8]; struct Node800B *next; u8 padC[4]; struct Node800B *child; } Node800B;
void spriteBeginCentered(s16 arg0, s32 arg1);
void spriteCurSetPos(s16 arg0, s16 arg1);
void spriteCurSetSize(s16 arg0, s16 arg1);
void spriteCurClear(void);
typedef struct Seq800B { u32 flags; u32 *data; s32 count; u16 wait; u16 val; s32 last; s32 idx; } Seq800B;
typedef struct Blk { struct Blk *a; struct Blk *b; s32 size; s32 c; } Blk;
extern u8 lbl_8020000A;
extern s32 HSD_LObjLoadDesc(void *);
extern u32 lbl_801A8C34[];
extern f32 *lbl_801FF46C;
extern char lbl_801A8760[];
extern int heapAlloc();
extern s16 lbl_801AA1F8[];
extern void HSD_JObjAnimAll(void *);
s32 mathAtan2(f32 x, f32 y);
extern f32 *lbl_801FF46C;
extern f32 *lbl_801FF46C;
extern s16 lbl_801AA188[];
void frameDraw(void);
int heapAlloc();
void taskRun(void *arg0);
void taskDelete();
void padUpdate(void);
extern s32 HSD_JObjLoadJoint(s32);
extern void *HSD_JObjGetDObj(void);
extern u8 lbl_801AA6A0[];
extern u8 lbl_801AA6A0[];
extern s16 lbl_801AA188[];
extern void fadeSetFlags(s16);
extern u8 lbl_801A8C74[];
extern void fadeStart(s16, u16);
extern void fadeFromTo(u32, f32, f32, f32);
extern f32 PSVECMag(void *);
u16 inputMapButtons(void *p, s32 arg1);
f32 PSVECMag(void *);
void fightCamOrbit(s32 arg0, f32 farg0, f32 farg1);
void fightCamDolly(s32 arg0, f32 farg0, f32 farg1);
void fightCamPan(s32 arg0, f32 farg0, f32 farg1);
extern s32 camGetAngleY();
s32 camGetAngleY(s32 unused);
typedef struct RunBuf {
    u32 flags;
    u32 *data;
    s32 size;
    u16 count;
    u16 value;
    s32 pos;
    s32 total;
} RunBuf;
extern u8 lbl_80200009;
extern u8 lbl_8020000A;
extern s32 DTKQueueTrack(s32 arg0, Unk911F8 *arg1, u32 arg2, s32 (*arg3)(void));
void spriteBeginCentered(s16 arg0, s32 arg1);
void spriteCurFlagsOr(s32 a);
void spriteCurSetScale(f32 farg0);
void spriteCurSetRotZ(f32 farg0);
extern s32 objListLoadJObj();
extern void taskDelete();
void fadeStart(s16, u16);
void fadeSetHold(s16);
void fadeTo(u32, f32, f32);
void fadeFromTo(u32, f32, f32, f32);
void fadeSetLayer(s8);
void fadeFlagsOr(s32);
u8 fadeGetDone(void);
u16 fadeGetHold(void);
extern void mtxGetTrans(void *, void *);
extern s32 jobjGetMtx(s32);
extern s32 padAdjustWrapV(s32 *, s32, s32);
extern s32 padSetFlagOnPress(u32 *, u32, u32);
extern s32 padClearFlagOnPress(u32 *, u32, u32);
extern s32 testMenuDraw(u8 *);
extern void testCamSetTarget(void *, void *);
extern void testCamControl(s32, s32);
extern void testMenuInit(s32 *, s32, s16, s16);
extern s32 padAdjustWrapH(s32 *, s32, s32);
extern s32 gobjFreeByClass(s32);
extern void fadeRun(void);
void spriteBeginCentered(s16 arg0, s32 arg1);
void spriteCurFlagsOr(s32 a);
void spriteCurSetTexFlags(s8 arg0);
void spriteCurSetPos(s16 arg0, s16 arg1);
void spriteCurSetSize(s16 arg0, s16 arg1);
void spriteCurSetRGB(u8 arg0, u8 arg1, u8 arg2);
void spriteCurSetAlpha(u8 arg0);
void spriteCurSetScale(f32 farg0);
void spriteCurSetRotZ(f32 farg0);
void spriteCurClear(void);
void textFlagsAnd(u32 arg0);
void textFlagsOr(u32 arg0);
extern void fn_800B1104(void);
extern s32 objListLoadCObj(char *, s32, s32);
void primRender(char *arg0);
void mtxGetAxis(void *, u8, void *);
extern void vecZero(f32 *);
extern void PSMTXMultVec(void *, f32 *, f32 *);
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
    f32 truncDecimals(s32, f32);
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

void mtxSwapAxes(void *arg0, void *arg1) {
    extern char lbl_801973C0[];
    void PSMTXConcat(void *, void *, void *);
    PSMTXConcat(arg0, lbl_801973C0, arg1);
}

f32 truncDecimals(u32 arg0, f32 farg0) {
    extern f32 lbl_801973F0[][2];
    u32 i;
    f32 res;
    f64 tmp;
    if (arg0 != 0U) {
        i = arg0 - 1;
        if (i > 7U) {
            i = 7;
        }
        res = (f32) (s32) (farg0 * lbl_801973F0[i][0]) * lbl_801973F0[i][1];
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
    PSMTXMultVec(a, v, out);
}

static inline f32 fn_abs_f32(f32 a) {
    *(u32 *)&a &= 0x7FFFFFFF;
    return a;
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
    PSMTXMultVec(t, v, out);
}

s32 vecNormalize(f32 *arg0, f32 *arg1, u8 arg2) {
    f32 *x = &arg1[0];
    f32 *y;
    f32 *z;
    f32 *out = arg0;
    f32 len;

    if (fabs_bits(arg1[0]) + fabs_bits(*(y = &arg1[1])) + fabs_bits(*(z = &arg1[2]))) {
        len = PSVECMag(arg1);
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
    extern s32 mathAtan2(f32, f32);
    f32 y = arg1[1];
    arg0[1] = 0.0054931640625f * (f32) mathAtan2(arg1[2], y);
    arg0[0] = 0.0054931640625f * (f32) mathAtan2(arg1[0], sqrtf_inline(y * y + arg1[2] * arg1[2]));
    arg0[2] = 0.0f;
    arg0[3] = arg1[3];
}

void vecAngleToDirDeg(f32 *out, f32 *in) {
    extern f32 *lbl_801FF46C;
    f32 *tbl = lbl_801FF46C;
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

s32 jobjGetMtx(s32 arg0) {
    return arg0 + 0x44;
}

void fn_800B1104(void) {

}

void gobjAnimAll(u8 *p) {
    extern u8 lbl_80200009;
    extern u8 lbl_8020000A;
    u8 t = p[6];
    if (t == lbl_80200009) {
        void *q = *(void **)(p + 0x28);
        if (q != 0) {
            HSD_JObjAnimAll(q);
        }
    } else if (t == lbl_8020000A) {
        void *q = *(void **)(p + 0x28);
        if (q != 0) {
            HSD_LObjAnimAll(q);
        }
    }
}

void jobjCountReset(void) {
    extern s32 lbl_801FF758;
    extern s32 lbl_801FF75C;
    extern s32 lbl_801FF760;
    extern s32 lbl_801FF764;
    extern s32 lbl_801FF768;
    lbl_801FF760 = 0;
    lbl_801FF75C = 0;
    lbl_801FF758 = 0;
    lbl_801FF764 = 0;
    lbl_801FF768 = 0;
}

s32 jobjCountGet(s32 arg0) {
    extern s32 lbl_801FF758;
    extern s32 lbl_801FF75C;
    extern s32 lbl_801FF760;
    extern s32 lbl_801FF764;
    switch (arg0) {
    default:
        return lbl_801FF758;
    case 1:
        return lbl_801FF75C;
    case 2:
        return lbl_801FF760;
    case 3:
        return lbl_801FF764;
    }
}

extern s32 lbl_801FF758;
extern s32 lbl_801FF75C;
extern s32 lbl_801FF760;
extern s32 lbl_801FF764;
extern void *lbl_801FF768;
extern s32 *lbl_801FFFEC;
void *jobjFindNth(Node800B *arg0, u32 arg1, s32 arg2) {
    extern s32 lbl_801FF758;
    extern s32 lbl_801FF764;
    extern void *lbl_801FF768;
    if (arg0 == NULL || lbl_801FF768 != NULL) {
        return lbl_801FF768;
    }
    if (lbl_801FF768 == NULL && (u32)lbl_801FF758 == arg1) {
        lbl_801FF768 = arg0;
        return arg0;
    }
    lbl_801FF758 += 1;
    if ((arg0 = (arg0 == NULL) ? NULL : arg0->child) != NULL) {
        lbl_801FF764 += 1;
        while (arg0 != NULL) {
            jobjFindNth(arg0, arg1, arg2);
            arg0 = (arg0 == NULL) ? NULL : arg0->next;
        }
        lbl_801FF764 -= 1;
    }
    return lbl_801FF768;
}

/* debug output, compiled out in the release build */
#define JOBJ_REPORT (void)

#define HSD_OBJ_NOREF ((u16) -1)

typedef struct HSD_Obj {
    /* 0x00 */ void *class_info;
    /* 0x04 */ u16 ref_count;
    /* 0x06 */ u16 ref_count_individual;
} HSD_Obj;

static inline s32 ref_CNT(void *o) {
    if (((HSD_Obj *) o)->ref_count == HSD_OBJ_NOREF) {
        return -1;
    }
    return ((HSD_Obj *) o)->ref_count;
}

static inline N12B8 *HSD_JObjGetChild(N12B8 *jobj) {
    return (jobj == NULL) ? NULL : jobj->child;
}

static inline N12B8 *HSD_JObjGetNext(N12B8 *jobj) {
    return (jobj == NULL) ? NULL : jobj->f8;
}

static inline N12B8 *HSD_DObjGetNext(N12B8 *dobj) {
    return dobj ? dobj->next : NULL;
}

static inline N12B8 *HSD_DObjGetMObj(N12B8 *dobj) {
    return dobj ? dobj->f8 : NULL;
}

static inline void reportRefCount(void *o) {
    if (((HSD_Obj *) o)->ref_count != HSD_OBJ_NOREF) {
        JOBJ_REPORT(((HSD_Obj *) o)->ref_count);
    }
}

static inline void countMObjs(N12B8 *jobj) {
    extern N12B8 *HSD_JObjGetDObj(void *);
    extern s32 lbl_801FF75C;
    extern s32 lbl_801FF760;
    N12B8 *dobj;

    for (dobj = HSD_JObjGetDObj(jobj); dobj != NULL; dobj = HSD_DObjGetNext(dobj)) {
        N12B8 *mobj;

        lbl_801FF75C += 1;
        mobj = HSD_DObjGetMObj(dobj);
        if (mobj != NULL) {
            lbl_801FF760 += 1;
        }
    }
}

static inline void countDObjs(N12B8 *jobj) {
    extern N12B8 *HSD_JObjGetDObj(void *);
    extern s32 lbl_801FF75C;
    N12B8 *dobj = HSD_JObjGetDObj(jobj);

    if (dobj != NULL) {
        lbl_801FF75C += 1;
        for (dobj = HSD_DObjGetNext(dobj); dobj != NULL; dobj = HSD_DObjGetNext(dobj)) {
            lbl_801FF75C += 1;
        }
    }
}

void jobjCountTree(N12B8 *arg0, s32 arg1) {
    extern s32 HSD_JObjGetFlags(void *);
    extern void strcatFlagNames(void *, s32, s32);
    extern s32 lbl_80197350[];
    typedef struct { u8 d[0x100]; } Blk;
    extern Blk lbl_8017A208;
    extern s32 lbl_801FF758;
    extern s32 lbl_801FF764;

    if (arg0 == NULL) return;
    lbl_801FF758 += 1;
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
        Blk buf = lbl_8017A208;
        s32 names;
        countDObjs(arg0);
        names = lbl_80197350[0];
        strcatFlagNames(&buf, names, HSD_JObjGetFlags(arg0));
        break;
    }
    case 0xFF:
        countMObjs(arg0);
        break;
    }
    if ((arg0 = HSD_JObjGetChild(arg0)) != NULL) {
        lbl_801FF764 += 1;
        for (; arg0 != NULL; arg0 = HSD_JObjGetNext(arg0)) {
            jobjCountTree(arg0, arg1);
        }
        lbl_801FF764 -= 1;
    }
}

s32 gobjFreeList(u8 arg0) {
    extern s32 *lbl_801FFFEC;
    s32 n = 0;
    s32 v;
    while ((v = lbl_801FFFEC[arg0]) != 0) {
        HSD_GObjFree(v);
        n++;
    }
    return n;
}

s32 gobjFreeByClass(s32 arg0) {
    extern void HSD_GObjFree();
    extern s32 gobjFind(s32);
    s32 n = 0;
    while (gobjFind(arg0) != 0) {
        HSD_GObjFree();
        n++;
    }
    return n;
}

void strcatFlagNames(s32 arg0, s32 *arg1, u32 arg2) {
    extern void strcat(s32, void *);
    extern char lbl_801FED08;
    u8 i;
    u8 first = 0;
    u8 bit = 1;
    for (i = 0; i < 0x20; i++) {
        if (arg2 & bit) {
            if (first) {
                strcat(arg0, &lbl_801FED08);
            }
            strcat(arg0, (void *)arg1[i]);
            first = 1;
        }
        bit <<= 1;
    }
}

void testMenuInit(s32 *p, s32 arg1, s16 arg2, s16 arg3) {
    extern f32 lbl_802011B8;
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
    p[41] = arg1;
}

s32 padAdjustWrapV(s32 *arg0, s32 arg1, s32 arg2) {
    u32 flags = lbl_801A8C34[8];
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
    u32 flags = lbl_801A8C34[8];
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
    u32 flags = lbl_801A8C34[8];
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
    u32 f = lbl_801A8C34[8];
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
    if (lbl_801A8C34[10] & m) {
        *p |= v;
        return 1;
    }
    return 0;
}

s32 padClearFlagOnPress(u32 *p, u32 m, u32 v) {
    if (lbl_801A8C34[10] & m) {
        *p &= ~v;
        return 1;
    }
    return 0;
}

s32 padToggleFlagOnPress(u32 *p, u32 m, u32 v) {
    if (lbl_801A8C34[10] & m) {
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
    extern LblObj *lbl_801FF76C;
    if (lbl_801FF76C != NULL) {
        if (arg1 & 0x400) {
            lbl_801FF76C->flags = arg1 & ~0x400;
        } else {
            lbl_801FF76C->flags = arg1 | 0x400;
        }
        lbl_801FF76C->unkA = 0;
        lbl_801FF76C->unkC = arg0;
        textFlagsAnd(-5);
    }
}

void fadeSetHold(s16 arg0) {
    extern void *lbl_801FF76C;
    if ((void *) lbl_801FF76C != NULL) {
        M2C_FIELD(lbl_801FF76C, s16 *, 0xE) = arg0;
    }
}

/* Per-frame step that takes v3 to its target v2 in v0 frames. */
static inline void setEntryStep(LblEnt *e) {
    e->v1 = (e->v2 - e->v3) / e->v0;
}

void fadeTo(u32 arg0, f32 farg0, f32 farg1) {
    extern LblObj *lbl_801FF76C;
    if (lbl_801FF76C != NULL && arg0 < 4U && !(lbl_801FF76C->flags & 0x800)) {
        lbl_801FF76C->unk4 &= ~(1 << arg0);
        lbl_801FF76C->e[arg0].v2 = farg0;
        lbl_801FF76C->e[arg0].v0 = farg1;
        setEntryStep(&lbl_801FF76C->e[arg0]);
        lbl_801FF76C->unkA &= ~(1 << arg0);
    }
}

void fadeFromTo(u32 arg0, f32 farg0, f32 farg1, f32 farg2) {
    extern LblObj *lbl_801FF76C;
    if (lbl_801FF76C != NULL && arg0 < 4U && !(lbl_801FF76C->flags & 0x800)) {
        lbl_801FF76C->unk4 &= ~(1 << arg0);
        lbl_801FF76C->e[arg0].v3 = farg0;
        lbl_801FF76C->e[arg0].v2 = farg1;
        lbl_801FF76C->e[arg0].v0 = farg2;
        setEntryStep(&lbl_801FF76C->e[arg0]);
        lbl_801FF76C->unkA &= ~(1 << arg0);
    }
}

void fadeSetLayer(s8 arg0) {
    extern u8 *lbl_801FF76C;
    u8 *p = lbl_801FF76C;
    if (p != NULL) {
        *(s8 *)(p + 0xB) = arg0;
    }
}

void fadeSetFlags(s16 arg0) {
    extern u8 *lbl_801FF76C;
    u8 *p = lbl_801FF76C;
    if (p != NULL) {
        *(s16 *)(p + 6) = arg0;
    }
}

void fadeFlagsOr(s32 arg0) {
    extern u8 *lbl_801FF76C;
    u8 *p = lbl_801FF76C;
    if (p != NULL) {
        *(u16 *)(p + 6) |= arg0;
    }
}

void fadeFlagsAnd(s32 arg0) {
    extern u8 *lbl_801FF76C;
    u8 *p = lbl_801FF76C;
    if (p != NULL) {
        *(u16 *)(p + 6) &= arg0;
    }
}

s32 fadeFlagsTest(u16 arg0) {
    extern u8 *lbl_801FF76C;
    u8 *p = lbl_801FF76C;
    if (p != NULL) {
        return *(u16 *)(p + 6) & arg0;
    }
    return 0;
}

u8 fadeGetDone(void) {
    extern u8 *lbl_801FF76C;
    u8 *p = lbl_801FF76C;
    if (p != NULL) {
        return *(u8 *)(p + 0xA);
    }
    return 0;
}

extern u8 *lbl_801FF76C;
void taskRun();
u16 fadeGetHold(void) {
    u8 *p = lbl_801FF76C;
    if (p != NULL) {
        return *(u16 *)(p + 0xE);
    }
    return 0;
}

extern u8 *lbl_801FF76C;
void taskRun(void);
void fadeRun(void) {
    extern void taskRun(u8 *);
    extern u8 *lbl_801FF76C;
    if (lbl_801FF76C != NULL) {
        taskRun(lbl_801FF76C);
    }
}

s32 fadeTask(LblObjB *obj, u32 arg1) {
    int i, done;
    if (arg1 != 0) {
        return 0;
    }
    switch (obj->state) {
    case 0:
        if (lbl_801FF76C != 0) {
            taskDelete(obj);
            break;
        }
        lbl_801FF76C = (u8 *)obj;
        obj->unk4 = 0;
        obj->flags = 1;
        obj->unk8 = 0;
        obj->unkA = 0;
        obj->unkB = 7;
        obj->unkC = 0;
        obj->unkE = 0;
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
        if (lbl_801AA1F8[0] == 0 || !(obj->flags & 0x40)) {
            if (obj->unkC != 0) {
                obj->unkC--;
            } else {
                for (i = done = 0; i < 4; i++) {
                    if (obj->e[i].v0 > 0.0f) {
                        obj->e[i].v3 += obj->e[i].v1;
                        obj->e[i].v0 -= 1.0f;
                        if (obj->e[i].v0 <= 0.0f) {
                            obj->e[i].v3 = obj->e[i].v2;
                            done++;
                            obj->unkA |= 1 << i;
                        }
                    } else {
                        done++;
                    }
                }
                if (i == done) {
                    if (obj->flags & 4) {
                        obj->flags |= 1;
                    } else if (obj->unkE != 0) {
                        obj->unkE--;
                        if (obj->unkE == 0) {
                            obj->flags |= 1;
                        }
                    }
                }
            }
        }
        if (!(obj->flags & 0x1000) && obj->unkB != 7) {
            obj->unkB = 7;
        }
        if (obj->flags & 0x400) {
            obj->unk8 |= 1;
            textFlagsOr(4);
        } else {
            obj->unk8 &= ~1;
            textFlagsAnd(-5);
        }
        spriteBeginCentered(0, obj->unkB);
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
        lbl_801FF76C = 0;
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
    extern void fightCamOrbit(s32, f32, f32);
    extern void fightCamDolly(s32, void *, f32, f32, f32);
    extern void fightCamPan(s32, f32, f32);
    s32 obj = arg0;
#define B ((Blk_801A8C74 *)lbl_801A8C74)

    if (arg1 & 1) {
        if (!(B->f24 & 0x10)) {
            fightCamOrbit(obj, B->f4, B->f8);
        } else {
            fightCamPan(obj, 0.5 * B->f4, 0.5 * B->f8);
        }
        if (!(arg1 & 0x10)) {
            f32 t = B->f18 + B->f58;
            fightCamDolly(obj, B, 0.0f, (t - B->f14) - B->f54, t);
        }
    } else {
        if (!(B->f24 & 0x10)) {
            fightCamOrbit(obj, B->fC, B->f10);
        } else {
            fightCamPan(obj, 0.5 * B->fC, 0.5 * B->f10);
        }
        if (!(arg1 & 0x10)) {
            f32 t = B->f18 + B->f58;
            fightCamDolly(obj, B, 0.0f, (t - B->f14) - B->f54, t);
        }
    }
#undef B
}

typedef struct Vec2S {
    s16 x;
    s16 y;
} Vec2S;

/* Texture viewer (debug menu) */
typedef struct TexTest {
    s32 state;
    u32 flags;
    u16 no;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 timer;
    s16 msg;
    u8 pad14[4];
    Vec2S pos;
    Vec2S uv;
    Vec2S size;
    Vec2S ofs;
    f32 rot;
} TexTest;

typedef struct TexInfo {
    u32 unk0;
    u8 pad4[8];
    u32 width;
    u32 height;
    u16 unk14;
} TexInfo;

extern char lbl_80196DD0[];
extern char lbl_801FED0C[8];
extern char lbl_801FED14[8];
extern char lbl_801FED1C[8];
extern char lbl_801FED24[8];
extern char lbl_801FED2C[8];
extern char lbl_801FED34[4];
extern char lbl_801FED38[4];
extern char lbl_801FED3C[8];
extern char lbl_801FED44[4];
extern char lbl_801FED48[4];
extern char lbl_801FED4C[4];
extern char lbl_801FED50[4];
extern u8 lbl_801A8D78[];
s32 dbgPrintf(const char *fmt, ...);
s32 dbgPrintfColor(s32 arg0, const char *fmt, ...);
void dbgSetPos(s32 arg0, s32 arg1, s32 arg2);
void spriteBegin(s32 arg0, s32 arg1);
void spriteCurSetColor(s32 arg0);
void spriteCurSetUV(f32 *arg0);
s32 texIdAdd(u32 arg0, u16 arg1);
s32 txgLoad(char *arg0, s32 arg1);
s32 hostSelectFile(char *arg0, char *arg1, s32 arg2);
s32 dvdSelectFile(char *arg0, char *arg1, s32 arg2);
void fileSelectFree(void);

s32 testTxgTask(TexTest *obj, u32 arg1) {
    extern u32 *texIdFind(u16);
    extern TexInfo *texIdGetTexture(u16, u32);
    extern void spriteBeginCentered(u16, s32);
    extern void spriteCurSetTex(u8, u8, u8);
    extern void spriteCurSetTexFlags(s32);
    extern void spriteCurSetPos(s32, s32);
    extern void spriteCurSetSize(s32, s32);
    char *str = lbl_80196DD0;
    u16 *no = &obj->no;
    s16 *idx = &obj->unkA;
    s16 *pal = &obj->unkC;
    s16 *lod = &obj->unkE;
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
        if (!(lbl_801A8C34[9] & 0x10)) {
            dbgPrintf(str + 0x660, *no, *idx, *pal, *lod);
            if (obj->flags & 1) {
                dbgPrintf(lbl_801FED0C);
            }
            if (obj->flags & 2) {
                dbgPrintf(lbl_801FED14);
            }
            if (obj->flags & 4) {
                dbgPrintf(lbl_801FED1C);
            }
            if (!(obj->flags & 8)) {
                dbgPrintf(lbl_801FED24);
            }
            dbgPrintf(lbl_801FED2C);
            if (uv->x % 8 == 0) {
                dbgPrintfColor(0xFFFF00FF, lbl_801FED34, uv->x);
            } else {
                dbgPrintf(lbl_801FED34, uv->x);
            }
            dbgPrintf(lbl_801FED38);
            if (uv->y % 8 == 0) {
                dbgPrintfColor(0xFFFF00FF, lbl_801FED34, uv->y);
            } else {
                dbgPrintf(lbl_801FED34, uv->y);
            }
            dbgPrintf(lbl_801FED3C);
            if (size->x % 8 == 0) {
                dbgPrintfColor(0xFFFF00FF, lbl_801FED34, size->x);
            } else {
                dbgPrintf(lbl_801FED34, size->x);
            }
            dbgPrintf(lbl_801FED38);
            if (size->y % 8 == 0) {
                dbgPrintfColor(0xFFFF00FF, lbl_801FED34, size->y);
            } else {
                dbgPrintf(lbl_801FED34, size->y);
            }
            dbgPrintf(str + 0x684, *rot);
        } else {
            dbgPrintf(str + 0x694, ofs->x, ofs->y);
            if (obj->flags & 1) {
                dbgPrintf(lbl_801FED0C);
            }
            if (obj->flags & 2) {
                dbgPrintf(lbl_801FED14);
            }
            if (obj->flags & 4) {
                dbgPrintf(lbl_801FED1C);
            }
            if (!(obj->flags & 8)) {
                dbgPrintf(lbl_801FED24);
            }
            dbgPrintf(lbl_801FED44);
        }
        if (*timer != 0) {
            (*timer)--;
            switch (*msg) {
            case 0:
                dbgPrintf(str + 0x6A4, *no);
                break;
            case 1:
                dbgPrintf(str + 0x6BC);
                break;
            case 2:
                dbgPrintf(str + 0x6D0);
                break;
            case 16:
                dbgPrintf(str + 0x6A4, *no);
                break;
            case 17:
                dbgPrintf(str + 0x6BC);
                break;
            case 18:
                dbgPrintf(str + 0x6E4);
                break;
            }
        }
        if (tex != NULL) {
            info = texIdGetTexture(*no, *idx);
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
            if (!(lbl_801A8C34[9] & 0x10)) {
                if (!(obj->flags & 4)) {
                    spriteBegin(0, 4);
                    spriteCurSetPos(uv->x + ofs->x, uv->y + ofs->y);
                    if ((*(u32 *)(lbl_801A8D78 + 0x34) >> 4) & 1) {
                        spriteCurSetColor(0x60);
                    } else {
                        spriteCurSetColor(0xFFFFFF60);
                    }
                    spriteCurSetSize(size->x, size->y);
                    spriteCurClear();
                }
                if (*tex <= *idx) {
                    dbgPrintfColor(0xFF0000FF, lbl_801FED48, *tex);
                } else {
                    dbgPrintf(lbl_801FED48, *tex);
                }
                if (info->unk0 <= *pal) {
                    dbgPrintfColor(0xFF0000FF, lbl_801FED48, info->unk0);
                } else {
                    dbgPrintf(lbl_801FED48, info->unk0);
                }
                if (*lod != 0 && info->unk14 <= *lod) {
                    dbgPrintfColor(0xFF0000FF, lbl_801FED4C, info->unk14);
                } else {
                    dbgPrintf(lbl_801FED4C, info->unk14);
                }
                dbgPrintf(str + 0x6F4, pos->x, pos->y, s0, t0, s1, t1);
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
        if (lbl_801A8C34[9] & 0x10) {
            if (lbl_801A8C34[9] & 0x100) {
                if (lbl_801A8C34[10] & 0x400) {
                    *timer = 0xB4;
                    if (dvdSelectFile(name, lbl_801FED50, 0x10) != 0) {
                        file = txgLoad(name, 0x800);
                        if (file != 0) {
                            for (*no = 1; texIdAdd(file, *no) == 2; (*no)++) {
                            }
                            *msg = 0x10;
                        }
                    } else {
                        *msg = 0x12;
                    }
                } else if (lbl_801A8C34[10] & 0x200) {
                    *timer = 0xB4;
                    if (hostSelectFile(name, lbl_801FED50, 0x10) != 0) {
                        file = txgLoad(name, 0x800);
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
                if (lbl_801A8C34[8] & 8) {
                    ofs->y--;
                } else if (lbl_801A8C34[8] & 4) {
                    ofs->y++;
                }
                if (lbl_801A8C34[8] & 1) {
                    ofs->x--;
                } else if (lbl_801A8C34[8] & 2) {
                    ofs->x++;
                }
                if (lbl_801A8C34[10] & 0x200) {
                    obj->flags ^= 2;
                }
                if (lbl_801A8C34[10] & 0x400) {
                    obj->flags ^= 4;
                }
            }
        } else if (lbl_801A8C34[9] & 0x800) {
            if (lbl_801A8C34[9] & 0x100) {
                if (lbl_801A8C34[8] & 8) {
                    (*idx)--;
                } else if (lbl_801A8C34[8] & 4) {
                    (*idx)++;
                }
                if (lbl_801A8C34[8] & 1) {
                    (*pal)--;
                } else if (lbl_801A8C34[8] & 2) {
                    (*pal)++;
                }
                if (lbl_801A8C34[8] & 0x200) {
                    (*lod)--;
                }
                if (lbl_801A8C34[8] & 0x400) {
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
                if (lbl_801A8C34[8] & 8) {
                    size->y--;
                } else if (lbl_801A8C34[8] & 4) {
                    size->y++;
                }
                if (lbl_801A8C34[8] & 1) {
                    size->x--;
                } else if (lbl_801A8C34[8] & 2) {
                    size->x++;
                }
                if (lbl_801A8C34[10] & 0x400) {
                    obj->flags ^= 1;
                }
                if (lbl_801A8C34[10] & 0x200) {
                    obj->flags ^= 8;
                }
            }
        } else if (lbl_801A8C34[9] & 0x100) {
            if (lbl_801A8C34[8] & 8) {
                pos->y -= 4;
            } else if (lbl_801A8C34[8] & 4) {
                pos->y += 4;
            }
            if (lbl_801A8C34[8] & 1) {
                pos->x -= 4;
            } else if (lbl_801A8C34[8] & 2) {
                pos->x += 4;
            }
            if (lbl_801A8C34[8] & 0x200) {
                *rot -= 0.01f;
            }
            if (lbl_801A8C34[8] & 0x400) {
                *rot += 0.01f;
            }
        } else {
            if (lbl_801A8C34[8] & 8) {
                uv->y--;
            } else if (lbl_801A8C34[8] & 4) {
                uv->y++;
            }
            if (lbl_801A8C34[8] & 1) {
                uv->x--;
            } else if (lbl_801A8C34[8] & 2) {
                uv->x++;
            }
            if (lbl_801A8C34[8] & 0x200) {
                do {
                    (*no)--;
                } while (texIdFind(*no) == NULL);
            }
            if (lbl_801A8C34[8] & 0x400) {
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
    if (alloc != 0) {
        s->data = (u32 *)heapAlloc(lbl_801A8760, size + 4);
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

extern u16 inputMapButtons(void *, s32);
u32 inputMapMirror(BufState *s, char *arg1, s32 arg2) {
    s32 pad[2];
    s32 neg = 0;
    u32 ret = 0;
    s32 t = camGetAngleY(0);
    if (!(s->flags & 0x10)) {
        if ((((t + *(s32 *)(arg1 + 0x18C)) << 16) >> 16) < 0) {
            neg = 0;
        } else {
            neg = 1;
        }
        ret = inputMapButtons(lbl_801AA6A0 + *(s32 *)((char *)s + 4) * 16 + 0x914, arg2);
        if (neg != 0) {
            arg2 = ret & ~3;
            if (ret & 2) arg2 |= 1;
            if (ret & 1) arg2 |= 2;
            ret = arg2;
        }
    }
    return ret;
}

void testCamGXProc(char *arg0) {
    s32 pad[2];
    if (!(*(u16 *)(*(char **)(arg0 + 0x2c) + 6) & 1)) {
        HSD_StateInvalidate(-1);
        if (HSD_CObjSetCurrent(*(s32 *)(arg0 + 0x28)) != 0) {
            gobjRunGXLinks(arg0, 7);
            HSD_CObjEndCurrent();
            primRender(arg0);
            HSD_LObjDeleteCurrentAll(0);
            HSD_FogSet(0);
        }
    }
}

extern u16 lbl_801FF770;
extern s32 lbl_801B0D60[];
void testLightGXProc(char *arg0, u32 arg1) {
    u16 *p = *(u16 **)(arg0 + 0x2c);
    if (arg1 == 0 && !(*p & 1)) {
        lobjAddCurrentAll(*(void **)(arg0 + 0x28));
        HSD_CObjGetCurrent();
        HSD_LObjSetupInit();
    }
}

void objListClear(void) {
    u32 i;
    int k;

    (&lbl_801FF770)[0] = 0;
    (&lbl_801FF770)[1] = 0;
    (&lbl_801FF770)[2] = 0;
    (&lbl_801FF770)[3] = 0;
    for (i = 0; i < 4; i++) {
        s32 *row = &lbl_801B0D60[i * 256];
        for (k = 0; k < 256; k++) {
            row[k] = 0;
        }
    }
}

s32 objListLoadCObj(char *arg0, s32 arg1, s32 arg2) {
    s32 r;
    *(s32 *)(arg0 + 0x18) = arg1;
    *(s32 *)(arg0 + 0x1c) = arg2;
    r = HSD_CObjLoadDesc(arg0);
    if (lbl_801FF770 < 0x80) {
        lbl_801B0D60[lbl_801FF770] = r;
        lbl_801FF770++;
    }
    return r;
}

s32 objListLoadLObj(void) {
    void *u;
    s32 r = HSD_LObjLoadDesc(u);
    if ((&lbl_801FF770)[1] < 0x80) {
        lbl_801B0D60[0x100 + (&lbl_801FF770)[1]] = r;
        (&lbl_801FF770)[1]++;
    }
    return r;
}

void lightDescSet(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    M2C_FIELD(arg0, s32 *, 4) = arg1;
    M2C_FIELD(arg0, s32 *, 0x10) = arg2;
    M2C_FIELD(arg0, s32 *, 0x18) = arg3;
}

s32 objListLoadJObj(void) {
    s32 HSD_JObjLoadJoint();
    s32 r = HSD_JObjLoadJoint();
    if ((&lbl_801FF770)[2] < 0x80) {
        lbl_801B0D60[0x200 + (&lbl_801FF770)[2]] = r;
        (&lbl_801FF770)[2]++;
    }
    return r;
}

u8 testFrameWait(void) {
    s32 HSD_PadGetRawQueueCount();
    void HSD_PerfInitStat();
    void HSD_PerfSetStartTime();
    void HSD_PerfSetTotalTime();
    void hostUpdate();
    extern s16 lbl_801AA188[];
    u8 r;

    if (lbl_801AA188[0] != 0) {
        HSD_PerfSetTotalTime();
    }
    if (lbl_801AA188[0] != 0) {
        HSD_PerfInitStat();
    }
    do {
        r = HSD_PadGetRawQueueCount();
    } while (r == 0);
    if (lbl_801AA188[0] != 0) {
        HSD_PerfSetStartTime();
    }
    hostUpdate();
    return r;
}

void testFrameStart(void) {
    s32 HSD_PadGetRawQueueCount();
    void HSD_PerfInitStat();
    void HSD_PerfSetStartTime();
    void HSD_PerfSetTotalTime();
    void hostUpdate();
    void padUpdate();
    void frameDraw();
    extern s16 lbl_801AA188[];

    if (lbl_801AA188[0] != 0) {
        HSD_PerfSetTotalTime();
    }
    if (lbl_801AA188[0] != 0) {
        HSD_PerfInitStat();
    }
    while ((u8)HSD_PadGetRawQueueCount() == 0) {
    }
    if (lbl_801AA188[0] != 0) {
        HSD_PerfSetStartTime();
    }
    hostUpdate();
    padUpdate();
    frameDraw();
}
