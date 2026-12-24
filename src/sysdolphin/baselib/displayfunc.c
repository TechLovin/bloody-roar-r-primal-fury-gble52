/* 0x8014DDDC-0x8014F034. File name from an assert. */
#include "common.h"

extern void HSD_JObjSetupMatrixSub(void *);
extern void __assert(void *, int, void *);
extern void __assert(void *, int, void *);
extern void PSVECCrossProduct(void *, void *, void *);
typedef struct EA20Obj EA20Obj;

struct EA20Vt {
    char pad[0x44];
    void (*f44)(EA20Obj *, void *, void *);
    void (*f48)(EA20Obj *, void *, void *, int, int);
};

struct EA20Obj {
    struct EA20Vt *vt;
    char pad[0x10];
    unsigned flags;
};
typedef struct EA20Node {
    char pad[0x30];
    void *p30;
    void *p34;
    int p38;
    void *n3C;
    void *n40;
    char n44[4];
} EA20Node;
extern char lbl_801A6A04[];
extern char lbl_801A6A14[];
f32 fn_8014E7E8(f32 d);
extern void PSMTXConcat(void *, void *, void *);
extern void PSMTXRotRad(void *, s32, f32);
extern void PSMTXScale(f32 m[3][4], f32 x, f32 y, f32 z);
extern void mkVBillBoardMtx(void *, f32 *, f32 *);
extern void mkHBillBoardMtx(void *, f32 *, f32 *);
extern void mkBillBoardMtx(void *, f32 *, f32 *);
extern void HSD_Panic(void *, s32, void *);
extern void __assert(void *, int, void *);
void *HSD_ObjAlloc(void *);
void HSD_LObjSetupSpecularInit(s32);
void HSD_JObjSetCurrent(void *);
s32 zlist_sort(s32, s32, s32);
void _HSD_ZListClear(void);
typedef struct Obj58 { void **vt; struct Obj58 *next; u8 pad[0xC]; u32 flags; struct Obj58 *child; } Obj58;
void __assert(void *, int, void *);
typedef struct N8014EF5C {
    struct N8014EF5C *next;
    u32 w;
} N8014EF5C;
typedef struct O8014EF5C {
    u8 pad[0x14];
    u32 flags;
    N8014EF5C *list;
} O8014EF5C;
extern void HSD_Panic(void *, s32, void *);
typedef struct N8014EEB0 {
    u8 pad0[0x30];
    s32 f30;
    u8 pad34[0x10];
    struct N8014EEB0 *next;
} N8014EEB0;
void HSD_ObjAllocInit(void *, int, int);
void HSD_DObjSetCurrent(s32 arg0);
void HSD_SetupRenderMode(s32 arg0);
void HSD_StateInitTev(void);
void HSD_LObjSetupSpecularInit(s32 arg);

