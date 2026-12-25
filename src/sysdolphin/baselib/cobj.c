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
extern s32 lobjActive[];
s32 HSD_LObjGetPositionWObj(void *);
s32 HSD_LObjGetInterestWObj(void *);
void HSD_WObjInterpretAnim(void *);
extern void HSD_WObjGetPosition();
extern char hsdLObj[];
extern u32 lobjDefaultClass;
extern u32 lobjCurrentList;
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
typedef struct S4516C { char pad0[8]; u32 flags; f32 viewLeft, viewRight, viewTop, viewBottom; s32 scissor, f20; void *eyepos, *interest; f32 upX, upY, upZ, near, far, f40, f44, f48, f4C; u8 projection_type; } S4516C;
typedef struct V3_4516C { f32 x, y, z; } V3_4516C;
static inline void setposB_4516C(S4516C *o, V3_4516C *p, char *base) {
    if (o != NULL) {
        if (o->flags & 1) {
            if (o->upX != p->x || o->upY != p->y || o->upZ != p->z) {
                o->flags |= 0xC0000000;
            }
            *(V3_4516C *)&o->upX = *p;
        } else {
            extern void HSD_CObjGetEyeVector(void *, void *);
            extern void C_MTXLookAt(void *, void *, void *, void *);
            extern void PSMTXMultVecSR(void *, void *, f32 *);
            extern f32 cobjAtan2(f32, f32);
            extern void HSD_CObjSetRoll(void *, f32);
            f32 t3[3];
            f32 t1[3];
            f32 mtx[3][4];
            HSD_CObjGetEyeVector(o, t1);
            C_MTXLookAt(mtx, base + 0xB8, base + 0xC4, t1);
            PSMTXMultVecSR(mtx, p, t3);
            HSD_CObjSetRoll(o, cobjAtan2(-t3[0], t3[1]));
        }
    }
}

static inline void setp1_4516C(S4516C *o, f32 a, f32 b) {
    if (o != NULL) {
        o->projection_type = 1;
        o->f40 = a;
        o->f44 = b;
    }
}

static inline void setp4_4516C(S4516C *o, int m, f32 a, f32 b, f32 c, f32 e) {
    if (o != NULL) {
        o->projection_type = m;
        o->f40 = a;
        o->f44 = b;
        o->f48 = c;
        o->f4C = e;
    }
}

static inline void setf38_4516C(S4516C *o, f32 v) { if (o != NULL) o->near = v; }

static inline void setf3C_4516C(S4516C *o, f32 v) { if (o != NULL) o->far = v; }

typedef struct D4516C { char pad0[4]; u16 flags, projection_type; s16 viewLeft, viewRight, viewTop, viewBottom; s32 scissor, f14; void *eye_desc, *interest_desc; f32 roll; f32 *vector; f32 near, far, f30, f34, f38, f3C; } D4516C;
static inline void setflags_4516C(S4516C *o, u32 v) {
    if (o != NULL) {
        o->flags = (o->flags & 0xC0000000) | v;
    }
}

