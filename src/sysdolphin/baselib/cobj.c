/* 0x80142A5C-0x801458F8. File name from an assert. */
#include "common.h"

typedef struct RcObj142200 { void **vt; u16 cnt; } RcObj142200;
typedef struct Dst142200 {
    u8 pad0[8]; u16 flags; u16 pad0A; u8 pad0C[4]; s32 i10; u8 pad14[4];
    RcObj142200 *objA; RcObj142200 *objB; f32 f20; f32 f24; f32 f28; f32 f2C; f32 f30; f32 f34;
} Dst142200;
typedef struct Src142200 {
    u8 pad0[8]; u16 flags; u16 flagsA; s32 i0C; s32 i10; s32 i14; f32 *vals;
} Src142200;
#define REL_SET2(self, fld, nv) \
    do { \
        RcObj142200 *o_; \
        u16 v_; \
        u16 *cp_; \
        s32 r_; \
        if ((self) != NULL) { \
            if ((o_ = (self)->fld) != NULL) { \
                cp_ = &o_->cnt; \
                v_ = *cp_; \
                                                  r_ = ((u16)0xFFFF == v_); \
                  switch (r_) { \
                  case 0: \
                      *cp_ = v_ - 1; \
                      r_ = (v_ == 0); \
                      break; \
                  default: \
                      break; \
                  } \
                  if (r_ != 0 && o_ != NULL) { \
                      (*(void (**)(void *))((u8 *)o_->vt + 0x30))(o_); \
                    (*(void (**)(void *))((u8 *)o_->vt + 0x34))(o_); \
                } \
            } \
            (self)->fld = (nv); \
        } \
    } while (0)
extern s32 *tbl;
extern void __assert(void *, int, void *);
extern void HSD_Panic(void *, s32, void *);
struct Vec12_80140DBC { s32 a, b, c; };
extern void OSReport(const char *, ...);
extern s32 HSD_AObjLoadDesc(s32);
void HSD_LObjSetupSpecularInit(s32);
typedef struct ListNode80164 {
    struct ListNode80164 *next;
    u32 *data;
} ListNode80164;
extern ListNode80164 *HSD_SListAllocAndPrepend(ListNode80164 *, void *);
extern M2C_UNK lbl_801FF0D0;
extern M2C_UNK lbl_801FF0D8;
typedef struct Obj141EDC_070C Obj141EDC_070C;
struct Obj141EDC_070C {
    void **vtbl;
    u16 cnt;
    u16 pad;
    s32 unk8;
    Obj141EDC_070C *next;
};
void HSD_LObjDeleteCurrent(Obj141EDC_070C *);
typedef struct LNode141D4C {
    struct LNode141D4C *next;
    struct { u8 pad[8]; u16 flags; } *data;
} LNode141D4C;
typedef struct LNode14179C {
    u8 pad[0xC];
    struct LNode14179C *next;
} LNode14179C;
void HSD_LObjAddCurrent(void *);
typedef struct Obj14167C { void *vt; u16 cnt; u16 pad; u16 pad8; u16 prio; } Obj14167C;
typedef struct LNode14167C { struct LNode14167C *next; struct { u8 pad[0xA]; u16 prio; } *data; } LNode14167C;
static inline u8 prio14167C(Obj14167C *p) {
    extern u8 lbl_801FF0DC, lbl_801FF0E4;
    if (p == 0) {
        __assert(&lbl_801FF0DC, 0x164, &lbl_801FF0E4);
    }
    return p->prio;
}

void HSD_CObjGetEyePosition(void *arg0, s32 arg1);
void HSD_CObjGetInterest(void *arg0, s32 arg1);
void HSD_CObjSetInterest(void *arg0, s32 arg1);
void HSD_CObjSetEyePosition(void *arg0, s32 arg1);
void HSD_CObjSetFov(void *arg0, f32 farg0);
void HSD_CObjSetNear(void *arg0, f32 farg0);
void HSD_CObjSetFar(void *arg0, f32 farg0);
void HSD_CObjSetRoll(void *arg0, f32 farg0);
typedef struct Obj8013F8EC {
    char pad[0x14];
    void *unk14;
    void *unk18;
} Obj8013F8EC;
void hsdInitClassInfo(void *, void *, void *, void *, int, int);
void HSD_AObjReqAnim(void *, f32);
extern s32 HSD_LightID2Index();
extern s32 lbl_801F99D0[];
s32 HSD_LObjGetPositionWObj(void *);
s32 HSD_LObjGetInterestWObj(void *);
void HSD_WObjInterpretAnim(void *);
extern void HSD_WObjGetPosition();
extern char lbl_801A5FF8[];
extern u32 lbl_801FFEE0;
extern u32 lbl_801FFEE4;
void LObjAmnesia(void *);
void CObjUpdateFunc(void *obj, u32 cmd, f32 *val) {
    f32 v[3];
    void *o = obj;
    f32 *p = val;
    if (o != NULL) {
        switch (cmd) {
        case 1:
            HSD_CObjGetEyePosition(o, (s32)v);
            v[0] = *p;
            HSD_CObjSetEyePosition(o, (s32)v);
            break;
        case 2:
            HSD_CObjGetEyePosition(o, (s32)v);
            v[1] = *p;
            HSD_CObjSetEyePosition(o, (s32)v);
            break;
        case 3:
            HSD_CObjGetEyePosition(o, (s32)v);
            v[2] = *p;
            HSD_CObjSetEyePosition(o, (s32)v);
            break;
        case 5:
            HSD_CObjGetInterest(o, (s32)v);
            v[0] = *p;
            HSD_CObjSetInterest(o, (s32)v);
            break;
        case 6:
            HSD_CObjGetInterest(o, (s32)v);
            v[0] = *p;
            HSD_CObjSetInterest(o, (s32)v);
            break;
        case 7:
            HSD_CObjGetInterest(o, (s32)v);
            v[0] = *p;
            HSD_CObjSetInterest(o, (s32)v);
            break;
        case 9:
            HSD_CObjSetRoll(o, *p);
            break;
        case 10:
            HSD_CObjSetFov(o, *p);
            break;
        case 11:
            HSD_CObjSetNear(o, *p);
            break;
        case 12:
            HSD_CObjSetFar(o, *p);
            break;
        }
    }
}

typedef struct P8 { u8 *a; u8 *b; s32 c, d, e, f, g; u16 h; u16 pad; s32 i, j, k; s32 t0, t1; } P8;
extern void PSMTXRotAxisRad(void *, void *, void *);
typedef struct S4516C { char pad0[8]; u32 f8; f32 fC, f10, f14, f18; s32 f1C, f20; void *f24, *f28; f32 f2C, f30, f34, f38, f3C, f40, f44, f48, f4C; u8 f50; } S4516C;
typedef struct V3_4516C { f32 x, y, z; } V3_4516C;
static inline void setposB_4516C(S4516C *o, V3_4516C *p, char *base) {
    if (o != NULL) {
        if (o->f8 & 1) {
            if (o->f2C != p->x || o->f30 != p->y || o->f34 != p->z) {
                o->f8 |= 0xC0000000;
            }
            *(V3_4516C *)&o->f2C = *p;
        } else {
            extern void HSD_CObjGetEyeVector(void *, void *);
            extern void C_MTXLookAt(void *, void *, void *, void *);
            extern void PSMTXMultVecSR(void *, void *, f32 *);
            extern f32 fn_801441B8(f32, f32);
            extern void HSD_CObjSetRoll(void *, f32);
            f32 t3[3];
            f32 t1[3];
            f32 mtx[3][4];
            HSD_CObjGetEyeVector(o, t1);
            C_MTXLookAt(mtx, base + 0xB8, base + 0xC4, t1);
            PSMTXMultVecSR(mtx, p, t3);
            HSD_CObjSetRoll(o, fn_801441B8(-t3[0], t3[1]));
        }
    }
}

static inline void setp1_4516C(S4516C *o, f32 a, f32 b) {
    if (o != NULL) {
        o->f50 = 1;
        o->f40 = a;
        o->f44 = b;
    }
}

static inline void setp4_4516C(S4516C *o, int m, f32 a, f32 b, f32 c, f32 e) {
    if (o != NULL) {
        o->f50 = m;
        o->f40 = a;
        o->f44 = b;
        o->f48 = c;
        o->f4C = e;
    }
}

static inline void setf38_4516C(S4516C *o, f32 v) { if (o != NULL) o->f38 = v; }

static inline void setf3C_4516C(S4516C *o, f32 v) { if (o != NULL) o->f3C = v; }