M2C_UNK PSMTXCopy(s32, s32);
void *HSD_MtxAlloc(void);
extern void PSMTXInverse(void *, void *);
s32 HSD_CObjGetCurrent(void);
void HSD_ObjFree(void *, s32);
void HSD_ClearVtxDesc(void);
extern void GXSetVtxDesc(s32, s32);
extern void GXSetVtxAttrFmt(s32, s32, s32, s32, u8);
void HSD_PObjClearMtxMark(s32 arg0, s32 arg1);
extern void GXSetCurrentMtx(s32);
void HSD_JObjSetCurrent(void *arg0);
void HSD_JObjSetupMatrixSub(void *arg0);
extern char lbl_801F9A38[];
void HSD_MtxFree(s32);
void HSD_JObjMakePositionMtx(u8 *, f32 *, f32 *);
void HSD_JObjDispSub(Obj58 *, s32, s32, s32, u32);
void HSD_ZListInitAllocData(void) {
    HSD_ObjAllocInit(lbl_801F9A38, 0x48, 4);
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

extern f32 lbl_80201C20;
extern f64 lbl_80201C28;
extern f64 lbl_80201C30;

static inline f32 sqrt_inl(f32 d) {
    volatile f32 y;
    if (d > lbl_80201C20) {
        f64 r = __frsqrte(d);
        r = lbl_80201C28 * r * (lbl_80201C30 - ((f64) d * (r * r)));
        r = lbl_80201C28 * r * (lbl_80201C30 - ((f64) d * (r * r)));
        r = lbl_80201C28 * r * (lbl_80201C30 - ((f64) d * (r * r)));
        y = (f32) ((f64) d * r);
        return y;
    }
    return d;
}

static inline f32 sqrt_inl_c(f32 d) {
    volatile f32 y;
    if (d > lbl_80201C20) {
        f64 r = __frsqrte(d);
        r = lbl_80201C28 * r * (lbl_80201C30 - ((f64) d * (r * r)));
        r = lbl_80201C28 * r * (lbl_80201C30 - ((f64) d * (r * r)));
        r = lbl_80201C28 * r * (lbl_80201C30 - ((f64) d * (r * r)));
        y = (f32) ((f64) d * r);
        return y;
    }
    return d;
}

static inline f32 sqrt_inl_b(f32 d) {
    volatile f32 y;
    if (d > lbl_80201C20) {
        f64 r = __frsqrte(d);
        r = lbl_80201C28 * r * (lbl_80201C30 - ((f64) d * (r * r)));
        r = lbl_80201C28 * r * (lbl_80201C30 - ((f64) d * (r * r)));
        r = lbl_80201C28 * r * (lbl_80201C30 - ((f64) d * (r * r)));
        y = (f32) ((f64) d * r);
        return y;
    }
    return d;
}

void mkVBillBoardMtx(void *arg0, f32 *arg1, f32 *arg2) {
    extern f32 lbl_801A69E0[];
    extern f32 PSVECMag(void *);
    extern void PSVECCrossProduct(void *, void *, void *);
    f32 sp48[3];
    f32 sp3C[3];
    f32 sp30[3];
    f32 sp24[3];
    f32 a, b, c, d;
    sp48[0] = arg1[3];
    sp48[1] = arg1[7];
    sp48[2] = arg1[11];
    sp30[0] = arg1[1];
    sp30[1] = arg1[5];
    sp30[2] = arg1[9];
    a = sqrt_inl(arg1[8] * arg1[8] + (arg1[4] * arg1[4] + arg1[0] * arg1[0]));
    b = sqrt_inl(arg1[10] * arg1[10] + (arg1[6] * arg1[6] + arg1[2] * arg1[2]));
    if (*(u32 *)((u8 *)arg0 + 0x14) & 0x2000) {
        PSVECCrossProduct(sp48, sp30, sp3C);
    } else {
        PSVECCrossProduct(sp30, lbl_801A69E0, sp3C);
    }
    PSVECCrossProduct(sp3C, sp30, sp24);
    c = a / PSVECMag(sp3C);
    d = b / PSVECMag(sp24);
    arg2[0] = c * sp3C[0];
    arg2[4] = c * sp3C[1];
    arg2[8] = c * sp3C[2];
    arg2[1] = sp30[0];
    arg2[5] = sp30[1];
    arg2[9] = sp30[2];
    arg2[2] = d * sp24[0];
    arg2[6] = d * sp24[1];
    arg2[10] = d * sp24[2];
    arg2[3] = sp48[0];
    arg2[7] = sp48[1];
    arg2[11] = sp48[2];
}

void mkHBillBoardMtx(void *arg0, f32 *arg1, f32 *arg2) {
    extern f32 lbl_801A69EC[];
    extern f32 PSVECMag(void *);
    extern void PSVECCrossProduct(void *, void *, void *);
    f32 pad[4];
    f32 sp4C[3];
    f32 sp40[3];
    f32 sp34[3];
    f32 sp28[3];
    s32 pad2[1];
    f32 b, a, z, y, x;
    x = arg1[3];
    y = arg1[7];
    z = arg1[11];
    sp4C[0] = arg1[0];
    sp4C[1] = arg1[4];
    sp4C[2] = arg1[8];
    a = sqrt_inl(arg1[9] * arg1[9] + (arg1[5] * arg1[5] + arg1[1] * arg1[1]));
    b = sqrt_inl_b(arg1[10] * arg1[10] + (arg1[6] * arg1[6] + arg1[2] * arg1[2]));
    if (*(u32 *)((u8 *)arg0 + 0x14) & 0x2000) {
        f32 n = sqrt_inl_c(x * x + z * z);
        sp28[1] = n;
        sp28[0] = x * (-y / sp28[1]);
        sp28[2] = z * (-y / sp28[1]);
        PSVECCrossProduct(sp4C, sp28, sp34);
    } else {
        PSVECCrossProduct(sp4C, lbl_801A69EC, sp34);
    }
    PSVECCrossProduct(sp34, sp4C, sp40);
    a = a / PSVECMag(sp40);
    b = b / PSVECMag(sp34);
    arg2[0] = sp4C[0];
    arg2[4] = sp4C[1];
    arg2[8] = sp4C[2];
    arg2[1] = a * sp40[0];
    arg2[5] = a * sp40[1];
    arg2[9] = a * sp40[2];
    arg2[2] = b * sp34[0];
    arg2[6] = b * sp34[1];
    arg2[10] = b * sp34[2];
    arg2[3] = x;
    arg2[7] = y;
    arg2[11] = z;
}

void mkBillBoardMtx(void *arg0, f32 *arg1, f32 *arg2) {
    extern f32 lbl_801A69E0[];
    extern f32 PSVECMag(void *);
    extern void PSVECCrossProduct(void *, void *, void *);
    f32 *g = lbl_801A69E0;
    f32 sp3C[3];
    f32 sp30[3];
    f32 sp24[3];
    f32 *p;
    f32 a, b, c, d;
    volatile f32 pad[2];
    a = sqrt_inl(arg1[8] * arg1[8] + (arg1[4] * arg1[4] + arg1[0] * arg1[0]));
    b = sqrt_inl(arg1[10] * arg1[10] + (arg1[6] * arg1[6] + arg1[2] * arg1[2]));
    sp30[0] = arg1[1];
    sp30[1] = arg1[5];
    sp30[2] = arg1[9];
    c = PSVECMag(sp30);
    sp24[0] = arg1[3];
    sp24[1] = arg1[7];
    sp24[2] = arg1[11];
    if (*(u32 *)((u8 *)arg0 + 0x14) & 0x2000) {
        PSVECCrossProduct(sp24, sp30, sp3C);
        PSVECCrossProduct(sp3C, sp24, sp30);
        p = sp24;
        b = b / -PSVECMag(p);
    } else {
        PSVECCrossProduct(sp30, g + 6, sp3C);
        PSVECCrossProduct(g + 6, sp3C, sp30);
        p = g + 6;
        b = b / PSVECMag(p);
    }
    a = a / PSVECMag(sp3C);
    d = c / PSVECMag(sp30);
    arg2[0] = a * sp3C[0];
    arg2[4] = a * sp3C[1];
    arg2[8] = a * sp3C[2];
    arg2[1] = d * sp30[0];
    arg2[5] = d * sp30[1];
    arg2[9] = d * sp30[2];
    arg2[2] = b * p[0];
    arg2[6] = b * p[1];
    arg2[10] = b * p[2];
    arg2[3] = sp24[0];
    arg2[7] = sp24[1];
    arg2[11] = sp24[2];
}

void HSD_JObjMakePositionMtx(u8 *arg0, f32 *arg1, f32 *arg2) {
    f32 m[12];
    f32 r[3][4];
    f32 q[12];
    f32 b, a;
    if (*(u32 *)(arg0 + 0x14) & 0xE00) {
        PSMTXConcat(arg1, (f32 *)(arg0 + 0x44), m);
        switch (*(u32 *)(arg0 + 0x14) & 0xE00) {
        case 0x200:
            mkBillBoardMtx(arg0, m, arg2);
            return;
        case 0x400:
            mkVBillBoardMtx(arg0, m, arg2);
            return;
        case 0x600:
            mkHBillBoardMtx(arg0, m, arg2);
            return;
        case 0x800:
            a = fn_8014E7E8(m[4] * m[4] + m[0] * m[0] + m[8] * m[8]);
            b = fn_8014E7E8(m[5] * m[5] + m[1] * m[1] + m[9] * m[9]);
            PSMTXScale(r, a, b, fn_8014E7E8(m[6] * m[6] + m[2] * m[2] + m[10] * m[10]));
            PSMTXRotRad(q, 0x7A, *(f32 *)(arg0 + 0x24));
            q[3] = m[3];
            q[7] = m[7];
            q[11] = m[11];
            PSMTXConcat(q, r, arg2);
            return;
        default:
            HSD_Panic(lbl_801A6A04, 0x142, lbl_801A6A14);
            return;
        }
    } else {
        PSMTXConcat(arg1, (f32 *)(arg0 + 0x44), arg2);
    }
}

f32 fn_8014E7E8(f32 d) {
    extern f32 lbl_80201C20;
    extern f64 lbl_80201C28;
    extern f64 lbl_80201C30;
    volatile f32 y;
    if (d > lbl_80201C20) {
        f64 r = __frsqrte(d);
        r = lbl_80201C28 * r * (lbl_80201C30 - ((f64) d * (r * r)));
        r = lbl_80201C28 * r * (lbl_80201C30 - ((f64) d * (r * r)));
        r = lbl_80201C28 * r * (lbl_80201C30 - ((f64) d * (r * r)));
        y = (f32) ((f64) d * r);
        return y;
    }
    return d;
}

extern char lbl_801A6A04[];
extern u8 lbl_801FF18C;
extern u8 lbl_801FF194;
extern void PSMTXConcat(void *, void *, void *);
extern void HSD_MtxInverseConcat(void *, void *, void *);

static inline char *_HSD_mkEnvelopeModelNodeMtx_find(char *p) {
    if (p == 0) {
        __assert(lbl_801A6A04, 0x156, &lbl_801FF18C);
    }
    while (p != 0) {
        if (*(unsigned *)(p + 0x14) & 3) {
            return p;
        }
        p = *(char **)(p + 0xC);
    }
    return 0;
}

void *_HSD_mkEnvelopeModelNodeMtx(char *a, void *b) {
    char tmp[0x30];
    char *p;
    if (*(unsigned *)(a + 0x14) & 2) {
        return 0;
    }
    p = _HSD_mkEnvelopeModelNodeMtx_find(a);
    if (p == 0) {
        __assert(lbl_801A6A04, 0x1a6, &lbl_801FF194);
    }
    if (p == a) {
        PSMTXInverse(*(void **)(p + 0x78), b);
    } else if (*(unsigned *)(p + 0x14) & 2) {
        HSD_MtxInverseConcat(p + 0x44, a + 0x44, b);
    } else {
        PSMTXConcat(p + 0x44, *(void **)(p + 0x78), tmp);
        HSD_MtxInverseConcat(tmp, a + 0x44, b);
    }
    return b;
}

extern void HSD_JObjSetupMatrixSub(void *);
extern u8 lbl_801FF198;

static inline void HSD_JObjDispDObj_check(EA20Obj *o) {
    int r;
    if (o != 0) {
        if (o == 0) {
            __assert(&lbl_801FF198, 0x232, &lbl_801FF18C);
        }
        r = 0;
        if (!(o->flags & 0x800000) && (o->flags & 0x40)) {
            r = 1;
        }
        if (r) {
            HSD_JObjSetupMatrixSub(o);
        }
    }
}

void HSD_JObjDispSub(Obj58 *arg0, s32 arg1, s32 arg2, s32 arg3, u32 arg4) {
    Obj58 *p;
    s32 mask;
    HSD_JObjSetCurrent(arg0);
    mask = arg3 << 1;
    if (!(arg4 & 0x4000000) && (arg0->flags & 0x10000)) {
        HSD_LObjSetupSpecularInit(arg2);
    }
    HSD_PObjClearMtxMark(0, 0);
    for (p = arg0->child; p != 0; p = p->next) {
        if (!(p->flags & 1) && (p->flags & mask)) {
            HSD_DObjSetCurrent((s32)p);
            (*(void (**)(Obj58 *, s32, s32, u32))((u8 *)p->vt + 0x3C))(p, arg1, arg2, arg4);
        }
    }
    HSD_DObjSetCurrent(0);
    HSD_JObjSetCurrent(0);
}

void HSD_JObjDispDObj(EA20Obj *o, char *p, int a, int arg) {
    extern char lbl_801F9A38[];
    extern s32 lbl_801FFF44, lbl_801FFF54, lbl_801FFF5C;
    extern void **lbl_801FF180, **lbl_801FF184, **lbl_801FF188;
    char sp[0x30];
    char tmp[0xc];
    unsigned f = o->flags;
    unsigned m;
    if (!(f & 0x10) && (m = f & (a << 18))) {
        HSD_JObjDispDObj_check(o);
        if (p == 0) {
            p = (char *)HSD_CObjGetCurrent() + 0x54;
        }
        o->vt->f44(o, p, sp);
        if (m & 0x40000) {
            o->vt->f48(o, p, sp, 1, arg);
        }
        if (lbl_801FFF44 == 0) {
            if (m & 0x100000) {
                o->vt->f48(o, p, sp, 4, arg);
            }
            if (m & 0x80000) {
                o->vt->f48(o, p, sp, 2, arg);
            }
        } else if (m & 0x180000) {
            EA20Node *n = HSD_ObjAlloc(lbl_801F9A38);
            s32 dst;
            memset((char *)n + 0x30, 0, 0x18);
            dst = (s32)n;
            PSMTXCopy((s32)sp, dst);
            if (p != 0) {
                n->p30 = HSD_MtxAlloc();
                PSMTXCopy((s32)p, (s32)n->p30);
            }
            n->p34 = o;
            n->p38 = arg;
            *lbl_801FF180 = n;
            lbl_801FF180 = (void **)n->n44;
            if (m & 0x100000) {
                *lbl_801FF184 = n;
                lbl_801FF184 = &n->n3C;
                lbl_801FFF54 += 1;
            }
            if (m & 0x80000) {
                *lbl_801FF188 = n;
                lbl_801FF188 = &n->n40;
                lbl_801FFF5C += 1;
            }
        }
    }
}

s32 zlist_sort(s32 arg0, s32 arg1, s32 arg2) {
    s32 half;
    s32 i;
    u32 *tail;
    u32 a;
    s32 rest;
    u32 b;
    u32 p;

    if (arg1 <= 1) {
        if ((u32)arg0 != 0) {
            *(s32 *)(arg0 + arg2) = 0;
        }
        return arg0;
    }
    half = arg1 / 2;
    rest = arg1 - half;
    p = arg0;
    for (i = 0; i < half; i++) {
        p = *(u32 *)(p + arg2);
    }
    a = zlist_sort(arg0, half, arg2);
    b = zlist_sort(p, rest, arg2);
    arg0 = 0;
    tail = (u32 *)&arg0;
    while (a != 0 && b != 0) {
        if (*(f32 *)(a + 0x2C) <= *(f32 *)(b + 0x2C)) {
            *tail = a;
            a = *(u32 *)(a + arg2);
        } else {
            *tail = b;
            b = *(u32 *)(b + arg2);
        }
        tail = (u32 *)(*tail + arg2);
    }
    if (a != 0) {
        *tail = a;
    } else if (b != 0) {
        *tail = b;
    }
    return arg0;
}

void _HSD_ZListSort(void) {
    extern s32 lbl_801FFF48, lbl_801FFF50, lbl_801FFF54, lbl_801FFF58, lbl_801FFF5C;
    if (lbl_801FFF48 != 0) {
        lbl_801FFF50 = zlist_sort(lbl_801FFF50, lbl_801FFF54, 0x3C);
        lbl_801FFF58 = zlist_sort(lbl_801FFF58, lbl_801FFF5C, 0x40);
    }
}

void _HSD_ZListDisp(void) {
    extern s32 lbl_801FFF50, lbl_801FFF58;
    s32 pad[2];
    u8 *base = (u8 *)HSD_CObjGetCurrent() + 0x54;
    u8 *p;
    u8 *q;
    for (p = *(u8 **)&lbl_801FFF50; p != 0; p = *(u8 **)(p + 0x3C)) {
        (*(void (**)(void *, u8 *, u8 *, s32, s32))(**(u8 ***)(p + 0x34) + 0x48))(*(void **)(p + 0x34), *(u8 **)(p + 0x30) ? *(u8 **)(p + 0x30) : base, p, 4, *(s32 *)(p + 0x38));
    }
    for (q = *(u8 **)&lbl_801FFF58; q != 0; q = *(u8 **)(q + 0x40)) {
        (*(void (**)(void *, u8 *, u8 *, s32, s32))(**(u8 ***)(q + 0x34) + 0x48))(*(void **)(q + 0x34), *(u8 **)(q + 0x30) ? *(u8 **)(q + 0x30) : base, q, 2, *(s32 *)(q + 0x38));
    }
    _HSD_ZListClear();
}

#pragma push
#pragma dont_inline off
void _HSD_ZListClear(void) {
    extern void HSD_MtxFree(u32);
    extern void HSD_ObjFree(void *, void *);
    extern char lbl_801F9A38[];
    extern N8014EEB0 *lbl_801FFF4C;
    extern void *lbl_801FF180, *lbl_801FF184, *lbl_801FF188;
    extern s32 lbl_801FFF50, lbl_801FFF54, lbl_801FFF58, lbl_801FFF5C;
    N8014EEB0 *n = lbl_801FFF4C;
    N8014EEB0 *next;
    while (n != NULL) {
        next = n->next;
        if ((u32)n->f30 != 0) {
            HSD_MtxFree(n->f30);
        }
        HSD_ObjFree(lbl_801F9A38, n);
        n = next;
    }
    lbl_801FFF4C = NULL;
    lbl_801FF180 = &lbl_801FFF4C;
    lbl_801FFF50 = 0;
    lbl_801FF184 = &lbl_801FFF50;
    lbl_801FFF54 = 0;
    lbl_801FFF58 = 0;
    lbl_801FF188 = &lbl_801FFF58;
    lbl_801FFF5C = 0;
}
#pragma pop

void fn_8014EF50(s32 arg0, s32 arg1) {
    extern s32 lbl_801FFF44;
    extern s32 lbl_801FFF48;
    lbl_801FFF44 = arg0;
    lbl_801FFF48 = arg1;
}

static inline BOOL HSD_JObjHasDObj(O8014EF5C *o) {
    if (o->flags & 0x4020) {
        return FALSE;
    }
    return TRUE;
}

static inline BOOL HSD_JObjHasPtcl(O8014EF5C *o) {
    if (o->flags & 0x20) {
        return TRUE;
    }
    return FALSE;
}

static inline void HSD_JObjDispPtcl(O8014EF5C *o) {
    extern void (*lbl_801FFF40)(s32, s32, s32, void *);
    N8014EF5C *n;

    if (lbl_801FFF40 != NULL) {
        for (n = o->list; n != NULL; n = n->next) {
            if (n->w & 0x80000000) {
                s32 bank = n->w & 0x3F;
                s32 offset = (n->w & 0x3FFFFFC0) >> 6;
                lbl_801FFF40(0, bank, offset, o);
            }
            n->w &= 0x7FFFFFFF;
        }
    }
}

void HSD_JObjDisp(O8014EF5C *o) {
    extern void HSD_JObjDispDObj(void *);
    extern void (*lbl_801FFF40)(s32, s32, s32, void *);
    N8014EF5C *n;

    if (o != NULL) {
        if (HSD_JObjHasDObj(o)) {
            HSD_JObjDispDObj(o);
        } else if (HSD_JObjHasPtcl(o)) {
            if (lbl_801FFF40 != NULL) {
                for (n = o->list; n != NULL; n = n->next) {
                    if (n->w & 0x80000000) {
                        s32 bank = n->w & 0x3F;
                        s32 offset = (n->w & 0x3FFFFFC0) >> 6;
                        lbl_801FFF40(0, bank, offset, o);
                    }
                    n->w &= 0x7FFFFFFF;
                }
            }
        }
    }
}

void HSD_JObjSetSPtclCallback(s32 arg0) {
    extern s32 lbl_801FFF40;
    lbl_801FFF40 = arg0;
}