static inline f64 fabs_80143A90(f64 x) {
    return __fabs(x);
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
s32 setupNormalCamera(char *p) {
    extern s32 __cvt_fp2unsigned(f32);
    extern u32 VIGetNextField(void);
    extern void GXSetProjection(void *, s32);
    extern void GXSetViewportJitter(f32, f32, f32, f32, f32, f32, u32);
    extern void GXSetViewport(f32, f32, f32, f32, f32, f32);
    extern void GXSetScissor(s32, s32, s32, s32);
    extern u8 HSD_VIData[];
    u8 *g = HSD_VIData;
    f32 mtx[4][4];
    f32 sx, sy, top, left, w;
    sx = (f32) * (u16 *)(g + 4) / (f32) * (u16 *)(g + 0xE);
    sy = (f32) * (u16 *)(g + 6) / (f32) * (u16 *)(g + 0x10);
    {
        f32 h, right, bottom;
        left = *(f32 *)(p + 0xC) * sx;
        top = *(f32 *)(p + 0x14) * sy;
        right = *(f32 *)(p + 0x10) * sx;
        bottom = *(f32 *)(p + 0x18) * sy;
        w = right - left;
        h = bottom - top;
        if (g[0x18] != 0) {
            GXSetViewportJitter(left, top, w, h, 0.0f, 1.0f, VIGetNextField());
        } else {
            GXSetViewport(left, top, w, h, 0.0f, 1.0f);
        }
    }
    {
        f32 h, right, bottom;
        left = (f32) * (u16 *)(p + 0x1C) * sx;
        top = (f32) * (u16 *)(p + 0x20) * sy;
        right = (f32) * (u16 *)(p + 0x1E) * sx;
        bottom = (f32) * (u16 *)(p + 0x22) * sy;
        w = right - left;
        h = bottom - top;
        GXSetScissor(__cvt_fp2unsigned(left), __cvt_fp2unsigned(top), __cvt_fp2unsigned(w), __cvt_fp2unsigned(h));
    }
    GXSetProjection(mtx, makeProjectionMtx(p, (s32)mtx));
    return 1;
}

#pragma dont_inline on
#pragma opt_common_subs on
s32 setupTopHalfCamera(char *p) {
    extern s32 __cvt_fp2unsigned(f32);
    extern f32 tanf(f32);
    extern void C_MTXFrustum(void *, f32, f32, f32, f32, f32, f32);
    extern void C_MTXOrtho(void *, f32, f32, f32, f32, f32, f32);
    extern void GXSetProjection(void *, s32);
    extern void GXSetViewport(f32, f32, f32, f32, f32, f32);
    extern void GXSetScissor(s32, s32, s32, s32);
    extern u16 HSD_VIData[];
    char sp[0x40];
    s32 mode;
    f32 top, left, w, right, bottom, h, t, scale;
    u16 *g = HSD_VIData;
    if (*(f32 *)(p + 0x14) >= (f32)g[3]) {
        return 0;
    }
    left = *(f32 *)(p + 0xC);
    right = *(f32 *)(p + 0x10);
    top = *(f32 *)(p + 0x14);
    bottom = (*(f32 *)(p + 0x18) < (f32)g[3]) ? *(f32 *)(p + 0x18) : (f32)g[3];
    w = right - left;
    h = bottom - top;
    GXSetScissor(__cvt_fp2unsigned(left), __cvt_fp2unsigned(top), __cvt_fp2unsigned(w), __cvt_fp2unsigned(h));
    top = *(f32 *)(p + 0x14);
    left = *(f32 *)(p + 0xC);
    right = *(f32 *)(p + 0x10);
    bottom = (*(f32 *)(p + 0x18) < (f32)g[3]) ? *(f32 *)(p + 0x18) : (f32)g[3];
    w = right - left;
    h = bottom - top;
    t = h / (*(f32 *)(p + 0x18) - top);
    GXSetViewport(left, top, w, h, 0.0f, 1.0f);
    switch (*(u8 *)(p + 0x50)) {
    case 1:
        mode = 0;
        top = *(f32 *)(p + 0x38) * tanf(0.01745329238474369 * (0.5 * *(f32 *)(p + 0x40)));
        right = *(f32 *)(p + 0x44);
        scale = 1.0f - 2.0f * t;
        bottom = top * scale;
        right = top * right;
        C_MTXFrustum(sp, top, bottom, -right, right, *(f32 *)(p + 0x38), *(f32 *)(p + 0x3C));
        break;
    case 2:
        mode = 0;
        top = *(f32 *)(p + 0x40);
        C_MTXFrustum(sp, top, top - t * (top - *(f32 *)(p + 0x44)), *(f32 *)(p + 0x48), *(f32 *)(p + 0x4C), *(f32 *)(p + 0x38), *(f32 *)(p + 0x3C));
        break;
    case 3:
        mode = 1;
        top = *(f32 *)(p + 0x40);
        C_MTXOrtho(sp, top, top - t * (top - *(f32 *)(p + 0x44)), *(f32 *)(p + 0x48), *(f32 *)(p + 0x4C), *(f32 *)(p + 0x38), *(f32 *)(p + 0x3C));
        break;
    }
    GXSetProjection(sp, mode);
    return 1;
}
s32 setupBottomHalfCamera(char *p) {
    extern s32 __cvt_fp2unsigned(f32);
    extern f32 tanf(f32);
    extern void C_MTXFrustum(void *, f32, f32, f32, f32, f32, f32);
    extern void C_MTXOrtho(void *, f32, f32, f32, f32, f32, f32);
    extern void GXSetProjection(void *, s32);
    extern void GXSetViewport(f32, f32, f32, f32, f32, f32);
    extern void GXSetScissor(s32, s32, s32, s32);
    extern u16 HSD_VIData[];
    char sp[0x40];
    s32 mode;
    f32 top, left, w, right, bottom, h, t, scale;
    u16 *g = HSD_VIData;
    u32 start = g[3] - 8;
    if (*(f32 *)(p + 0x18) < (f32)start) {
        return 0;
    }
    left = *(u16 *)(p + 0x1C);
    right = *(u16 *)(p + 0x1E);
    top = ((*(u16 *)(p + 0x20) > start) ? *(u16 *)(p + 0x20) : start) - start;
    bottom = *(u16 *)(p + 0x22) - start;
    w = right - left;
    h = bottom - top;
    GXSetScissor(__cvt_fp2unsigned(left), __cvt_fp2unsigned(top), __cvt_fp2unsigned(w), __cvt_fp2unsigned(h));
    left = *(f32 *)(p + 0xC);
    right = *(f32 *)(p + 0x10);
    top = ((*(f32 *)(p + 0x14) > (f32)start) ? *(f32 *)(p + 0x14) : (f32)start) - (f32)start;
    bottom = *(f32 *)(p + 0x18) - (f32)start;
    w = right - left;
    h = bottom - top;
    t = h / (*(f32 *)(p + 0x18) - *(f32 *)(p + 0x14));
    GXSetViewport(left, top, w, h, 0.0f, 1.0f);
    switch (*(u8 *)(p + 0x50)) {
    case 1:
        mode = 0;
        top = *(f32 *)(p + 0x38) * tanf(0.01745329238474369 * (0.5 * *(f32 *)(p + 0x40)));
        right = *(f32 *)(p + 0x44);
        scale = -1.0f + 2.0f * t;
        bottom = top * scale;
        right = top * right;
        C_MTXFrustum(sp, bottom, -top, -right, right, *(f32 *)(p + 0x38), *(f32 *)(p + 0x3C));
        break;
    case 2:
        mode = 0;
        bottom = *(f32 *)(p + 0x44);
        C_MTXFrustum(sp, t * (*(f32 *)(p + 0x40) - bottom) + bottom, bottom, *(f32 *)(p + 0x48), *(f32 *)(p + 0x4C), *(f32 *)(p + 0x38), *(f32 *)(p + 0x3C));
        break;
    case 3:
        mode = 1;
        bottom = *(f32 *)(p + 0x44);
        C_MTXOrtho(sp, t * (*(f32 *)(p + 0x40) - bottom) + bottom, bottom, *(f32 *)(p + 0x48), *(f32 *)(p + 0x4C), *(f32 *)(p + 0x38), *(f32 *)(p + 0x3C));
        break;
    }
    GXSetProjection(sp, mode);
    return 1;
}

#pragma pop
static inline void wobjClearFlags(F144210 *wobj, u32 flags) {
    wobj->flags &= ~flags;
}

void HSD_CObjSetupViewingMtx(void *arg0) {
    f32 a[3];
    f32 b[3];
    f32 c[3];
    if (!(*(u32 *)((char *)arg0 + 8) & 2) && HSD_CObjMtxIsDirty(arg0) != 0) {
        HSD_CObjGetEyePosition(arg0, (s32)a);
        HSD_CObjGetUpVector(arg0, b);
        HSD_CObjGetInterest(arg0, (s32)c);
        C_MTXLookAt((char *)arg0 + 0x54, a, b, c);
        wobjClearFlags(*(F144210 **)((char *)arg0 + 0x24), 2);
        wobjClearFlags(*(F144210 **)((char *)arg0 + 0x28), 2);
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
    extern void HSD_Panic(void *, s32, void *);
    extern s32 HSD_GetCurrentRenderPass(void);
    extern void _HSD_ZListClear(void);
    extern s32 setupNormalCamera(void *);
    extern s32 setupTopHalfCamera(void *);
    extern s32 setupBottomHalfCamera(void *);
    extern void *cobjCurrent;
    extern char lbl_801A61D0[];
    extern char lbl_801FF0F8;
    s32 r;
    s32 t;
    if (p == NULL) {
        return 0;
    }
    t = HSD_GetCurrentRenderPass();
    _HSD_ZListClear();
    cobjCurrent = p;
    switch (t) {
    case 3:
        r = setupOffscreenCamera(p);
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

static inline u32 cobjGetEyeWObj(u32 *cobj) {
    extern void __assert(void *, int, void *);
    extern M2C_UNK lbl_801FF0F8, lbl_801FF100;
    if (cobj == NULL) __assert(&lbl_801FF0F8, 0x2B1, &lbl_801FF100);
    return cobj[9];
}

static inline u32 cobjGetInterestWObj(u32 *cobj) {
    extern void __assert(void *, int, void *);
    extern M2C_UNK lbl_801FF0F8, lbl_801FF100;
    if (cobj == NULL) __assert(&lbl_801FF0F8, 0x299, &lbl_801FF100);
    return cobj[10];
}

static inline void cobjGetEyePos(u32 *cobj, f32 *pos) {
    extern void __assert(void *, int, void *);
    extern void HSD_WObjGetPosition();
    extern M2C_UNK lbl_801FF0F8, lbl_801FF100;
    u32 wobj;
    if (cobj == NULL) __assert(&lbl_801FF0F8, 0x2E1, &lbl_801FF100);
    wobj = cobjGetEyeWObj(cobj);
    HSD_WObjGetPosition(wobj, pos);
}

static inline void cobjGetInterestPos(u32 *cobj, f32 *pos) {
    extern void __assert(void *, int, void *);
    extern void HSD_WObjGetPosition();
    extern M2C_UNK lbl_801FF0F8, lbl_801FF100;
    u32 wobj;
    if (cobj == NULL) __assert(&lbl_801FF0F8, 0x2C9, &lbl_801FF100);
    wobj = cobjGetInterestWObj(cobj);
    HSD_WObjGetPosition(wobj, pos);
}

static inline f32 cobjGetRollValue(u32 *cobj) {
    return *(f32 *)(cobj + 11);
}

static inline void cobjCalcEyeVector(u32 *cobj, f32 *eye) {
    extern void __assert(void *, int, void *);
    extern void HSD_WObjGetPosition();
    extern void PSVECSubtract();
    extern void PSVECNormalize();
    extern char lbl_801A61F0[], lbl_801A6200[];
    extern M2C_UNK lbl_801FF0F8, lbl_801FF100;
    f32 pos[3];
    f32 interest[3];
    if (cobj != NULL) {
        if (cobj[9] == 0U) __assert(&lbl_801FF0F8, 0x302, lbl_801A61F0);
        if (cobj[10] == 0U) __assert(&lbl_801FF0F8, 0x303, lbl_801A6200);
        if (cobj == NULL) __assert(&lbl_801FF0F8, 0x2E1, &lbl_801FF100);
        if (cobj == NULL) __assert(&lbl_801FF0F8, 0x2B1, &lbl_801FF100);
        HSD_WObjGetPosition(cobj[9], pos);
        if (cobj == NULL) __assert(&lbl_801FF0F8, 0x2C9, &lbl_801FF100);
        if (cobj == NULL) __assert(&lbl_801FF0F8, 0x299, &lbl_801FF100);
        HSD_WObjGetPosition(cobj[10], interest);
        PSVECSubtract(interest, pos, eye);
        PSVECNormalize(eye, eye);
    }
}

static inline void cobjRollToUpVector(u32 *cobj, void *up, f32 roll, char *base) {
    extern void PSMTXRotAxisRad(void *, f32 *, f32);
    extern void PSMTXMultVecSR(void *, f32 *, f32 *);
    extern void __assert(void *, int, void *);
    extern void HSD_WObjGetPosition();
    extern void PSVECSubtract();
    extern void PSVECNormalize();
    extern M2C_UNK lbl_801FF0F8, lbl_801FF100;
    f32 pos[3];
    f32 interest[3];
    f32 eye[3];
    f32 v[3];
    f32 rotated[3];
    f32 mtx[12];
    f64 absY;
    if (cobj != NULL) {
        if (cobj[9] == 0U) __assert(&lbl_801FF0F8, 0x302, base + 0x98);
        if (cobj[10] == 0U) __assert(&lbl_801FF0F8, 0x303, base + 0xa8);
        if (cobj == NULL) __assert(&lbl_801FF0F8, 0x2E1, &lbl_801FF100);
        if (cobj == NULL) __assert(&lbl_801FF0F8, 0x2B1, &lbl_801FF100);
        HSD_WObjGetPosition(cobj[9], pos);
        if (cobj == NULL) __assert(&lbl_801FF0F8, 0x2C9, &lbl_801FF100);
        if (cobj == NULL) __assert(&lbl_801FF0F8, 0x299, &lbl_801FF100);
        HSD_WObjGetPosition(cobj[10], interest);
        PSVECSubtract(interest, pos, eye);
        PSVECNormalize(eye, eye);
    }
    absY = __fabs(eye[1]);
    if (1.0 - absY < 0.0001) {
        v[0] = sqrt_80143A90(eye[1] * eye[1] + eye[2] * eye[2]);
        v[1] = eye[1] * (-eye[0] / v[0]);
        v[2] = eye[2] * (-eye[0] / v[0]);
    } else {
        v[1] = sqrt_80143A90(eye[0] * eye[0] + eye[2] * eye[2]);
        v[0] = eye[0] * (-eye[1] / v[1]);
        v[2] = eye[2] * (-eye[1] / v[1]);
    }
    PSMTXRotAxisRad(mtx, eye, -roll);
    PSMTXMultVecSR(mtx, v, rotated);
    PSVECNormalize(rotated, up);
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
    if (1.0 - fabs_80143A90(v[1]) < 0.0001) {
        r[0] = sqrt_80143A90(v[1] * v[1] + v[2] * v[2]);
        r[1] = v[1] * (-v[0] / r[0]);
        r[2] = v[2] * (-v[0] / r[0]);
    } else {
        r[1] = sqrt_80143A90(v[0] * v[0] + v[2] * v[2]);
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
    extern void PSVECNormalize();
    u32 *cobj = self;
    f32 mtx[12];
    f32 rotated[3];
    f32 v[3];
    f32 eye[3];
    f32 roll;
    if (cobj != NULL) {
        if (cobj[2] & 1) {
            *(V144324 *)outp = *(V144324 *)(cobj + 11);
            return;
        }
        roll = cobjGetRollValue(cobj);
        cobjCalcEyeVector(cobj, eye);
        if (1.0 - fabs_80143A90(eye[1]) < 0.0001) {
            v[0] = sqrt_80143A90(eye[1] * eye[1] + eye[2] * eye[2]);
            v[1] = eye[1] * (-eye[0] / v[0]);
            v[2] = eye[2] * (-eye[0] / v[0]);
        } else {
            v[1] = sqrt_80143A90(eye[0] * eye[0] + eye[2] * eye[2]);
            v[0] = eye[0] * (-eye[1] / v[1]);
            v[2] = eye[2] * (-eye[1] / v[1]);
        }
        PSMTXRotAxisRad(mtx, eye, -roll);
        PSMTXMultVecSR(mtx, v, rotated);
        PSVECNormalize(rotated, outp);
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
    extern f32 cobjAtan2(f32, f32);
    extern void HSD_CObjSetMtxDirty(void *);
    extern void __assert(void *, int, void *);
    extern void HSD_WObjGetPosition();
    extern void PSVECSubtract();
    extern void PSVECNormalize();
    extern char hsdCObj[];
    extern M2C_UNK lbl_801FF0F8, lbl_801FF100;
    char *base = hsdCObj;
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
        HSD_CObjSetRoll(arg0, cobjAtan2(-sp30[0], sp30[1]));
    }
}

f32 cobjAtan2(f32 x, f32 y) {
    f32 atan2(f32, f32);
    if (0.0f == y) {
        if (x >= 0.0f) {
            return 1.5707964f;
        }
        return -1.5707964f;
    }
    return atan2(x, y);
}

static inline void cobjGetUpVector(u32 *cobj, V144324 *up) {
    if (cobj != NULL) {
        if (cobj[2] & 1) {
            *up = *(V144324 *)(cobj + 11);
        } else {
            roll2upvec(cobj, up, *(f32 *)(cobj + 11));
        }
    }
}

static inline f32 upvec2roll(u32 *cobj, void *up, char *base) {
    extern void PSMTXMultVecSR(void *, void *, f32 *);
    extern void PSVECSubtract();
    extern void PSVECNormalize();
    extern M2C_UNK lbl_801FF0F8;
    f32 pos[3];
    f32 interest[3];
    f32 v[3];
    f32 eye[3];
    f32 mtx[3][4];
    if (cobj != NULL) {
        if (cobj[9] == 0U) __assert(&lbl_801FF0F8, 0x302, base + 0x98);
        if (cobj[10] == 0U) __assert(&lbl_801FF0F8, 0x303, base + 0xa8);
        cobjGetEyePos(cobj, pos);
        cobjGetInterestPos(cobj, interest);
        PSVECSubtract(interest, pos, eye);
        PSVECNormalize(eye, eye);
    }
    C_MTXLookAt(mtx, base + 0xb8, base + 0xc4, eye);
    PSMTXMultVecSR(mtx, up, v);
    return cobjAtan2(-v[0], v[1]);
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

f32 HSD_CObjGetRoll(u32 *arg0) {
    extern char hsdCObj[];
    char *base = hsdCObj;
    V144324 up;
    if (arg0 == NULL) {
        return 0.0f;
    }
    if (arg0[2] & 1) {
        cobjGetUpVector(arg0, &up);
        return upvec2roll(arg0, &up, base);
    }
    return *(f32 *)(arg0 + 11);
}

typedef struct CObjUp { f32 x, y, z; } CObjUp;
typedef struct CObjUpView { char pad0[8]; u32 flags; char padC[0x20]; CObjUp up; } CObjUpView;

static inline f32 cobjViewUpToRoll(f32 *v) {
    f32 roll = cobjAtan2(-v[0], v[1]);
    return roll;
}

static inline f32 cobjUpVectorToRoll(void *cobj, CObjUp *up, char *base) {
    extern void HSD_CObjGetEyeVector(void *, void *);
    extern void C_MTXLookAt(void *, void *, void *, void *);
    extern void PSMTXMultVecSR(void *, void *, f32 *);
    extern f32 cobjAtan2(f32, f32);
    f32 v[3];
    f32 eye[3];
    f32 mtx[12];
    HSD_CObjGetEyeVector(cobj, eye);
    C_MTXLookAt(mtx, base + 0xb8, base + 0xc4, eye);
    PSMTXMultVecSR(mtx, up, v);
    return cobjViewUpToRoll(v);
}

static inline void cobjSetUpVector(CObjUpView *cobj, CObjUp *up, char *base) {
    if (cobj != NULL) {
        if (cobj->flags & 1) {
            if (cobj->up.x != up->x || cobj->up.y != up->y || cobj->up.z != up->z) {
                cobj->flags |= 0xC0000000;
            }
            cobj->up = *up;
        } else {
            HSD_CObjSetRoll(cobj, cobjUpVectorToRoll(cobj, up, base));
        }
    }
}

void HSD_CObjSetRoll(void *self, f32 roll) {
    extern char hsdCObj[];
    CObjUpView *cobj = self;
    char *base = hsdCObj;
    CObjUp up;
    if (cobj != NULL) {
        if (cobj->flags & 1) {
            cobjRollToUpVector(self, &up, roll, base);
            cobjSetUpVector(cobj, &up, base);
        } else {
            if (cobj->up.x != roll) {
                cobj->flags |= 0xC0000000;
            }
            cobj->up.x = roll;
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
    extern s32 cobjCurrent;
    return cobjCurrent;
}

void *HSD_CObjAlloc(void) {
    extern void *hsdNew();
    extern M2C_UNK __assert(M2C_UNK *, M2C_UNK, M2C_UNK *);
    extern char hsdCObj[];
    extern M2C_UNK lbl_801FF0F8;
    extern M2C_UNK lbl_801FF100;
    extern char *cobjDefaultClass;
    void *var_r31;

    var_r31 = hsdNew(cobjDefaultClass ? cobjDefaultClass : hsdCObj);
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
    extern char hsdCObj[];
    extern M2C_UNK lbl_801FF0F8, lbl_801FF108;
    char *base = hsdCObj;
    f32 up[3];
    o->flags = d->flags;
    setflags_4516C(o, d->flags);
    if (o != NULL) {
        o->viewLeft = d->viewLeft;
        o->viewRight = d->viewRight;
        o->viewTop = d->viewTop;
        o->viewBottom = d->viewBottom;
    }
    if (o != NULL) {
        *(P8 *)&o->scissor = *(P8 *)&d->scissor;
    }
    HSD_WObjInit(o->eyepos, d->eye_desc);
    HSD_WObjInit(o->interest, d->interest_desc);
    setf38_4516C(o, d->near);
    setf3C_4516C(o, d->far);
    if (d->flags & 1) {
        if (d->vector != NULL) {
            setposB_4516C(o, (V3_4516C *)d->vector, base);
        } else {
            setposB_4516C(o, (V3_4516C *)(base + 0xF4), base);
        }
    } else {
        f32 t = d->roll;
        if (o != NULL) {
            u32 fl = o->flags;
            if (fl & 1) {
                roll2upvec(o, up);
                HSD_CObjSetUpVector(o, up);
            } else {
                if (o->upX != t) {
                    o->flags = fl | 0xC0000000;
                }
                o->upX = t;
            }
        }
    }
    switch (d->projection_type) {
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
    extern char hsdCObj[];
    extern M2C_UNK lbl_801FF0F8;
    extern M2C_UNK lbl_801FF100;
    extern char *cobjDefaultClass;
    void **var_r31;
    s32 pad[2];

    if (arg0 != NULL) {
        if ((*arg0 == NULL) || (hsdSearchClassInfo(*arg0) == 0U)) {
            var_r31 = hsdNew(cobjDefaultClass ? cobjDefaultClass : hsdCObj);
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
    extern u8 hsdCObj[];
    s32 r;

    r = (*(s32 (**)(void *))(*(u8 **)(hsdCObj + 0x14) + 0x2C))(arg0);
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
    extern u8 hsdCObj[];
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
    (*(void (**)(void *))(*(u8 **)(hsdCObj + 0x14) + 0x30))(arg0);
}

void CObjAmnesia(void *self) {
    extern char hsdCObj[];
    extern u32 cobjDefaultClass;
    extern s32 cobjCurrent;
    if ((u32)self == cobjDefaultClass) {
        cobjDefaultClass = 0;
    }
    if ((u32)self == (u32)hsdCObj) {
        cobjCurrent = 0;
    }
    (*(void (**)(void *))(*(char **)(hsdCObj + 0x14) + 0x38))(self);
}

void CObjInfoInit(void) {
    extern char hsdCObj[];
    extern char hsdObj[];
    void hsdInitClassInfo(void *, void *, void *, void *, int, int);
    void CObjInit(void);
    void CObjRelease(void);
    void CObjAmnesia(void);
    void CObjLoad(void);
    void CObjUpdateFunc(void);
    hsdInitClassInfo(hsdCObj, hsdObj, hsdCObj + 0x100, hsdCObj + 0x118, 0x44, 0x8C);
    *(void **)(hsdCObj + 0x2C) = CObjInit;
    *(void **)(hsdCObj + 0x30) = CObjRelease;
    *(void **)(hsdCObj + 0x38) = CObjAmnesia;
    *(void **)(hsdCObj + 0x3C) = CObjLoad;
    *(void **)(hsdCObj + 0x40) = CObjUpdateFunc;
}