typedef struct D4516C { char pad0[4]; u16 f4, f6; s16 f8, fA, fC, fE; s32 f10, f14; void *f18, *f1C; f32 f20; f32 *f24; f32 f28, f2C, f30, f34, f38, f3C; } D4516C;
static inline void setflags_4516C(S4516C *o, u32 v) {
    if (o != NULL) {
        o->f8 = (o->f8 & 0xC0000000) | v;
    }
}

static inline f32 sqrt_80143A90(f32 d) {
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

extern f32 atan2(f32, f32);
typedef struct RcObj8014567C {
    void **vt;
    u16 cnt;
} RcObj8014567C;
void _HSD_ZListClear(void);
void HSD_CObjGetUpVector(void *arg0, void *arg1);
void C_MTXLookAt(void *arg0, void *arg1, void *arg2, void *arg3);
s32 HSD_CObjMtxIsDirty(void *arg0);
void HSD_CObjSetFlags(void *arg0, s32 arg1);
void HSD_CObjClearFlags(void *arg0, s32 arg1);
typedef struct { s32 a, b, c; } V144324;
typedef struct { u32 pad0[2]; u32 flags; } F144210;
static inline s32 chk144210(F144210 *o) {
    s32 t = 0;
    if (o != NULL && (o->flags & 2)) {
        t = 1;
    }
    return t;
}
static inline s32 wobjIsDirty(F144210 *wobj) {
    return wobj != NULL && (wobj->flags & 2);
}

typedef struct { s32 w[4]; } Q4_80144F78;
typedef struct { s32 w[2]; } Q2_80144F40;
extern void C_MTXFrustum(s32, f32, f32, f32, f32, f32, f32);
extern void C_MTXPerspective(s32, f32, f32, f32, f32);
extern void C_MTXOrtho(s32, f32, f32, f32, f32, f32, f32);
#pragma push
#pragma dont_inline on
s32 makeProjectionMtx(char *p, s32 arg1) {
    s32 r;
    switch (*(u8 *)(p + 0x50)) {
    case 1:
        r = 0;
        C_MTXPerspective(arg1, *(f32 *)(p + 0x40), *(f32 *)(p + 0x44), *(f32 *)(p + 0x38), *(f32 *)(p + 0x3C));
        break;
    case 2:
        r = 0;
        C_MTXFrustum(arg1, *(f32 *)(p + 0x40), *(f32 *)(p + 0x44), *(f32 *)(p + 0x48), *(f32 *)(p + 0x4C), *(f32 *)(p + 0x38), *(f32 *)(p + 0x3C));
        break;
    case 3:
        r = 1;
        C_MTXOrtho(arg1, *(f32 *)(p + 0x40), *(f32 *)(p + 0x44), *(f32 *)(p + 0x48), *(f32 *)(p + 0x4C), *(f32 *)(p + 0x38), *(f32 *)(p + 0x3C));
        break;
    }
    return r;
}

#pragma pop
#pragma push
#pragma dont_inline on
s32 setupNormalCamera(char *p) {
    extern s32 __cvt_fp2unsigned(f32);
    extern void VIGetNextField(void);
    extern void C_MTXFrustum(void *, f32, f32, f32, f32, f32, f32);
    extern void C_MTXPerspective(void *, f32, f32, f32, f32);
    extern void C_MTXOrtho(void *, f32, f32, f32, f32, f32, f32);
    extern void GXSetProjection(void *, s32);
    extern void GXSetViewportJitter(f32, f32, f32, f32, f32, f32);
    extern void GXSetViewport(f32, f32, f32, f32, f32, f32);
    extern void GXSetScissor(s32, s32, s32, s32);
    extern u8 lbl_801FAEA0[];
    extern f32 lbl_80201B30;
    extern f32 lbl_80201B34;
    u8 *g = lbl_801FAEA0;
    char sp[0x40];
    s32 pad[2];
    s32 mode;
    f32 sx, sy, y, x, w, h, x2, y2;
    sx = (f32) * (u16 *)(g + 4) / (f32) * (u16 *)(g + 0xE);
    sy = (f32) * (u16 *)(g + 6) / (f32) * (u16 *)(g + 0x10);
    x = *(f32 *)(p + 0xC) * sx;
    y = *(f32 *)(p + 0x14) * sy;
    x2 = *(f32 *)(p + 0x10) * sx;
    y2 = *(f32 *)(p + 0x18) * sy;
    w = x2 - x;
    h = y2 - y;
    if (g[0x18] != 0) {
        VIGetNextField();
        GXSetViewportJitter(x, y, w, h, lbl_80201B30, lbl_80201B34);
    } else {
        GXSetViewport(x, y, w, h, lbl_80201B30, lbl_80201B34);
    }
    y = (f32) * (u16 *)(p + 0x20) * sy;
    y2 = (f32) * (u16 *)(p + 0x22) * sy;
    h = y2 - y;
    x = (f32) * (u16 *)(p + 0x1C) * sx;
    x2 = (f32) * (u16 *)(p + 0x1E) * sx;
    w = x2 - x;
    GXSetScissor(__cvt_fp2unsigned(x), __cvt_fp2unsigned(y), __cvt_fp2unsigned(w), __cvt_fp2unsigned(h));
    switch (*(u8 *)(p + 0x50)) {
    case 1:
        mode = 0;
        C_MTXPerspective(sp, *(f32 *)(p + 0x40), *(f32 *)(p + 0x44), *(f32 *)(p + 0x38), *(f32 *)(p + 0x3C));
        break;
    case 2:
        mode = 0;
        C_MTXFrustum(sp, *(f32 *)(p + 0x40), *(f32 *)(p + 0x44), *(f32 *)(p + 0x48), *(f32 *)(p + 0x4C), *(f32 *)(p + 0x38), *(f32 *)(p + 0x3C));
        break;
    case 3:
        mode = 1;
        C_MTXOrtho(sp, *(f32 *)(p + 0x40), *(f32 *)(p + 0x44), *(f32 *)(p + 0x48), *(f32 *)(p + 0x4C), *(f32 *)(p + 0x38), *(f32 *)(p + 0x3C));
        break;
    }
    GXSetProjection(sp, mode);
    return 1;
}

#pragma pop
#pragma push
#pragma dont_inline on
#pragma opt_common_subs off
s32 setupTopHalfCamera(char *p) {
    extern s32 __cvt_fp2unsigned(f32);
    extern f32 tanf(f32, f64);
    extern void C_MTXFrustum(void *, f32, f32, f32, f32, f32, f32);
    extern void C_MTXOrtho(void *, f32, f32, f32, f32, f32, f32);
    extern void GXSetProjection(void *, s32);
    extern void GXSetViewport(f32, f32, f32, f32, f32, f32);
    extern void GXSetScissor(s32, s32, s32, s32);
    extern u16 lbl_801FAEA0[];
    extern f64 lbl_80201B20;
    extern f32 lbl_80201B30;
    extern f32 lbl_80201B34;
    extern f64 lbl_80201B40;
    extern f32 lbl_80201B48;
    char sp[0x40];
    s32 pad[1];
    s32 mode;
    f32 a, c, b, d, lim, t, a0;
    u16 *g = lbl_801FAEA0;
    a0 = *(f32 *)(p + 0x14);
    if (a0 >= (f32)g[3]) {
        return 0;
    }
    a = a0;
    lim = *(f32 *)(p + 0x18);
    c = *(f32 *)(p + 0xC);
    d = *(f32 *)(p + 0x10);
    lim = (lim < (f32)g[3]) ? lim : (f32)g[3];
    b = d - c;
    GXSetScissor(__cvt_fp2unsigned(c), __cvt_fp2unsigned(a), __cvt_fp2unsigned(b), __cvt_fp2unsigned(lim - a));
    {
        f32 e = *(f32 *)(p + 0x18);
        f32 f = *(f32 *)(p + 0x14);
        f32 x = *(f32 *)(p + 0xC);
        f32 y = *(f32 *)(p + 0x10);
        f32 l2 = (e < (f32)g[3]) ? e : (f32)g[3];
        t = (l2 - f) / (e - f);
        GXSetViewport(x, f, y - x, l2 - f, lbl_80201B30, lbl_80201B34);
    }
    switch (*(u8 *)(p + 0x50)) {
    case 1: {
        mode = 0;
        a = *(f32 *)(p + 0x38) * tanf(lbl_80201B40 * (lbl_80201B20 * *(f32 *)(p + 0x40)), lbl_80201B40);
        b = a * *(f32 *)(p + 0x44);
        C_MTXFrustum(sp, a, a * -(lbl_80201B48 * t - lbl_80201B34), -b, b, *(f32 *)(p + 0x38), *(f32 *)(p + 0x3C));
        break;
    }
    case 2:
        mode = 0;
        a = *(f32 *)(p + 0x40);
        C_MTXFrustum(sp, a, -(t * (a - *(f32 *)(p + 0x44)) - a), *(f32 *)(p + 0x48), *(f32 *)(p + 0x4C), *(f32 *)(p + 0x38), *(f32 *)(p + 0x3C));
        break;
    case 3:
        mode = 1;
        a = *(f32 *)(p + 0x40);
        C_MTXOrtho(sp, a, -(t * (a - *(f32 *)(p + 0x44)) - a), *(f32 *)(p + 0x48), *(f32 *)(p + 0x4C), *(f32 *)(p + 0x38), *(f32 *)(p + 0x3C));
        break;
    }
    GXSetProjection(sp, mode);
    return 1;
}

#pragma pop
#pragma push
#pragma dont_inline on
s32 setupBottomHalfCamera(char *p) {
    extern s32 __cvt_fp2unsigned(f32);
    extern f32 tanf(f32, f64);
    extern void C_MTXFrustum(void *, f32, f32, f32, f32, f32, f32);
    extern void C_MTXOrtho(void *, f32, f32, f32, f32, f32, f32);
    extern void GXSetProjection(void *, s32);
    extern void GXSetViewport(f32, f32, f32, f32, f32, f32);
    extern void GXSetScissor(s32, s32, s32, s32);
    extern u8 lbl_801FAEA0[];
    extern f64 lbl_80201B20;
    extern f32 lbl_80201B30;
    extern f32 lbl_80201B34;
    extern f64 lbl_80201B40;
    extern f32 lbl_80201B48;
    extern f32 lbl_80201B4C;
    u32 s;
    u32 v;
    u8 *g = lbl_801FAEA0;
    char sp[0x40];
    f32 y0, x0, w, x1, h, t, a, b, f, e, c, d;
    s32 mode;
    s32 pad[2];
    s = *(u16 *)(g + 6) - 8;
    if (*(f32 *)(p + 0x18) < (f32)s) {
        return 0;
    }
    x0 = (f32) * (u16 *)(p + 0x1C);
    x1 = (f32) * (u16 *)(p + 0x1E);
    v = *(u16 *)(p + 0x20);
    if (v > s) {
    } else {
        v = s;
    }
    y0 = (f32)(v - s);
    h = (f32)(*(u16 *)(p + 0x22) - s) - y0;
    w = x1 - x0;
    GXSetScissor(__cvt_fp2unsigned(x0), __cvt_fp2unsigned(y0), __cvt_fp2unsigned(w), __cvt_fp2unsigned(h));
    f = *(f32 *)(p + 0x14);
    c = *(f32 *)(p + 0xC);
    d = *(f32 *)(p + 0x10);
    if (f > (f32)s) {
        a = f;
    } else {
        a = (f32)s;
    }
    e = *(f32 *)(p + 0x18);
    b = (e - (f32)s) - (a - (f32)s);
    t = b / (e - f);
    GXSetViewport(c, a - (f32)s, d - c, b, lbl_80201B30, lbl_80201B34);
    switch (*(u8 *)(p + 0x50)) {
    case 1:
        mode = 0;
        a = *(f32 *)(p + 0x38) * tanf(lbl_80201B40 * (lbl_80201B20 * *(f32 *)(p + 0x40)), lbl_80201B40);
        b = a * *(f32 *)(p + 0x44);
        C_MTXFrustum(sp, a * (lbl_80201B48 * t + lbl_80201B4C), -a, -b, b, *(f32 *)(p + 0x38), *(f32 *)(p + 0x3C));
        break;
    case 2:
        mode = 0;
        a = *(f32 *)(p + 0x44);
        C_MTXFrustum(sp, t * (*(f32 *)(p + 0x40) - a) + a, a, *(f32 *)(p + 0x48), *(f32 *)(p + 0x4C), *(f32 *)(p + 0x38), *(f32 *)(p + 0x3C));
        break;
    case 3:
        mode = 1;
        a = *(f32 *)(p + 0x44);
        C_MTXOrtho(sp, t * (*(f32 *)(p + 0x40) - a) + a, a, *(f32 *)(p + 0x48), *(f32 *)(p + 0x4C), *(f32 *)(p + 0x38), *(f32 *)(p + 0x3C));
        break;
    }
    GXSetProjection(sp, mode);
    return 1;
}

#pragma pop
void HSD_CObjSetupViewingMtx(void *arg0) {
    f32 a[3];
    f32 b[3];
    f32 c[3];
    u32 *p;
    s32 x;
    if (!(*(u32 *)((char *)arg0 + 8) & 2) && HSD_CObjMtxIsDirty(arg0) != 0) {
        x = 0;
        HSD_CObjGetEyePosition(arg0, (s32)a);
        HSD_CObjGetUpVector(arg0, b);
        HSD_CObjGetInterest(arg0, (s32)c);
        C_MTXLookAt((char *)arg0 + 0x54, a, b, c);
        p = *(u32 **)((char *)arg0 + 0x24);
        p[2] &= ~2;
        p = *(u32 **)((char *)arg0 + 0x28);
        p[2] &= ~2;
        HSD_CObjClearFlags(arg0, 0x40000000);
        HSD_CObjSetFlags(arg0, 0x80000000);
    }
}

static inline s32 setupOffscreenCamera(char *p) {
    extern void GXSetViewport(f32, f32, f32, f32, f32, f32);
    extern void GXSetScissor(u16, u16, s32, s32);
    extern void GXSetProjection(void *, s32);
    extern f32 lbl_80201B30;
    extern f32 lbl_80201B34;
    f32 mtx[4][4];
    s32 type;
    GXSetViewport(*(f32 *)(p + 0xC), *(f32 *)(p + 0x14), *(f32 *)(p + 0x10) - *(f32 *)(p + 0xC), *(f32 *)(p + 0x18) - *(f32 *)(p + 0x14), lbl_80201B30, lbl_80201B34);
    GXSetScissor(*(u16 *)(p + 0x1C), *(u16 *)(p + 0x20), *(u16 *)(p + 0x1E) - *(u16 *)(p + 0x1C), *(u16 *)(p + 0x22) - *(u16 *)(p + 0x20));
    type = makeProjectionMtx(p, (s32)mtx);
    GXSetProjection(mtx, type);
    return 1;
}

#pragma push
#pragma dont_inline off
s32 HSD_CObjSetCurrent(char *p) {
    extern void GXSetViewport(f32, f32, f32, f32, f32, f32);
    extern void GXSetScissor(u16, u16, s32, s32);
    extern void GXSetProjection(void *, s32);
    extern void HSD_Panic(void *, s32, void *);
    extern s32 HSD_GetCurrentRenderPass(void);
    extern void _HSD_ZListClear(void);
    extern s32 setupNormalCamera(void *);
    extern s32 setupTopHalfCamera(void *);
    extern s32 setupBottomHalfCamera(void *);
    extern void *lbl_801FFF04;
    extern char lbl_801A61D0[];
    extern char lbl_801FF0F8;
    extern f32 lbl_80201B30;
    extern f32 lbl_80201B34;
    s32 pad2;
    char pad[0x30];
    char sp[12];
    s32 r;
    s32 t;
    if (p == NULL) {
        return 0;
    }
    t = HSD_GetCurrentRenderPass();
    _HSD_ZListClear();
    lbl_801FFF04 = p;
    switch (t) {
    case 3:
        GXSetViewport(*(f32 *)(p + 0xC), *(f32 *)(p + 0x14), *(f32 *)(p + 0x10) - *(f32 *)(p + 0xC), *(f32 *)(p + 0x18) - *(f32 *)(p + 0x14), lbl_80201B30, lbl_80201B34);
        GXSetScissor(*(u16 *)(p + 0x1C), *(u16 *)(p + 0x20), *(u16 *)(p + 0x1E) - *(u16 *)(p + 0x1C), *(u16 *)(p + 0x22) - *(u16 *)(p + 0x20));
        GXSetProjection(sp, makeProjectionMtx(p, (s32)sp));
        r = 1;
        break;
    case 0:
        r = setupNormalCamera(p);
        break;
    case 1:
        r = setupTopHalfCamera(p);
        break;
    case 2:
        r = setupBottomHalfCamera(p);
        break;
    default:
        HSD_Panic(&lbl_801FF0F8, 0x274, lbl_801A61D0);
        return 0;
    }
    if (r == 0) {
        return 0;
    }
    HSD_CObjSetupViewingMtx(p);
    return 1;
}

#pragma pop
void HSD_CObjEndCurrent(void) {
    M2C_UNK _HSD_ZListSort();
    M2C_UNK _HSD_ZListDisp();
    _HSD_ZListSort();
    _HSD_ZListDisp();
}

s32 HSD_CObjGetInterestWObj(void *arg0) {
    M2C_UNK __assert(M2C_UNK *, M2C_UNK, M2C_UNK *);
    extern M2C_UNK lbl_801FF0F8;
    extern M2C_UNK lbl_801FF100;
    if (arg0 == NULL) {
        __assert(&lbl_801FF0F8, 0x299, &lbl_801FF100);
    }
    return M2C_FIELD(arg0, s32 *, 0x28);
}

#pragma push
#pragma dont_inline off
void HSD_CObjGetInterest(void *arg0, s32 arg1) {
    extern void HSD_WObjGetPosition(void *, s32);
    extern M2C_UNK __assert(M2C_UNK *, M2C_UNK, M2C_UNK *);
    extern M2C_UNK lbl_801FF0F8;
    extern M2C_UNK lbl_801FF100;
    s32 pad[2];
    if (arg0 == NULL) {
        __assert(&lbl_801FF0F8, 0x2C9, &lbl_801FF100);
    }
    if (arg0 == NULL) {
        __assert(&lbl_801FF0F8, 0x299, &lbl_801FF100);
    }
    HSD_WObjGetPosition(*(void **)((char *)arg0 + 0x28), arg1);
}

#pragma pop
void HSD_CObjSetInterest(void *arg0, s32 arg1) {
    extern void HSD_WObjSetPosition(void *, s32);
    extern M2C_UNK __assert(M2C_UNK *, M2C_UNK, M2C_UNK *);
    extern M2C_UNK lbl_801FF0F8;
    extern M2C_UNK lbl_801FF100;
    s32 pad[2];
    if (arg0 == NULL) {
        __assert(&lbl_801FF0F8, 0x2D5, &lbl_801FF100);
    }
    if (arg0 == NULL) {
        __assert(&lbl_801FF0F8, 0x299, &lbl_801FF100);
    }
    HSD_WObjSetPosition(*(void **)((char *)arg0 + 0x28), arg1);
}

#pragma push
#pragma dont_inline off
void HSD_CObjGetEyePosition(void *arg0, s32 arg1) {
    extern void HSD_WObjGetPosition(void *, s32);
    extern M2C_UNK __assert(M2C_UNK *, M2C_UNK, M2C_UNK *);
    extern M2C_UNK lbl_801FF0F8;
    extern M2C_UNK lbl_801FF100;
    s32 pad[2];
    if (arg0 == NULL) {
        __assert(&lbl_801FF0F8, 0x2E1, &lbl_801FF100);
    }
    if (arg0 == NULL) {
        __assert(&lbl_801FF0F8, 0x2B1, &lbl_801FF100);
    }
    HSD_WObjGetPosition(*(void **)((char *)arg0 + 0x24), arg1);
}

#pragma pop
void HSD_CObjSetEyePosition(void *arg0, s32 arg1) {
    extern void HSD_WObjSetPosition(void *, s32);
    extern M2C_UNK __assert(M2C_UNK *, M2C_UNK, M2C_UNK *);
    extern M2C_UNK lbl_801FF0F8;
    extern M2C_UNK lbl_801FF100;
    s32 pad[2];
    if (arg0 == NULL) {
        __assert(&lbl_801FF0F8, 0x2ED, &lbl_801FF100);
    }
    if (arg0 == NULL) {
        __assert(&lbl_801FF0F8, 0x2B1, &lbl_801FF100);
    }
    HSD_WObjSetPosition(*(void **)((char *)arg0 + 0x24), arg1);
}

void HSD_CObjGetEyeVector(u32 *arg0, void *arg1) {
    extern void __assert(void *, int, void *);
    extern void HSD_WObjGetPosition();
    extern void PSVECSubtract();
    extern void PSVECNormalize();
    extern char lbl_801A61F0[], lbl_801A6200[];
    extern M2C_UNK lbl_801FF0F8, lbl_801FF100;
    u32 sp24[3];
    u32 sp18[3];
    u32 sp0C[2];

    if (arg0 != NULL) {
        if (arg0[9] == 0U) {
            __assert(&lbl_801FF0F8, 0x302, lbl_801A61F0);
        }
        if (arg0[10] == 0U) {
            __assert(&lbl_801FF0F8, 0x303, lbl_801A6200);
        }
        if (arg0 == NULL) {
            __assert(&lbl_801FF0F8, 0x2E1, &lbl_801FF100);
        }
        if (arg0 == NULL) {
            __assert(&lbl_801FF0F8, 0x2B1, &lbl_801FF100);
        }
        HSD_WObjGetPosition(arg0[9], sp24);
        if (arg0 == NULL) {
            __assert(&lbl_801FF0F8, 0x2C9, &lbl_801FF100);
        }
        if (arg0 == NULL) {
            __assert(&lbl_801FF0F8, 0x299, &lbl_801FF100);
        }
        HSD_WObjGetPosition(arg0[10], sp18);
        PSVECSubtract(sp18, sp24, arg1);
        PSVECNormalize(arg1, arg1);
    }
}

f32 HSD_CObjGetEyeDistance(u32 *arg0) {
    extern void __assert(void *, int, void *);
    extern void HSD_WObjGetPosition();
    extern void PSVECSubtract();
    extern f32 PSVECMag();
    extern char lbl_801A61F0[], lbl_801A6200[];
    extern M2C_UNK lbl_801FF0F8, lbl_801FF100;
    extern f32 lbl_80201B30;
    u32 sp2C[3];
    u32 sp20[3];
    u32 sp14[3];
    u32 sp8[2];

    if (arg0 == NULL) {
        return lbl_80201B30;
    }
    if (arg0[9] == 0U) {
        __assert(&lbl_801FF0F8, 0x319, lbl_801A61F0);
    }
    if (arg0[10] == 0U) {
        __assert(&lbl_801FF0F8, 0x31A, lbl_801A6200);
    }
    if (arg0 == NULL) {
        __assert(&lbl_801FF0F8, 0x2E1, &lbl_801FF100);
    }
    if (arg0 == NULL) {
        __assert(&lbl_801FF0F8, 0x2B1, &lbl_801FF100);
    }
    HSD_WObjGetPosition(arg0[9], sp2C);
    if (arg0 == NULL) {
        __assert(&lbl_801FF0F8, 0x2C9, &lbl_801FF100);
    }
    if (arg0 == NULL) {
        __assert(&lbl_801FF0F8, 0x299, &lbl_801FF100);
    }
    HSD_WObjGetPosition(arg0[10], sp20);
    PSVECSubtract(sp20, sp2C, sp14);
    return PSVECMag(sp14);
}

void roll2upvec(void *self, void *outp, f32 ang) {
    extern void PSMTXRotAxisRad(void *, f32 *, f32);
    extern void PSMTXMultVecSR(void *, f32 *, f32 *);
    extern void __assert(void *, int, void *);
    extern void HSD_WObjGetPosition();
    extern void PSVECSubtract();
    extern void PSVECNormalize();
    extern char lbl_801A61F0[], lbl_801A6200[];
    extern M2C_UNK lbl_801FF0F8, lbl_801FF100;
    u32 *arg0 = self;
    f32 *out = outp;
    f32 v[3];
    f32 r[3];
    f32 w[3];
    f32 q[12];
    f32 b[3];
    f32 a[3];
    f32 pad[2];
    f32 len;
    if (arg0 != NULL) {
        if (arg0[9] == 0U) __assert(&lbl_801FF0F8, 0x302, lbl_801A61F0);
        if (arg0[10] == 0U) __assert(&lbl_801FF0F8, 0x303, lbl_801A6200);
        if (arg0 == NULL) __assert(&lbl_801FF0F8, 0x2E1, &lbl_801FF100);
        if (arg0 == NULL) __assert(&lbl_801FF0F8, 0x2B1, &lbl_801FF100);
        HSD_WObjGetPosition(arg0[9], a);
        if (arg0 == NULL) __assert(&lbl_801FF0F8, 0x2C9, &lbl_801FF100);
        if (arg0 == NULL) __assert(&lbl_801FF0F8, 0x299, &lbl_801FF100);
        HSD_WObjGetPosition(arg0[10], b);
        PSVECSubtract(b, a, v);
        PSVECNormalize(v, v);
    }
    if (1.0 - __fabs(v[1]) < 1e-3) {
        len = sqrt_80143A90(v[1] * v[1] + v[2] * v[2]);
        r[0] = len;
        r[1] = v[1] * (-v[0] / r[0]);
        r[2] = v[2] * (-v[0] / r[0]);
    } else {
        len = sqrt_80143A90(v[0] * v[0] + v[2] * v[2]);
        r[1] = len;
        r[0] = v[0] * (-v[1] / r[1]);
        r[2] = v[2] * (-v[1] / r[1]);
    }
    PSMTXRotAxisRad(q, v, -ang);
    PSMTXMultVecSR(q, r, w);
    PSVECNormalize(w, out);
}

#pragma push
#pragma dont_inline off
void HSD_CObjGetUpVector(void *self, void *outp) {
    extern void PSMTXRotAxisRad(void *, f32 *, f32);
    extern void PSMTXMultVecSR(void *, f32 *, f32 *);
    extern void __assert(void *, int, void *);
    extern void HSD_WObjGetPosition();
    extern void PSVECSubtract();
    extern void PSVECNormalize();
    extern char lbl_801A61F0[], lbl_801A6200[];
    extern M2C_UNK lbl_801FF0F8, lbl_801FF100;
    typedef struct V3_43D30 { f32 x, y, z; } V3_43D30;
    u32 *arg0 = self;
    f32 q[12];
    f32 w[3];
    f32 r[3];
    f32 v[3];
    f32 b[3];
    f32 a[3];
    f32 pad[2];
    f32 len;
    f32 ang;
    if (arg0 != NULL) {
        if (arg0[2] & 1) {
            *(V3_43D30 *)outp = *(V3_43D30 *)&arg0[0x2c / 4];
            return;
        }
        ang = ((f32 *)arg0)[0x2c / 4];
        if (arg0 != NULL) {
            if (arg0[9] == 0U) __assert(&lbl_801FF0F8, 0x302, lbl_801A61F0);
            if (arg0[10] == 0U) __assert(&lbl_801FF0F8, 0x303, lbl_801A6200);
            if (arg0 == NULL) __assert(&lbl_801FF0F8, 0x2E1, &lbl_801FF100);
            if (arg0 == NULL) __assert(&lbl_801FF0F8, 0x2B1, &lbl_801FF100);
            HSD_WObjGetPosition(arg0[9], a);
            if (arg0 == NULL) __assert(&lbl_801FF0F8, 0x2C9, &lbl_801FF100);
            if (arg0 == NULL) __assert(&lbl_801FF0F8, 0x299, &lbl_801FF100);
            HSD_WObjGetPosition(arg0[10], b);
            PSVECSubtract(b, a, v);
            PSVECNormalize(v, v);
        }
        if (1.0 - (f64)__fabs(v[1]) < 1e-3) {
            len = sqrt_80143A90(v[1] * v[1] + v[2] * v[2]);
            r[0] = len;
            r[1] = v[1] * (-v[0] / r[0]);
            r[2] = v[2] * (-v[0] / r[0]);
        } else {
            len = sqrt_80143A90(v[0] * v[0] + v[2] * v[2]);
            r[1] = len;
            r[0] = v[0] * (-v[1] / r[1]);
            r[2] = v[2] * (-v[1] / r[1]);
        }
        PSMTXRotAxisRad(q, v, -ang);
        PSMTXMultVecSR(q, r, w);
        PSVECNormalize(w, outp);
    }
}

#pragma pop
void HSD_CObjSetUpVector(u32 *arg0, void *arg1_) {
    typedef struct V144000 { f32 x, y, z; } V144000;
    typedef struct S144000 { char pad[0x2c]; V144000 pos; } S144000;
    V144000 *arg1 = arg1_;
    S144000 *s = (S144000 *)arg0;
    extern void C_MTXLookAt(void *, void *, void *, void *);
    extern void PSMTXMultVecSR(void *, void *, f32 *);
    extern f32 fn_801441B8(f32, f32);
    extern void HSD_CObjSetMtxDirty(void *);
    extern void __assert(void *, int, void *);
    extern void HSD_WObjGetPosition();
    extern void PSVECSubtract();
    extern void PSVECNormalize();
    extern char lbl_801A6158[];
    extern M2C_UNK lbl_801FF0F8, lbl_801FF100;
    char *base = lbl_801A6158;
    f32 pad1[8];
    f32 sp48[3];
    f32 sp3C[3];
    f32 sp30[3];
    f32 sp24[3];
    f32 sp18[3];
    f32 pad0[2];
    if (arg0 != NULL) {
        if (arg0[2] & 1) {
            if (s->pos.x != arg1->x || s->pos.y != arg1->y || s->pos.z != arg1->z) {
                HSD_CObjSetMtxDirty(arg0);
            }
            s->pos = *arg1;
            return;
        }
        if (arg0 != NULL) {
            if (arg0[9] == 0U) {
                __assert(&lbl_801FF0F8, 0x302, base + 0x98);
            }
            if (arg0[10] == 0U) {
                __assert(&lbl_801FF0F8, 0x303, base + 0xa8);
            }
            if (arg0 == NULL) {
                __assert(&lbl_801FF0F8, 0x2E1, &lbl_801FF100);
            }
            if (arg0 == NULL) {
                __assert(&lbl_801FF0F8, 0x2B1, &lbl_801FF100);
            }
            HSD_WObjGetPosition(arg0[9], sp18);
            if (arg0 == NULL) {
                __assert(&lbl_801FF0F8, 0x2C9, &lbl_801FF100);
            }
            if (arg0 == NULL) {
                __assert(&lbl_801FF0F8, 0x299, &lbl_801FF100);
            }
            HSD_WObjGetPosition(arg0[10], sp24);
            PSVECSubtract(sp24, sp18, sp3C);
            PSVECNormalize(sp3C, sp3C);
        }
        C_MTXLookAt(sp48, base + 0xb8, base + 0xc4, sp3C);
        PSMTXMultVecSR(sp48, arg1, sp30);
        HSD_CObjSetRoll(arg0, fn_801441B8(-sp30[0], sp30[1]));
    }
}

f32 fn_801441B8(f32 x, f32 y) {
    extern f32 lbl_80201B30;
    extern f32 lbl_80201B50;
    extern f32 lbl_80201B54;
    f32 atan2(f32, f32);
    if (lbl_80201B30 == y) {
        if (x >= lbl_80201B30) {
            return lbl_80201B50;
        }
        return lbl_80201B54;
    }
    return atan2(x, y);
}

void HSD_CObjSetMtxDirty(void *arg0) {
    *(u32 *)((char *)arg0 + 8) |= 0xC0000000;
}

#pragma push
#pragma dont_inline off
s32 HSD_CObjMtxIsDirty(void *arg0) {
    return (*(u32 *)((char *)arg0 + 8) & 0x40000000) ||
           wobjIsDirty(*(F144210 **)((char *)arg0 + 0x24)) ||
           wobjIsDirty(*(F144210 **)((char *)arg0 + 0x28));
}

#pragma pop
static inline s32 chk801444D8(void *arg0) {
    s32 ok;
    s32 ret;
    ret = 1;
    ok = ret;
    if (!(*(u32 *)((char *)arg0 + 8) & 0x40000000)) {
        if (chk144210(*(F144210 **)((char *)arg0 + 0x24)) == 0) {
            ok = 0;
        }
    }
    if (ok == 0) {
        if (chk144210(*(F144210 **)((char *)arg0 + 0x28)) == 0) {
            ret = 0;
        }
    }
    return ret;
}

M2C_UNK PSMTXCopy(s32, s32);
void *HSD_CObjGetViewingMtxPtr(void *arg0);
void HSD_CObjGetViewingMtx(s32 arg0, s32 arg1) {
    PSMTXCopy((s32)HSD_CObjGetViewingMtxPtr((void *)arg0), arg1);
}

void *HSD_MtxAlloc(void);
extern void PSMTXInverse(void *, void *);
void *HSD_CObjGetInvViewingMtxPtrDirect(void *arg0) {
    char *p = arg0;
    if (*(u32 *)(p + 8) & 0x80000000) {
        if (*(void **)(p + 0x88) == NULL) {
            *(void **)(p + 0x88) = HSD_MtxAlloc();
        }
        PSMTXInverse(p + 0x54, *(void **)(p + 0x88));
        HSD_CObjClearFlags(p, 0x80000000);
    }
    return *(void **)(p + 0x88);
}

void *HSD_CObjGetViewingMtxPtr(void *arg0) {
    extern long lbl_801FF0F8;
    extern long lbl_801FF100;
    extern void HSD_WObjGetPosition();
    char *p = arg0;
    V144324 sp4C;
    V144324 sp40;
    V144324 sp34;
    s32 pad[7];
    if (!(*(u32 *)(p + 8) & 2) && chk801444D8(p) != 0) {
        if (p == NULL) { __assert(&lbl_801FF0F8, 0x2E1, &lbl_801FF100); }
        if (p == NULL) { __assert(&lbl_801FF0F8, 0x2B1, &lbl_801FF100); }
        HSD_WObjGetPosition(*(void **)(p + 0x24), &sp34);
        if (p != NULL) {
            if (*(u32 *)(p + 8) & 1) {
                sp40 = *(V144324 *)(p + 0x2C);
            } else {
                roll2upvec(p, &sp40, *(f32 *)(p + 0x2C));
            }
        }
        if (p == NULL) { __assert(&lbl_801FF0F8, 0x2C9, &lbl_801FF100); }
        if (p == NULL) { __assert(&lbl_801FF0F8, 0x299, &lbl_801FF100); }
        HSD_WObjGetPosition(*(void **)(p + 0x28), &sp4C);
        C_MTXLookAt(p + 0x54, &sp34, &sp40, &sp4C);
        *(u32 *)(*(char **)(p + 0x24) + 8) &= ~2;
        *(u32 *)(*(char **)(p + 0x28) + 8) &= ~2;
        HSD_CObjClearFlags(p, 0x40000000);
        HSD_CObjSetFlags(p, 0x80000000);
    }
    return p + 0x54;
}

void *HSD_CObjGetInvViewingMtxPtr(void *arg0) {
    extern long lbl_801FF0F8;
    extern long lbl_801FF100;
    extern void HSD_WObjGetPosition();
    char *p = arg0;
    V144324 sp4C;
    V144324 sp40;
    V144324 sp34;
    s32 pad[7];
    if (!(*(u32 *)(p + 8) & 2) && chk801444D8(p) != 0) {
        if (p == NULL) { __assert(&lbl_801FF0F8, 0x2E1, &lbl_801FF100); }
        if (p == NULL) { __assert(&lbl_801FF0F8, 0x2B1, &lbl_801FF100); }
        HSD_WObjGetPosition(*(void **)(p + 0x24), &sp34);
        if (p != NULL) {
            if (*(u32 *)(p + 8) & 1) {
                sp40 = *(V144324 *)(p + 0x2C);
            } else {
                roll2upvec(p, &sp40, *(f32 *)(p + 0x2C));
            }
        }
        if (p == NULL) { __assert(&lbl_801FF0F8, 0x2C9, &lbl_801FF100); }
        if (p == NULL) { __assert(&lbl_801FF0F8, 0x299, &lbl_801FF100); }
        HSD_WObjGetPosition(*(void **)(p + 0x28), &sp4C);
        C_MTXLookAt(p + 0x54, &sp34, &sp40, &sp4C);
        *(u32 *)(*(char **)(p + 0x24) + 8) &= ~2;
        *(u32 *)(*(char **)(p + 0x28) + 8) &= ~2;
        HSD_CObjClearFlags(p, 0x40000000);
        HSD_CObjSetFlags(p, 0x80000000);
    }
    return HSD_CObjGetInvViewingMtxPtrDirect(arg0);
}

f32 fn_801446C4(u32 *arg0) {
    extern long lbl_801FF0F8;
    extern long lbl_801FF100;
    extern void HSD_WObjGetPosition();
    extern void PSVECSubtract();
    extern void PSVECNormalize();
    extern char lbl_801A6158[];
    extern f32 lbl_80201B30;
    char *base = lbl_801A6158;
    V144324 sp74;
    f32 pad[9];
    f32 sp44[3];
    f32 sp38[3];
    f32 sp2C[3];
    f32 sp20[3];
    f32 sp14[3];
    f32 pad0[2];
    f32 x;
    if (arg0 == NULL) {
        return lbl_80201B30;
    }
    if (arg0[2] & 1) {
        if (arg0 != NULL) {
            if (arg0[2] & 1) {
                sp74 = *(V144324 *)(arg0 + 11);
            } else {
                roll2upvec(arg0, &sp74, *(f32 *)(arg0 + 11));
            }
        }
        if (arg0 != NULL) {
            if (arg0[9] == 0U) {
                __assert(&lbl_801FF0F8, 0x302, base + 0x98);
            }
            if (arg0[10] == 0U) {
                __assert(&lbl_801FF0F8, 0x303, base + 0xa8);
            }
            if (arg0 == NULL) {
                __assert(&lbl_801FF0F8, 0x2E1, &lbl_801FF100);
            }
            if (arg0 == NULL) {
                __assert(&lbl_801FF0F8, 0x2B1, &lbl_801FF100);
            }
            HSD_WObjGetPosition(arg0[9], sp14);
            if (arg0 == NULL) {
                __assert(&lbl_801FF0F8, 0x2C9, &lbl_801FF100);
            }
            if (arg0 == NULL) {
                __assert(&lbl_801FF0F8, 0x299, &lbl_801FF100);
            }
            HSD_WObjGetPosition(arg0[10], sp20);
            PSVECSubtract(sp20, sp14, sp38);
            PSVECNormalize(sp38, sp38);
        }
        C_MTXLookAt(sp44, base + 0xb8, base + 0xc4, sp38);
        PSMTXMultVecSR(sp44, &sp74, sp2C);
        x = -sp2C[0];
        return fn_801441B8(x, sp2C[1]);
    }
    return *(f32 *)(arg0 + 11);
}

void HSD_CObjSetRoll(void *arg0_, f32 ang) {
    typedef struct V144888 { f32 x, y, z; } V144888;
    typedef struct S144888 { char pad[0x2c]; V144888 pos; } S144888;
    u32 *arg0 = arg0_;
    S144888 *s = (S144888 *)arg0;
    extern void PSMTXRotAxisRad(void *, f32 *, f32);
    extern void C_MTXLookAt(void *, void *, void *, void *);
    extern void PSMTXMultVecSR(void *, void *, f32 *);
    extern f32 fn_801441B8(f32, f32);
    extern void __assert(void *, int, void *);
    extern void HSD_WObjGetPosition();
    extern void PSVECSubtract();
    extern void PSVECNormalize();
    extern void HSD_CObjGetEyeVector(void *, void *);
    extern char lbl_801A6158[];
    extern M2C_UNK lbl_801FF0F8, lbl_801FF100;
    char *base = lbl_801A6158;
    f32 out[3];
    f32 q[12];
    f32 w[3];
    f32 r[3];
    f32 v[3];
    f32 b[3];
    f32 a[3];
    f32 pad0[11];
    f32 sp34[3];
    f32 sp28[3];
    f32 sp1C[3];
    f32 len;
    f64 fa;
    if (arg0 != NULL) {
        if (arg0[2] & 1) {
            if (arg0 != NULL) {
                if (arg0[9] == 0U) {
                    __assert(&lbl_801FF0F8, 0x302, base + 0x98);
                }
                if (arg0[10] == 0U) {
                    __assert(&lbl_801FF0F8, 0x303, base + 0xa8);
                }
                if (arg0 == NULL) {
                    __assert(&lbl_801FF0F8, 0x2E1, &lbl_801FF100);
                }
                if (arg0 == NULL) {
                    __assert(&lbl_801FF0F8, 0x2B1, &lbl_801FF100);
                }
                HSD_WObjGetPosition(arg0[9], a);
                if (arg0 == NULL) {
                    __assert(&lbl_801FF0F8, 0x2C9, &lbl_801FF100);
                }
                if (arg0 == NULL) {
                    __assert(&lbl_801FF0F8, 0x299, &lbl_801FF100);
                }
                HSD_WObjGetPosition(arg0[10], b);
                PSVECSubtract(b, a, v);
                PSVECNormalize(v, v);
            }
            fa = __fabs(v[1]);
            if (1.0 - fa < 1e-3) {
                len = sqrt_80143A90(v[1] * v[1] + v[2] * v[2]);
                r[0] = len;
                r[1] = v[1] * (-v[0] / r[0]);
                r[2] = v[2] * (-v[0] / r[0]);
            } else {
                len = sqrt_80143A90(v[0] * v[0] + v[2] * v[2]);
                r[1] = len;
                r[0] = v[0] * (-v[1] / r[1]);
                r[2] = v[2] * (-v[1] / r[1]);
            }
            PSMTXRotAxisRad(q, v, -ang);
            PSMTXMultVecSR(q, r, w);
            PSVECNormalize(w, out);
            if (arg0 != NULL) {
                if (arg0[2] & 1) {
                    if (s->pos.x != out[0] || s->pos.y != out[1] || s->pos.z != out[2]) {
                        arg0[2] |= 0xC0000000;
                    }
                    s->pos = *(V144888 *)out;
                    return;
                }
                HSD_CObjGetEyeVector(arg0, sp28);
                C_MTXLookAt(sp34, base + 0xb8, base + 0xc4, sp28);
                PSMTXMultVecSR(sp34, out, sp1C);
                HSD_CObjSetRoll(arg0, fn_801441B8(-sp1C[0], sp1C[1]));
            }
        } else {
            if (s->pos.x != ang) {
                arg0[2] |= 0xC0000000;
            }
            s->pos.x = ang;
        }
    }
}

f32 HSD_CObjGetFov(void *arg0) {
    extern f32 lbl_80201B30;
    if (arg0 == NULL || *(u8 *)((char *)arg0 + 0x50) != 1) {
        return lbl_80201B30;
    }
    return *(f32 *)((char *)arg0 + 0x40);
}

void HSD_CObjSetFov(void *arg0, f32 farg0) {
    if (arg0 == NULL || *(u8 *)((char *)arg0 + 0x50) != 1) {
        return;
    }
    *(f32 *)((char *)arg0 + 0x40) = farg0;
}

void HSD_CObjSetAspect(void *arg0, f32 farg0) {
    if (arg0 == NULL || *(u8 *)((char *)arg0 + 0x50) != 1) {
        return;
    }
    *(f32 *)((char *)arg0 + 0x44) = farg0;
}

f32 HSD_CObjGetTop(void *arg0) {
    extern f32 lbl_80201B28;
    extern f32 lbl_80201B2C;
    extern f32 lbl_80201B30;
    f32 tanf(f32, f32);
    char *p = arg0;
    if (p == NULL) {
        return lbl_80201B30;
    }
    switch (*(u8 *)(p + 0x50)) {
    case 1:
        return *(f32 *)(p + 0x38) * tanf(lbl_80201B28 * (lbl_80201B2C * *(f32 *)(p + 0x40)), lbl_80201B28);
    case 2:
        return *(f32 *)(p + 0x40);
    case 3:
        return *(f32 *)(p + 0x40);
    default:
        return lbl_80201B30;
    }
}

f32 HSD_CObjGetBottom(void *arg0) {
    extern f32 lbl_80201B28;
    extern f32 lbl_80201B2C;
    extern f32 lbl_80201B30;
    f32 tanf(f32, f32);
    char *p = arg0;
    if (p == NULL) {
        return lbl_80201B30;
    }
    switch (*(u8 *)(p + 0x50)) {
    case 1:
        return -*(f32 *)(p + 0x38) * tanf(lbl_80201B28 * (lbl_80201B2C * *(f32 *)(p + 0x40)), lbl_80201B28);
    case 2:
        return *(f32 *)(p + 0x44);
    case 3:
        return *(f32 *)(p + 0x44);
    default:
        return lbl_80201B30;
    }
}

f32 HSD_CObjGetLeft(void *arg0) {
    extern f32 lbl_80201B28;
    extern f32 lbl_80201B2C;
    extern f32 lbl_80201B30;
    f32 tanf(f32, f32);
    char *p = arg0;
    if (p == NULL) {
        return lbl_80201B30;
    }
    switch (*(u8 *)(p + 0x50)) {
    case 1:
        return *(f32 *)(p + 0x44) * (-*(f32 *)(p + 0x38) * tanf(lbl_80201B28 * (lbl_80201B2C * *(f32 *)(p + 0x40)), lbl_80201B28));
    case 2:
        return *(f32 *)(p + 0x48);
    case 3:
        return *(f32 *)(p + 0x48);
    default:
        return lbl_80201B30;
    }
}

f32 HSD_CObjGetRight(void *arg0) {
    extern f32 lbl_80201B28;
    extern f32 lbl_80201B2C;
    extern f32 lbl_80201B30;
    f32 tanf(f32, f32);
    char *p = arg0;
    if (p == NULL) {
        return lbl_80201B30;
    }
    switch (*(u8 *)(p + 0x50)) {
    case 1:
        return *(f32 *)(p + 0x44) * (*(f32 *)(p + 0x38) * tanf(lbl_80201B28 * (lbl_80201B2C * *(f32 *)(p + 0x40)), lbl_80201B28));
    case 2:
        return *(f32 *)(p + 0x4C);
    case 3:
        return *(f32 *)(p + 0x4C);
    default:
        return lbl_80201B30;
    }
}

f32 HSD_CObjGetNear(void *arg0) {
    extern f32 lbl_80201B30;
    if (arg0 == NULL) {
        return lbl_80201B30;
    }
    return M2C_FIELD(arg0, f32 *, 0x38);
}

void HSD_CObjSetNear(void *arg0, f32 farg0) {
    if (arg0 != NULL) {
        M2C_FIELD(arg0, f32 *, 0x38) = farg0;
    }
}

f32 HSD_CObjGetFar(void *arg0) {
    extern f32 lbl_80201B30;
    if (arg0 == NULL) {
        return lbl_80201B30;
    }
    return M2C_FIELD(arg0, f32 *, 0x3C);
}

void HSD_CObjSetFar(void *arg0, f32 farg0) {
    if (arg0 != NULL) {
        M2C_FIELD(arg0, f32 *, 0x3C) = farg0;
    }
}

void HSD_CObjGetScissor(void *arg0, Q2_80144F40 *arg1) {
    if (arg0 != NULL) {
        *arg1 = *(Q2_80144F40 *)((char *)arg0 + 0x1C);
    }
}

void HSD_CObjSetScissor(void *arg0, Q2_80144F40 *arg1) {
    if (arg0 != NULL) {
        *(Q2_80144F40 *)((char *)arg0 + 0x1C) = *arg1;
    }
}

void HSD_CObjSetScissorx4(void *arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4) {
    if (arg0 != NULL) {
        M2C_FIELD(arg0, s16 *, 0x1C) = arg1;
        M2C_FIELD(arg0, s16 *, 0x1E) = arg2;
        M2C_FIELD(arg0, s16 *, 0x20) = arg3;
        M2C_FIELD(arg0, s16 *, 0x22) = arg4;
    }
}

void HSD_CObjGetViewportf(void *arg0, Q4_80144F78 *arg1) {
    if (arg0 != NULL) {
        *arg1 = *(Q4_80144F78 *)((char *)arg0 + 0xC);
    }
}

void HSD_CObjSetViewport(void *arg0, void *arg1) {
    if (arg0 != NULL) {
        M2C_FIELD(arg0, f32 *, 0xC) = (f32) M2C_FIELD(arg1, s16 *, 0);
        M2C_FIELD(arg0, f32 *, 0x10) = (f32) M2C_FIELD(arg1, s16 *, 2);
        M2C_FIELD(arg0, f32 *, 0x14) = (f32) M2C_FIELD(arg1, s16 *, 4);
        M2C_FIELD(arg0, f32 *, 0x18) = (f32) M2C_FIELD(arg1, s16 *, 6);
    }
}

void HSD_CObjSetViewportfx4(void *arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    if (arg0 != NULL) {
        M2C_FIELD(arg0, f32 *, 0xC) = farg0;
        M2C_FIELD(arg0, f32 *, 0x10) = farg1;
        M2C_FIELD(arg0, f32 *, 0x14) = farg2;
        M2C_FIELD(arg0, f32 *, 0x18) = farg3;
    }
}

s32 HSD_CObjGetProjectionType(void *arg0) {
    if (arg0 == NULL) {
        return 1U;
    }
    return M2C_FIELD(arg0, u8 *, 0x50);
}

void HSD_CObjSetProjectionType(void *arg0, s8 arg1) {
    if (arg0 != NULL) {
        M2C_FIELD(arg0, s8 *, 0x50) = arg1;
    }
}

void HSD_CObjSetPerspective(void *arg0, f32 farg0, f32 farg1) {
    if (arg0 != NULL) {
        M2C_FIELD(arg0, s8 *, 0x50) = 1;
        M2C_FIELD(arg0, f32 *, 0x40) = farg0;
        M2C_FIELD(arg0, f32 *, 0x44) = farg1;
    }
}

void HSD_CObjSetFrustum(void *arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    if (arg0 != NULL) {
        M2C_FIELD(arg0, s8 *, 0x50) = 2;
        M2C_FIELD(arg0, f32 *, 0x40) = farg0;
        M2C_FIELD(arg0, f32 *, 0x44) = farg1;
        M2C_FIELD(arg0, f32 *, 0x48) = farg2;
        M2C_FIELD(arg0, f32 *, 0x4C) = farg3;
    }
}

void HSD_CObjSetOrtho(void *arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    if (arg0 != NULL) {
        M2C_FIELD(arg0, s8 *, 0x50) = 3;
        M2C_FIELD(arg0, f32 *, 0x40) = farg0;
        M2C_FIELD(arg0, f32 *, 0x44) = farg1;
        M2C_FIELD(arg0, f32 *, 0x48) = farg2;
        M2C_FIELD(arg0, f32 *, 0x4C) = farg3;
    }
}

#pragma push
#pragma dont_inline off
void HSD_CObjSetFlags(void *arg0, s32 arg1) {
    if (arg0 != NULL) {
        M2C_FIELD(arg0, s32 *, 8) |= arg1;
    }
}

#pragma pop
#pragma push
#pragma dont_inline off
void HSD_CObjClearFlags(void *arg0, s32 arg1) {
    if (arg0 != NULL) {
        M2C_FIELD(arg0, s32 *, 8) &= ~arg1;
    }
}

#pragma pop
s32 HSD_CObjGetCurrent(void) {
    extern s32 lbl_801FFF04;
    return lbl_801FFF04;
}

void *HSD_CObjAlloc(void) {
    extern void *hsdNew();
    extern M2C_UNK __assert(M2C_UNK *, M2C_UNK, M2C_UNK *);
    extern char lbl_801A6158[];
    extern M2C_UNK lbl_801FF0F8;
    extern M2C_UNK lbl_801FF100;
    extern char *lbl_801FFF00;
    void *var_r31;

    var_r31 = hsdNew(lbl_801FFF00 ? lbl_801FFF00 : lbl_801A6158);
    if (var_r31 == NULL) {
        __assert(&lbl_801FF0F8, 0x739, &lbl_801FF100);
    }
    return var_r31;
}

s32 CObjLoad(S4516C *o, D4516C *d) {
    typedef struct P8 { s32 a, b; } P8;
    extern void HSD_WObjInit(void *, void *);
    extern void __assert(void *, int, void *);
    extern void roll2upvec(void *, void *);
    extern void HSD_CObjSetUpVector(void *, void *);
    extern char lbl_801A6158[];
    extern M2C_UNK lbl_801FF0F8, lbl_801FF108;
    char *base = lbl_801A6158;
    f32 up[3];
    o->f8 = d->f4;
    setflags_4516C(o, d->f4);
    if (o != NULL) {
        o->fC = d->f8;
        o->f10 = d->fA;
        o->f14 = d->fC;
        o->f18 = d->fE;
    }
    if (o != NULL) {
        *(P8 *)&o->f1C = *(P8 *)&d->f10;
    }
    HSD_WObjInit(o->f24, d->f18);
    HSD_WObjInit(o->f28, d->f1C);
    setf38_4516C(o, d->f28);
    setf3C_4516C(o, d->f2C);
    if (d->f4 & 1) {
        if (d->f24 != NULL) {
            setposB_4516C(o, (V3_4516C *)d->f24, base);
        } else {
            setposB_4516C(o, (V3_4516C *)(base + 0xF4), base);
        }
    } else {
        f32 t = d->f20;
        if (o != NULL) {
            u32 fl = o->f8;
            if (fl & 1) {
                roll2upvec(o, up);
                HSD_CObjSetUpVector(o, up);
            } else {
                if (o->f2C != t) {
                    o->f8 = fl | 0xC0000000;
                }
                o->f2C = t;
            }
        }
    }
    switch (d->f6) {
    case 1:
        setp1_4516C(o, d->f30, d->f34);
        break;
    case 3:
        setp4_4516C(o, 3, d->f30, d->f34, d->f38, d->f3C);
        break;
    case 2:
        setp4_4516C(o, 2, d->f30, d->f34, d->f38, d->f3C);
        break;
    default:
        __assert(&lbl_801FF0F8, 0x767, &lbl_801FF108);
        break;
    }
    return 0;
}

void **HSD_CObjLoadDesc(void **arg0) {
    extern u32 hsdSearchClassInfo();
    extern void **hsdNew();
    extern M2C_UNK __assert(M2C_UNK *, M2C_UNK, M2C_UNK *);
    extern char lbl_801A6158[];
    extern M2C_UNK lbl_801FF0F8;
    extern M2C_UNK lbl_801FF100;
    extern char *lbl_801FFF00;
    void **var_r31;
    s32 pad[2];

    if (arg0 != NULL) {
        if ((*arg0 == NULL) || (hsdSearchClassInfo(*arg0) == 0U)) {
            var_r31 = hsdNew(lbl_801FFF00 ? lbl_801FFF00 : lbl_801A6158);
            if (var_r31 == NULL) {
                __assert(&lbl_801FF0F8, 0x739, &lbl_801FF100);
            }
        } else {
            var_r31 = hsdNew();
            if (var_r31 == NULL) {
                __assert(&lbl_801FF0F8, 0x78E, &lbl_801FF100);
            }
        }
        ((void (*)(void *, void *))((void **)*var_r31)[0x3C / 4])(var_r31, arg0);
        return var_r31;
    }
    return NULL;
}

s32 CObjInit(void *arg0) {
    s32 HSD_WObjAlloc();
    extern u8 lbl_801A6158[];
    s32 r;

    r = (*(s32 (**)(void *))(*(u8 **)(lbl_801A6158 + 0x14) + 0x2C))(arg0);
    if (r < 0) {
        return r;
    }
    if (arg0 != NULL) {
        *(u32 *)((u8 *)arg0 + 8) |= 0xC0000000;
    }
    *(s32 *)((u8 *)arg0 + 0x24) = HSD_WObjAlloc();
    *(s32 *)((u8 *)arg0 + 0x28) = HSD_WObjAlloc();
    return 0;
}

void CObjRelease(void *arg0) {
    extern void HSD_AObjRemove(void *);
    extern void HSD_MtxFree(void *);
    extern M2C_UNK __assert(M2C_UNK *, M2C_UNK, M2C_UNK *);
    extern M2C_UNK lbl_801FF0F8;
    extern M2C_UNK lbl_801FF100;
    extern u8 lbl_801A6158[];
    RcObj8014567C *o;
    u16 *cp;
    u16 v;
    s32 r;
    s32 pad[2];
    HSD_AObjRemove(*(void **)((u8 *)arg0 + 0x84));
    if (arg0 == NULL) {
        __assert(&lbl_801FF0F8, 0x2B1, &lbl_801FF100);
    }
    if ((o = *(RcObj8014567C **)((u8 *)arg0 + 0x24)) != NULL) {
        v = o->cnt;
        r = ((u16)0xFFFF == v);
        cp = &o->cnt;
        switch (r) {
        case 0:
            *cp = v - 1;
            r = (v == 0);
            break;
        default:
            break;
        }
        if (r != 0 && o != NULL) {
            (*(void (**)(void *))((u8 *)o->vt + 0x30))(o);
            (*(void (**)(void *))((u8 *)o->vt + 0x34))(o);
        }
    }
    if (arg0 == NULL) {
        __assert(&lbl_801FF0F8, 0x299, &lbl_801FF100);
    }
    if ((o = *(RcObj8014567C **)((u8 *)arg0 + 0x28)) != NULL) {
        v = o->cnt;
        r = ((u16)0xFFFF == v);
        cp = &o->cnt;
        switch (r) {
        case 0:
            *cp = v - 1;
            r = (v == 0);
            break;
        default:
            break;
        }
        if (r != 0 && o != NULL) {
            (*(void (**)(void *))((u8 *)o->vt + 0x30))(o);
            (*(void (**)(void *))((u8 *)o->vt + 0x34))(o);
        }
    }
    if (*(void **)((u8 *)arg0 + 0x88) != NULL) {
        HSD_MtxFree(*(void **)((u8 *)arg0 + 0x88));
    }
    (*(void (**)(void *))(*(u8 **)(lbl_801A6158 + 0x14) + 0x30))(arg0);
}

void CObjAmnesia(void *self) {
    extern char lbl_801A6158[];
    extern u32 lbl_801FFF00;
    extern s32 lbl_801FFF04;
    if ((u32)self == lbl_801FFF00) {
        lbl_801FFF00 = 0;
    }
    if ((u32)self == (u32)lbl_801A6158) {
        lbl_801FFF04 = 0;
    }
    (*(void (**)(void *))(*(char **)(lbl_801A6158 + 0x14) + 0x38))(self);
}

void CObjInfoInit(void) {
    extern char lbl_801A6158[];
    extern char lbl_801A71B0[];
    void hsdInitClassInfo(void *, void *, void *, void *, int, int);
    void CObjInit(void);
    void CObjRelease(void);
    void CObjAmnesia(void);
    void CObjLoad(void);
    void CObjUpdateFunc(void);
    hsdInitClassInfo(lbl_801A6158, lbl_801A71B0, lbl_801A6158 + 0x100, lbl_801A6158 + 0x118, 0x44, 0x8C);
    *(void **)(lbl_801A6158 + 0x2C) = CObjInit;
    *(void **)(lbl_801A6158 + 0x30) = CObjRelease;
    *(void **)(lbl_801A6158 + 0x38) = CObjAmnesia;
    *(void **)(lbl_801A6158 + 0x3C) = CObjLoad;
    *(void **)(lbl_801A6158 + 0x40) = CObjUpdateFunc;
}
