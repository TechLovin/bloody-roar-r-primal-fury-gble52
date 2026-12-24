/* 0x8014070C-0x80142A5C. File name from an assert. */
#include "common.h"
#include <dolphin/gx/GXStruct.h>
typedef struct HSD_LObj {
    /* 0x00 */ void *vt;
    /* 0x04 */ u32 ref_count;
    /* 0x08 */ u16 flags;
    /* 0x0A */ u16 priority;
    /* 0x0C */ struct HSD_LObj *next;
    /* 0x10 */ GXColor color;
    /* 0x14 */ GXColor hw_color;
    /* 0x18 */ void *position;
    /* 0x1C */ void *interest;
    /* 0x20 */ f32 attn[6];
    /* 0x38 */ f32 shininess;
    /* 0x3C */ f32 lvec[3];
    /* 0x48 */ void *aobj;
    /* 0x4C */ s32 id;
    /* 0x50 */ u8 lightobj[0x40];
    /* 0x90 */ s32 spec_id;
    /* 0x94 */ u8 spec_lightobj[0x40];
} HSD_LObj;
extern void HSD_AObjInterpretAnim();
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
extern void __assert(void *, int, void *);
extern void HSD_Panic(void *, s32, void *);
struct Vec12_80140DBC { s32 a, b, c; };
extern void OSReport(const char *, ...);
extern void __assert(void *, int, void *);
extern s32 HSD_AObjLoadDesc(s32);
void HSD_LObjSetupSpecularInit(s32);
void __assert(void *, int, void *);
typedef struct ListNode80164 {
    struct ListNode80164 *next;
    u32 *data;
} ListNode80164;
extern ListNode80164 *HSD_SListAllocAndPrepend(ListNode80164 *, void *);
extern M2C_UNK lbl_801FF0D0;
extern M2C_UNK lbl_801FF0D8;
extern void HSD_Panic(void *, s32, void *);
typedef struct Obj141EDC Obj141EDC;
struct Obj141EDC {
    void **vtbl;
    u16 cnt;
    u16 pad;
    s32 unk8;
    Obj141EDC *next;
};
void HSD_LObjDeleteCurrent(Obj141EDC *);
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
void HSD_AObjRemove(void *);
typedef struct Obj8013F8EC {
    char pad[0x14];
    void *unk14;
    void *unk18;
} Obj8013F8EC;
void hsdInitClassInfo(void *, void *, void *, void *, int, int);
void HSD_AObjRemove(void *);
void HSD_AObjRemove(void *);
void HSD_AObjRemove();
s32 HSD_AObjLoadDesc(s32);
void HSD_AObjReqAnim(void *, f32);
void HSD_AObjReqAnim(void *arg0, f32 farg0);
void HSD_AObjInterpretAnim(s32 arg0, void *arg1, s32 arg2);
s32 HSD_AObjLoadDesc(s32 a0);
void HSD_AObjRemove(Obj8013F8EC *arg0);
extern s32 HSD_LightID2Index();
extern s32 lbl_801F99D0[];
void HSD_LObjSetFlags(void *arg0, s32 arg1) {
    if (arg0 != NULL) {
        *(u16 *)((u8 *)arg0 + 8) |= arg1;
    }
}
void HSD_LObjClearFlags(void *arg0, s32 arg1) {
    if (arg0 != NULL) {
        *(u16 *)((u8 *)arg0 + 8) &= ~arg1;
    }
}
s32 HSD_LObjGetLightMaskDiffuse(void) {
    extern s32 lbl_801FFEEC;
    return lbl_801FFEEC;
}
s32 HSD_LObjGetLightMaskAttnFunc(void) {
    extern s32 lbl_801FFEF4;
    return lbl_801FFEF4;
}
s32 HSD_LObjGetLightMaskAlpha(void) {
    extern s32 lbl_801FFEF8;
    return lbl_801FFEF8;
}
s32 HSD_LObjGetLightMaskSpecular(void) {
    extern s32 lbl_801FFEF0;
    return lbl_801FFEF0;
}
s32 HSD_LObjGetNbActive(void) {
    extern s32 lbl_801FFEE8;
    return lbl_801FFEE8;
}
extern s32 HSD_LightID2Index();
extern s32 lbl_801F99D0[];
HSD_LObj *HSD_LObjGetActiveByID(s32 id) {
    s32 i = HSD_LightID2Index(id);
    if (i >= 0 && i < 9) {
        return (HSD_LObj *)lbl_801F99D0[i];
    }
    return NULL;
}
HSD_LObj *HSD_LObjGetActiveByIndex(s32 i) {
    if (i >= 0 && i < 8) {
        return (HSD_LObj *)lbl_801F99D0[i];
    }
    return NULL;
}
void LObjUpdateFunc(void *obj, u32 cmd, f32 *val) {
    u8 *o = obj;
    f32 *f = (f32 *)o;
    if (obj != NULL) {
        switch (cmd) {
        case 12:
            if (*val >= 0.5) {
                *(u16 *)(o + 8) &= ~0x20;
            } else {
                *(u16 *)(o + 8) |= 0x20;
            }
            break;
        case 13:
        case 19:
            if (*(u16 *)(o + 8) & 0x40) {
                f[8] = *val;
            } else {
                f[8] = *val;
            }
            break;
        case 14:
        case 20:
            if (*(u16 *)(o + 8) & 0x40) {
                f[9] = *val;
            } else {
                f[11] = *val;
            }
            break;
        case 15:
        case 21:
            if (*(u16 *)(o + 8) & 0x40) {
                f[10] = *val;
            } else {
                f[10] = *val;
            }
            break;
        case 16:
            if (*(u16 *)(o + 8) & 0x40) {
                f[11] = *val;
            }
            break;
        case 17:
            if (*(u16 *)(o + 8) & 0x40) {
                f[12] = *val;
            }
            break;
        case 18:
            if (*(u16 *)(o + 8) & 0x40) {
                f[13] = *val;
            }
            break;
        case 9:
            o[0x10] = 255.0 * *val;
            break;
        case 10:
            o[0x11] = 255.0 * *val;
            break;
        case 11:
            o[0x12] = 255.0 * *val;
            break;
        case 22:
            o[0x13] = 255.0 * *val;
            break;
        }
    }
}
s32 HSD_LObjGetPositionWObj(void *);
s32 HSD_LObjGetInterestWObj(void *);
void HSD_WObjInterpretAnim(void *);
void HSD_LObjAnimAll(void *arg0) {
    void *p;

    if (arg0 != NULL) {
        for (p = arg0; p != NULL; p = *(void **)((char *)p + 0xC)) {
            if (p != NULL) {
                HSD_AObjInterpretAnim(*(s32 *)((char *)p + 0x48), p, *(s32 *)(*(char **)p + 0x40));
                HSD_WObjInterpretAnim((void *)HSD_LObjGetPositionWObj(p));
                HSD_WObjInterpretAnim((void *)HSD_LObjGetInterestWObj(p));
            }
        }
    }
}
void HSD_LObjReqAnimAll(void *arg0, f32 farg0) {
    extern void HSD_AObjReqAnim(s32, f32);
    extern void HSD_LObjGetPositionWObj(void *);
    extern void HSD_LObjGetInterestWObj(void *);
    extern void HSD_WObjReqAnim(f32);
    void *p;
    if (arg0 == NULL) {
        return;
    }
    for (p = arg0; p != NULL; p = M2C_FIELD(p, void **, 0xC)) {
        if (p != NULL) {
            HSD_AObjReqAnim(M2C_FIELD(p, s32 *, 0x48), farg0);
            HSD_LObjGetPositionWObj(p);
            HSD_WObjReqAnim(farg0);
            HSD_LObjGetInterestWObj(p);
            HSD_WObjReqAnim(farg0);
        }
    }
}
void HSD_LObjGetLightVector(void *arg0, void *arg1) {
    extern void PSVECSubtract(void *, void *, void *);
    extern void PSVECNormalize(void *, void *);
    extern void HSD_LObjGetPosition(void *, void *);
    extern void HSD_LObjGetInterest(void *, void *);
    struct V12 { s32 a, b, c; };
    extern struct V12 lbl_8017B2D0;
    extern struct V12 lbl_8017B2DC;
    struct V12 v1 = lbl_8017B2D0;
    struct V12 v2 = lbl_8017B2DC;
    if (arg0 != NULL) {
        HSD_LObjGetPosition(arg0, &v1);
        HSD_LObjGetInterest(arg0, &v2);
        PSVECSubtract(&v2, &v1, arg1);
        PSVECNormalize(arg1, arg1);
    }
}
void HSD_LObjSetup(u8* self, u8* col, f32 val) {
    extern f32 lbl_80201B08;
    extern f32 lbl_80201B0C;
    extern f32 lbl_80201B10;
    extern void GXInitLightAttn(void*, f32, f32, f32, f32, f32, f32);
    extern void GXInitLightColor(void*, s32*);
    extern void GXLoadLightObjImm(void*, s32);
    s32 tmp;
    s32 pad;
    u16 fl = *(u16*)(self + 8);
    if (!(fl & 0x20) && ((fl & 3) != 0)) {
        if (fl & 0x14) {
            if (self[0x14] != col[0] || self[0x15] != col[1] || self[0x16] != col[2] || self[0x17] != col[3]) {
                s32 *p = &tmp;
                tmp = *(s32*)col;
                GXInitLightColor(self + 0x50, p);
                *(s32*)(self + 0x14) = *(s32*)col;
                *(u16*)(self + 8) |= 0x80;
            }
            if (*(u16*)(self + 8) & 0x80) {
                GXLoadLightObjImm(self + 0x50, *(s32*)(self + 0x4c));
                *(u16*)(self + 8) &= ~0x80;
            }
        }
        if (*(s32*)(self + 0x90) != 0) {
            if (*(f32*)(self + 0x38) != val) {
                f32 t;
                *(f32*)(self + 0x38) = val;
                t = val * lbl_80201B08;
                GXInitLightAttn(self + 0x94, lbl_80201B0C, lbl_80201B0C, lbl_80201B10, t, lbl_80201B0C, lbl_80201B10 - t);
                *(u16*)(self + 8) |= 0x100;
            }
            if (*(u16*)(self + 8) & 0x100) {
                GXLoadLightObjImm(self + 0x94, *(s32*)(self + 0x90));
                *(u16*)(self + 8) &= ~0x100;
            }
        }
    }
}
void HSD_LObjSetupSpecularInit(s32 arg) {
    extern void PSVECSubtract(void *, void *, void *);
    extern void PSVECAdd(void *, void *, void *);
    extern void GXInitLightDir(void *, f32, f32, f32);
    extern s32 lbl_801F99D0[];
    extern s32 lbl_801FFEE8;
    f32 *arg0 = (f32 *)arg;
    f32 sp30[3];
    f32 sp24[3];
    f32 sp18[3];
    f32 spC[3];
    s32 n;
    u8 *o;
    s32 i;
    sp24[0] = arg0[3];
    sp24[1] = arg0[7];
    sp24[2] = arg0[11];
    PSVECNormalize(sp24, sp30);
    n = lbl_801FFEE8;
    for (i = 0; i < n; i++) {
        if (i >= 0 && i < 8) {
            o = (u8 *)lbl_801F99D0[i];
        } else {
            o = NULL;
        }
        if (*(s32 *)(o + 0x90) != 0) {
            switch (*(u16 *)(o + 8) & 3) {
            case 2:
            case 3:
                PSVECSubtract(sp24, o + 0x3C, spC);
                PSVECNormalize(spC, spC);
                PSVECAdd(spC, sp30, sp18);
                break;
            case 1:
                PSVECAdd(o + 0x3C, sp30, sp18);
                break;
            default:
                __assert(&lbl_801FF0D0, 0x26B, &lbl_801FF0D8);
                break;
            }
            PSVECNormalize(sp18, sp18);
            GXInitLightDir(o + 0x94, sp18[0], sp18[1], sp18[2]);
            *(u16 *)(o + 8) |= 0x100;
        }
    }
}
void setup_spec_lightobj(u8 *self, void *arg1, s32 arg2) {
    extern void GXInitLightColor(void *, void *);
    extern void GXInitLightAttn(void *, f32, f32, f32, f32, f32, f32);
    extern void HSD_LObjGetPosition(void *, void *);
    extern void HSD_LObjGetInterest(void *, void *);
    extern void PSMTXMultVec(void *, void *, void *);
    extern void PSMTXMultVecSR(void *, void *, void *);
    extern void PSVECSubtract(void *, void *, void *);
    extern void PSVECNormalize(void *, void *);
    extern struct Vec12_80140DBC lbl_8017B2D0;
    extern struct Vec12_80140DBC lbl_8017B2DC;
    extern f32 lbl_80201B08, lbl_80201B0C, lbl_80201B10, lbl_80201B14;
    extern s32 lbl_801FFEF0;
    s32 sp2C;
    *(s32 *)(self + 0x90) = arg2;
    if (arg2 != 0) {
        f32 t;
        s32 *p = &sp2C;
        sp2C = *(s32 *)(self + 0x10);
        GXInitLightColor(self + 0x94, p);
        *(f32 *)(self + 0x38) = lbl_80201B14;
        t = *(f32 *)(self + 0x38) * lbl_80201B08;
        GXInitLightAttn(self + 0x94, lbl_80201B0C, lbl_80201B0C, lbl_80201B10, t, lbl_80201B0C, lbl_80201B10 - t);
        switch (*(u16 *)(self + 8) & 3) {
        case 2:
        case 3:
            HSD_LObjGetPosition(self, self + 0x3C);
            PSMTXMultVec(arg1, self + 0x3C, self + 0x3C);
            break;
        case 1: {
            struct Vec12_80140DBC v2;
            struct Vec12_80140DBC v1;
            v1 = lbl_8017B2D0;
            v2 = lbl_8017B2DC;
            if (self != 0) {
                HSD_LObjGetPosition(self, &v1);
                HSD_LObjGetInterest(self, &v2);
                PSVECSubtract(&v2, &v1, self + 0x3C);
                PSVECNormalize(self + 0x3C, self + 0x3C);
            }
            PSMTXMultVecSR(arg1, self + 0x3C, self + 0x3C);
            PSVECNormalize(self + 0x3C, self + 0x3C);
            break;
        }
        default:
            __assert(&lbl_801FF0D0, 0x2AB, &lbl_801FF0D8);
            break;
        }
        *(u16 *)(self + 8) |= 0x100;
        lbl_801FFEF0 |= arg2;
    }
}
void setup_point_lightobj(u8 *arg0, void *arg1) {
    extern f32 lbl_80201B0C;
    extern f32 lbl_80201B10;
    extern void GXInitLightAttn(void *, f32, f32, f32, f32, f32, f32);
    extern void GXInitLightSpot(void *, s32, f32);
    extern void GXInitLightDistAttn(void *, s32, f32, f32);
    extern void GXInitLightPos(void *, f32, f32, f32);
    extern void GXInitLightColor(void *, s32 *);
    extern void PSMTXMultVec(void *, f32 *, f32 *);
    extern void HSD_LObjGetPosition(void *, void *);
    f32 v[3];
    s32 sp10[1];
    s32 *p = sp10;
    sp10[0] = *(s32 *)(arg0 + 0x10);
    GXInitLightColor(arg0 + 0x50, p);
    *(s32 *)(arg0 + 0x14) = *(s32 *)(arg0 + 0x10);
    HSD_LObjGetPosition(arg0, v);
    PSMTXMultVec(arg1, v, v);
    GXInitLightPos(arg0 + 0x50, v[0], v[1], v[2]);
    GXInitLightPos(arg0 + 0x94, v[0], v[1], v[2]);
    if (*(u16 *)(arg0 + 8) & 0x40) {
        GXInitLightAttn(arg0 + 0x50, lbl_80201B10, lbl_80201B0C, lbl_80201B0C, *(f32 *)(arg0 + 0x2C), *(f32 *)(arg0 + 0x30), *(f32 *)(arg0 + 0x34));
        return;
    } else {
        f32 a = *(f32 *)(arg0 + 0x28);
        f32 b = *(f32 *)(arg0 + 0x2C);
        s32 c = *(s32 *)(arg0 + 0x30);
        GXInitLightDistAttn(arg0 + 0x50, c, b, a);
        GXInitLightSpot(arg0 + 0x50, 0, lbl_80201B0C);
        GXInitLightDistAttn(arg0 + 0x94, c, b, a);
    }
}
void setup_spot_lightobj(u8 *arg0, void *arg1) {
    typedef struct { s32 x, y, z; } V3i;
    extern V3i lbl_8017B2D0;
    extern V3i lbl_8017B2DC;
    extern void GXInitLightAttn(void *, f32, f32, f32, f32, f32, f32);
    extern void GXInitLightSpot(void *, s32, f32);
    extern void GXInitLightDistAttn(void *, s32, f32, f32);
    extern void GXInitLightPos(void *, f32, f32, f32);
    extern void GXInitLightDir(void *, f32, f32, f32);
    extern void PSMTXMultVec(void *, f32 *, f32 *);
    extern void PSMTXMultVecSR(void *, f32 *, f32 *);
    extern void PSVECSubtract(void *, void *, f32 *);
    extern void PSVECNormalize(f32 *, f32 *);
    extern void HSD_LObjGetPosition(void *, void *);
    extern void HSD_LObjGetInterest(void *, void *);
    f32 v[3];
    f32 w[3];
    V3i sp1C;
    V3i sp10;
    HSD_LObjGetPosition(arg0, v);
    PSMTXMultVec(arg1, v, v);
    sp10 = lbl_8017B2D0;
    sp1C = lbl_8017B2DC;
    if (arg0 != NULL) {
        HSD_LObjGetPosition(arg0, &sp10);
        HSD_LObjGetInterest(arg0, &sp1C);
        PSVECSubtract(&sp1C, &sp10, w);
        PSVECNormalize(w, w);
    }
    PSMTXMultVecSR(arg1, w, w);
    PSVECNormalize(w, w);
    GXInitLightPos(arg0 + 0x50, v[0], v[1], v[2]);
    GXInitLightPos(arg0 + 0x94, v[0], v[1], v[2]);
    GXInitLightDir(arg0 + 0x50, w[0], w[1], w[2]);
    if (*(u16 *)(arg0 + 8) & 0x40) {
        GXInitLightAttn(arg0 + 0x50, *(f32 *)(arg0 + 0x20), *(f32 *)(arg0 + 0x24), *(f32 *)(arg0 + 0x28), *(f32 *)(arg0 + 0x2C), *(f32 *)(arg0 + 0x30), *(f32 *)(arg0 + 0x34));
    } else {
        s32 e;
        s32 c;
        f32 a = *(f32 *)(arg0 + 0x28);
        f32 b = *(f32 *)(arg0 + 0x2C);
        f32 d;
        c = *(s32 *)(arg0 + 0x30);
        d = *(f32 *)(arg0 + 0x20);
        e = *(s32 *)(arg0 + 0x24);
        GXInitLightDistAttn(arg0 + 0x50, c, b, a);
        GXInitLightDistAttn(arg0 + 0x94, c, b, a);
        GXInitLightSpot(arg0 + 0x50, e, d);
    }
}
static inline void clear_active_lights(void) {
    s32 i;
    for (i = 0; i < 9; i++) {
        lbl_801F99D0[i] = 0;
    }
}
static inline void add_active_light(HSD_LObj *lobj) {
    extern s32 lbl_801FFEE8;
    extern s32 HSD_Index2LightID(u32);
    s32 idx;
    if ((lobj->flags & 3) == 0) {
        idx = 8;
        if (lbl_801F99D0[8] != 0) {
            return;
        }
    } else {
        idx = lbl_801FFEE8++;
    }
    lbl_801F99D0[idx] = (s32)lobj;
    lobj->id = HSD_Index2LightID(idx);
}
static inline void setup_infinite_lightobj(HSD_LObj *lobj, void *vmtx) {
    extern void HSD_LObjGetPosition(void *, void *);
    extern void PSMTXMultVec(void *, f32 *, f32 *);
    extern void GXInitLightPos(void *, f32, f32, f32);
    extern void GXInitLightAttn(void *, f32, f32, f32, f32, f32, f32);
    f32 v[3];
    HSD_LObjGetPosition(lobj, v);
    v[0] *= 1048576.0f;
    v[1] *= 1048576.0f;
    v[2] *= 1048576.0f;
    PSMTXMultVec(vmtx, v, v);
    if (lobj->flags & 4) {
        GXInitLightPos(lobj->lightobj, v[0], v[1], v[2]);
        GXInitLightAttn(lobj->lightobj, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f);
    }
    if (lobj->flags & 8) {
        GXInitLightPos(lobj->spec_lightobj, v[0], v[1], v[2]);
    }
}
static inline void setup_diffuse_lightobj(HSD_LObj *lobj) {
    extern s32 lbl_801FFEEC, lbl_801FFEF4, lbl_801FFEF8;
    extern void GXInitLightColor(void *, GXColor);
    GXInitLightColor(lobj->lightobj, lobj->color);
    lobj->hw_color = lobj->color;
    lobj->flags |= 0x80;
    switch (lobj->flags & 3) {
    case 1:
        break;
    case 2:
    case 3:
        lbl_801FFEF4 |= lobj->id;
        break;
    default:
        __assert(&lbl_801FF0D0, 0x283, &lbl_801FF0D8);
        break;
    }
    if (lobj->flags & 4) {
        lbl_801FFEEC |= lobj->id;
    }
    if (lobj->flags & 0x10) {
        lbl_801FFEF8 |= lobj->id;
    }
}
void HSD_LObjSetupInit(u8 *arg0) {
    typedef struct LN141220 { struct LN141220 *next; u8 *data; } LN141220;
    extern LN141220 *lbl_801FFEE4;
    extern s32 lbl_801F99D0[];
    extern s32 lbl_801FFEE8, lbl_801FFEEC, lbl_801FFEF0, lbl_801FFEF4, lbl_801FFEF8;
    extern f32 lbl_80201B0C, lbl_80201B10, lbl_80201B18;
    extern void PSMTXMultVec(void *, f32 *, f32 *);
    extern void GXInitLightAttn(void *, f32, f32, f32, f32, f32, f32);
    extern void GXInitLightPos(void *, f32, f32, f32);
    extern void GXInitLightColor(void *, s32 *);
    extern void HSD_LObjSetup(s32 *, f32);
    extern void setup_spec_lightobj(void *, void *, s32);
    extern void setup_point_lightobj(void *, void *);
    extern void setup_spot_lightobj(void *, void *);
    extern s32 HSD_LightID2Index(s32);
    extern s32 HSD_Index2LightID(s32);
    extern void HSD_LObjGetPosition(void *, f32 *);
    s32 sp34;
    f32 sp28[3];
    s32 sp24;
    s32 *p24 = &sp24;
    s32 *p34 = &sp34;
    u8 *vec = arg0 + 0x54;
    u8 **tbl = (u8 **)lbl_801F99D0;
    s32 cnt = 0;
    s32 i;
    s32 n;
    LN141220 *node;
    u8 *o;
    s32 idx;
    s32 flags;
    s32 kind;
    f32 scale;
    lbl_801FFEEC = 0;
    lbl_801FFEF0 = 0;
    lbl_801FFEF4 = 0;
    lbl_801FFEF8 = 0;
    for (i = 0; i < 9; i++) {
        tbl[i] = NULL;
    }
    node = lbl_801FFEE4;
    lbl_801FFEE8 = 0;
    scale = lbl_80201B18;
    for (; cnt < 8 && node != NULL; node = node->next) {
        o = node->data;
        if (o == NULL) continue;
        if (*(u16 *)(o + 8) & 0x20) continue;
        flags = *(u16 *)(o + 8) & 0x1C;
        kind = *(u16 *)(o + 8) & 3;
        if (flags == 0) continue;
        if (kind == 0) {
            idx = 8;
            if (tbl[8] != NULL) continue;
        } else {
            idx = lbl_801FFEE8++;
        }
        tbl[idx] = o;
        *(s32 *)(o + 0x4C) = HSD_Index2LightID(idx);
        cnt = lbl_801FFEE8;
        *(s32 *)(o + 0x90) = 0;
        switch (kind) {
        case 0:
            continue;
        case 1:
            HSD_LObjGetPosition(o, sp28);
            sp28[0] *= scale;
            sp28[1] *= scale;
            sp28[2] *= scale;
            PSMTXMultVec(vec, sp28, sp28);
            if (*(u16 *)(o + 8) & 4) {
                GXInitLightPos(o + 0x50, sp28[0], sp28[1], sp28[2]);
                GXInitLightAttn(o + 0x50, lbl_80201B10, lbl_80201B0C, lbl_80201B0C, lbl_80201B10, lbl_80201B0C, lbl_80201B0C);
            }
            if (*(u16 *)(o + 8) & 8) {
                GXInitLightPos(o + 0x94, sp28[0], sp28[1], sp28[2]);
            }
            break;
        case 2:
            setup_point_lightobj(o, vec);
            break;
        case 3:
            setup_spot_lightobj(o, vec);
            break;
        }
        if (flags & 0x14) {
            sp24 = *(s32 *)(o + 0x10);
            GXInitLightColor(o + 0x50, p24);
            *(s32 *)(o + 0x14) = *(s32 *)(o + 0x10);
            *(u16 *)(o + 8) |= 0x80;
            switch (*(u16 *)(o + 8) & 3) {
            case 1:
                break;
            case 2:
            case 3:
                lbl_801FFEF4 |= *(s32 *)(o + 0x4C);
                break;
            default:
                __assert(&lbl_801FF0D0, 0x283, &lbl_801FF0D8);
                break;
            }
            if (*(u16 *)(o + 8) & 4) {
                lbl_801FFEEC |= *(s32 *)(o + 0x4C);
            }
            if (*(u16 *)(o + 8) & 0x10) {
                lbl_801FFEF8 |= *(s32 *)(o + 0x4C);
            }
        } else if (flags & 8) {
            setup_spec_lightobj(o, vec, *(s32 *)(o + 0x4C));
        }
    }
    idx = HSD_LightID2Index(0x100);
    if (idx >= 0 && idx < 9) {
        o = tbl[idx];
    } else {
        o = NULL;
    }
    if (o == NULL) {
        for (; node != NULL; node = node->next) {
            o = node->data;
            if (o != NULL && !(*(u16 *)(o + 8) & 0x20) && (*(u16 *)(o + 8) & 3) == 0 && (*(u16 *)(o + 8) & 0x14)) {
                idx = 8;
                if (tbl[8] != NULL) break;
                tbl[idx] = o;
                *(s32 *)(o + 0x4C) = HSD_Index2LightID(idx);
                break;
            }
        }
    }
    n = lbl_801FFEE8;
    for (i = 0; cnt < 8 && i < n; i++) {
        if (i >= 0 && i < 8) {
            o = tbl[i];
        } else {
            o = NULL;
        }
        if (o != NULL && (*(u16 *)(o + 8) & 8) && (*(u16 *)(o + 8) & 0x14)) {
            setup_spec_lightobj(o, vec, HSD_Index2LightID(cnt++));
        }
    }
    for (i = 0; i < n; i++) {
        if (i >= 0 && i < 8) {
            o = tbl[i];
        } else {
            o = NULL;
        }
        if (o != NULL) {
            sp34 = *(s32 *)(o + 0x10);
            HSD_LObjSetup(p34, *(f32 *)(o + 0x38));
        }
    }
}
void HSD_LObjAddCurrent(void *arg0) {
    extern LNode14167C *lbl_801FFEE4;
    extern u8 lbl_801A6074[], lbl_801A6080[];
    extern LNode14167C *HSD_SListAllocAndPrepend(LNode14167C *, void *);
    extern void HSD_LObjDeleteCurrent(void *);
    LNode14167C **pp;
    LNode14167C *n;
    if (arg0 != 0) {
        for (n = lbl_801FFEE4; n != 0; n = n->next) {
            if ((void *)n->data == arg0) {
                HSD_LObjDeleteCurrent(arg0);
                break;
            }
        }
        if (arg0 != 0) {
            ((Obj14167C *)arg0)->cnt++;
            if (((Obj14167C *)arg0)->cnt == 0xFFFF) {
                __assert(lbl_801A6074, 0x5D, lbl_801A6080);
            }
        }
        pp = &lbl_801FFEE4;
        while (*pp != 0) {
            u8 p = prio14167C(arg0);
            if (prio14167C((Obj14167C *)(*pp)->data) > p) {
                break;
            }
            pp = (LNode14167C **)*pp;
        }
        *pp = HSD_SListAllocAndPrepend(*pp, arg0);
    }
}
void fn_8014179C(void *arg0) {
    LNode14179C *p;
    for (p = arg0; p != 0; p = p->next) {
        HSD_LObjAddCurrent(p);
    }
}
void HSD_LObjDeleteCurrent(Obj141EDC *arg0) {
    extern LNode14167C *lbl_801FFEE4;
    extern LNode14167C *HSD_SListRemove(LNode14167C *);
    s32 *p;
    s32 i;
    s32 r;
    u16 v;
    LNode14167C **pp;
    if (arg0 != NULL) {
        for (pp = &lbl_801FFEE4; *pp != NULL; pp = (LNode14167C **)*pp) {
            if ((void *)(*pp)->data == (void *)arg0) {
                p = lbl_801F99D0;
                for (i = 0; i < 9; i++) {
                    if ((void *)arg0 == (void *)p[i]) {
                        p[i] = 0;
                    }
                }
                *pp = HSD_SListRemove(*pp);
                if (arg0 != NULL) {
                    v = *(u16 *)((u8 *)arg0 + 4);
                    r = ((u16)0xFFFF == v);
                    switch (r) {
                    case 0:
                        *(u16 *)((u8 *)arg0 + 4) = v - 1;
                        r = (v == 0);
                        break;
                    default:
                        break;
                    }
                    if (r != 0 && arg0 != NULL) {
                        (*(void (**)(void *))(*(u8 **)arg0 + 0x30))(arg0);
                        (*(void (**)(void *))(*(u8 **)arg0 + 0x34))(arg0);
                    }
                }
                break;
            }
        }
    }
}
void HSD_LObjDeleteCurrentAll(void *arg0) {
    extern LNode14167C *lbl_801FFEE4;
    extern LNode14167C *HSD_SListRemove(LNode14167C *);
    extern s32 lbl_801FFEE8;
    extern void HSD_LObjDeleteCurrent(void *);
    int i;
    s32 r;
    register u16 v;
    Obj14167C *obj;
    u16 *cp;
    LNode14179C *p;
    if ((p = arg0) != 0) {
        for (; p != 0; p = p->next) {
            HSD_LObjDeleteCurrent(p);
        }
    } else {
        for (i = 0; i < 9; i++) {
            lbl_801F99D0[i] = 0;
        }
        lbl_801FFEE8 = 0;
        while (lbl_801FFEE4) {
            if ((obj = (Obj14167C *)lbl_801FFEE4->data) != NULL) {
                cp = &obj->cnt;
                v = *cp;
                r = (v == 0xFFFF);
                switch (r) {
                case 0:
                    *cp = v - 1;
                    r = (v == 0);
                    break;
                default:
                    break;
                }
                if (r != 0) {
                    if (obj != NULL) {
                        (*(void (**)(void *))((u8 *)obj->vt + 0x30))(obj);
                        (*(void (**)(void *))((u8 *)obj->vt + 0x34))(obj);
                    }
                }
            }
            lbl_801FFEE4 = HSD_SListRemove(lbl_801FFEE4);
        }
    }
}
void HSD_LObjSetCurrentAll(void *arg0) {
    extern LNode14167C *lbl_801FFEE4;
    extern LNode14167C *HSD_SListRemove(LNode14167C *);
    extern s32 lbl_801FFEE8;
    s32 pad[2];
    s32 r;
    register u16 v;
    Obj14167C *obj;
    u16 *cp;
    int i;
    for (i = 0; i < 9; i++) {
        lbl_801F99D0[i] = 0;
    }
    lbl_801FFEE8 = 0;
    while (lbl_801FFEE4) {
        if ((obj = (Obj14167C *)lbl_801FFEE4->data) != NULL) {
            cp = &obj->cnt;
            v = *cp;
            r = (v == 0xFFFF);
            switch (r) {
            case 0:
                *cp = v - 1;
                r = (v == 0);
                break;
            default:
                break;
            }
            if (r != 0) {
                if (obj != NULL) {
                    (*(void (**)(void *))((u8 *)obj->vt + 0x30))(obj);
                    (*(void (**)(void *))((u8 *)obj->vt + 0x34))(obj);
                }
            }
        }
        lbl_801FFEE4 = HSD_SListRemove(lbl_801FFEE4);
    }
    HSD_LObjAddCurrent(arg0);
}
void fn_80141BF4(void *arg0) {
    extern LNode14167C *lbl_801FFEE4;
    extern LNode14167C *HSD_SListRemove(LNode14167C *);
    extern s32 lbl_801FFEE8;
    LNode14179C *q;
    s32 pad[2];
    s32 r;
    register u16 v;
    Obj14167C *obj;
    u16 *cp;
    int i;
    for (i = 0; i < 9; i++) {
        lbl_801F99D0[i] = 0;
    }
    lbl_801FFEE8 = 0;
    while (lbl_801FFEE4) {
        if ((obj = (Obj14167C *)lbl_801FFEE4->data) != NULL) {
            cp = &obj->cnt;
            v = *cp;
            r = (v == 0xFFFF);
            switch (r) {
            case 0:
                *cp = v - 1;
                r = (v == 0);
                break;
            default:
                break;
            }
            if (r != 0) {
                if (obj != NULL) {
                    (*(void (**)(void *))((u8 *)obj->vt + 0x30))(obj);
                    (*(void (**)(void *))((u8 *)obj->vt + 0x34))(obj);
                }
            }
        }
        lbl_801FFEE4 = HSD_SListRemove(lbl_801FFEE4);
    }
    for (q = arg0; q != 0; q = q->next) {
        HSD_LObjAddCurrent(q);
    }
}
void *HSD_LObjGetCurrentByType(u32 arg0) {
    extern LNode141D4C *lbl_801FFEE4;
    LNode141D4C *n = lbl_801FFEE4;
    u32 m = arg0 & 3;
    while (n != 0) {
        if (m == (n->data->flags & 3)) {
            return n->data;
        }
        n = n->next;
    }
    return 0;
}
s32 HSD_LightID2Index(s32 arg0) {
    s32 r;
    switch (arg0) {
    case 0x1: r = 0; break;
    case 0x2: r = 1; break;
    case 0x4: r = 2; break;
    case 0x8: r = 3; break;
    case 0x10: r = 4; break;
    case 0x20: r = 5; break;
    case 0x40: r = 6; break;
    case 0x80: r = 7; break;
    case 0x100: r = 8; break;
    default:
        __assert(&lbl_801FF0D0, 0x487, &lbl_801FF0D8);
        break;
    }
    return r;
}
s32 HSD_Index2LightID(u32 arg0) {
    switch (arg0) {
    case 0: return 1;
    case 1: return 2;
    case 2: return 4;
    case 3: return 8;
    case 4: return 0x10;
    case 5: return 0x20;
    case 6: return 0x40;
    case 7: return 0x80;
    case 8: return 0x100;
    default: return 0;
    }
}
void HSD_LObjRemoveAll(void **arg0) {
    void HSD_LObjDeleteCurrent(void *);
    u16 lim = 0xFFFF;
    void **next;
    void **p = arg0;
    while (p != NULL) {
        u16 *cp;
        u16 v;
        s32 r;
        next = (void **)p[3];
        HSD_LObjDeleteCurrent(p);
        if (p != NULL) {
            cp = (u16 *)((char *)p + 4);
            v = *cp;
            r = (lim == v);
            switch (r) {
            case 0:
                *cp = v - 1;
                r = (v == 0);
                break;
            default:
                break;
            }
            if (r != 0 && p != NULL) {
                void **vt = (void **)p[0];
                ((void (*)(void *, void *))vt[0x30 / 4])(p, vt);
                vt = (void **)p[0];
                ((void (*)(void *, void *))vt[0x34 / 4])(p, vt);
            }
        }
        p = next;
    }
}
void HSD_LObjSetColor(void *arg0, s32 *arg1) {
    M2C_FIELD(arg0, s32 *, 0x10) = (s32) *arg1;
}
void HSD_LObjSetSpot(void *arg0, f32 farg0, s32 arg1) {
    if (arg0 != NULL) {
        M2C_FIELD(arg0, f32 *, 0x20) = farg0;
        M2C_FIELD(arg0, s32 *, 0x24) = arg1;
    }
}
void HSD_LObjSetDistAttn(void *arg0, f32 farg0, f32 farg1, s32 arg1) {
    if (arg0 != NULL) {
        M2C_FIELD(arg0, f32 *, 0x2C) = farg0;
        M2C_FIELD(arg0, f32 *, 0x28) = farg1;
        M2C_FIELD(arg0, s32 *, 0x30) = arg1;
    }
}
void HSD_LObjSetPosition(void *arg0, s32 arg1) {
    struct S { char pad[0x18]; void *unk18; } *p = arg0;
    extern void HSD_WObjSetPosition(void *, s32);
    extern void *HSD_WObjAlloc();
    extern M2C_UNK __assert(M2C_UNK *, M2C_UNK, M2C_UNK *);
    extern M2C_UNK lbl_801A60CC[];
    extern M2C_UNK lbl_801FF0D0;
    extern M2C_UNK lbl_801FF0E4;
    if (p == NULL) {
        __assert(&lbl_801FF0D0, 0x54E, &lbl_801FF0E4);
    }
    if (p->unk18 == NULL) {
        p->unk18 = HSD_WObjAlloc();
        if (p->unk18 == NULL) {
            __assert(&lbl_801FF0D0, 0x551, lbl_801A60CC);
        }
    }
    HSD_WObjSetPosition(p->unk18, arg1);
}
s32 HSD_LObjGetPosition(void *arg0) {
    extern void HSD_WObjGetPosition();
    if (arg0 != NULL && *(void **)((char *)arg0 + 0x18) != NULL) {
        HSD_WObjGetPosition(*(void **)((char *)arg0 + 0x18));
        return 1;
    }
    return 0;
}
void HSD_LObjSetInterest(void *arg0, s32 arg1) {
    struct S { char pad[0x1C]; void *unk1C; } *p = arg0;
    extern void HSD_WObjSetPosition(void *, s32);
    extern void *HSD_WObjAlloc();
    extern M2C_UNK __assert(M2C_UNK *, M2C_UNK, M2C_UNK *);
    extern M2C_UNK lbl_801A60DC[];
    extern M2C_UNK lbl_801FF0D0;
    extern M2C_UNK lbl_801FF0E4;
    if (p == NULL) {
        __assert(&lbl_801FF0D0, 0x572, &lbl_801FF0E4);
    }
    if (p->unk1C == NULL) {
        p->unk1C = HSD_WObjAlloc();
        if (p->unk1C == NULL) {
            __assert(&lbl_801FF0D0, 0x575, lbl_801A60DC);
        }
    }
    HSD_WObjSetPosition(p->unk1C, arg1);
}
extern void HSD_WObjGetPosition();
s32 HSD_LObjGetInterest(void *arg0) {
    if (arg0 != NULL && *(void **)((char *)arg0 + 0x1C) != NULL) {
        HSD_WObjGetPosition(*(void **)((char *)arg0 + 0x1C));
        return 1;
    }
    return 0;
}
void *HSD_LObjAlloc(void) {
    extern void *hsdNew();
    extern M2C_UNK __assert(M2C_UNK *, M2C_UNK, M2C_UNK *);
    extern char lbl_801A5FF8[];
    extern M2C_UNK lbl_801FF0D0;
    extern M2C_UNK lbl_801FF0EC;
    extern char *lbl_801FFEE0;
    void *var_r31;

    var_r31 = hsdNew(lbl_801FFEE0 ? lbl_801FFEE0 : lbl_801A5FF8);
    if (var_r31 == NULL) {
        __assert(&lbl_801FF0D0, 0x5BB, &lbl_801FF0EC);
    }
    return var_r31;
}
s32 HSD_LObjGetPositionWObj(void *arg0) {
    if (arg0 != NULL) {
        return M2C_FIELD(arg0, s32 *, 0x18);
    }
    return 0;
}
s32 HSD_LObjGetInterestWObj(void *arg0) {
    if (arg0 != NULL) {
        return M2C_FIELD(arg0, s32 *, 0x1C);
    }
    return 0;
}
static inline s32 ref_DEC(RcObj142200 *obj) {
    u16 *ref_count = &obj->cnt;
    s32 ret;
    return (ret = ((u16)0xFFFF == *ref_count)) ? ret : (*ref_count)-- == 0;
}
static inline void HSD_WObjUnref(RcObj142200 *wobj) {
    if (wobj != NULL) {
        if (ref_DEC(wobj) && wobj != NULL) {
            (*(void (**)(void *))((u8 *)wobj->vt + 0x30))(wobj);
            (*(void (**)(void *))((u8 *)wobj->vt + 0x34))(wobj);
        }
    }
}
static inline void HSD_LObjSetPositionWObj(Dst142200 *lobj, RcObj142200 *wobj) {
    if (lobj != NULL) {
        HSD_WObjUnref(lobj->objA);
        lobj->objA = wobj;
    }
}
static inline void HSD_LObjSetInterestWObj(Dst142200 *lobj, RcObj142200 *wobj) {
    if (lobj != NULL) {
        HSD_WObjUnref(lobj->objB);
        lobj->objB = wobj;
    }
}
static inline void HSD_LObjSetAttnA(Dst142200 *lobj, f32 a0, f32 a1, f32 a2) {
    if (lobj != NULL) {
        lobj->f20 = a0;
        lobj->f24 = a1;
        lobj->f28 = a2;
    }
}
static inline void HSD_LObjSetAttnK(Dst142200 *lobj, f32 k0, f32 k1, f32 k2) {
    if (lobj != NULL) {
        lobj->f2C = k0;
        lobj->f30 = k1;
        lobj->f34 = k2;
    }
}
static inline void HSD_LObjSetAttn(Dst142200 *lobj, f32 a0, f32 a1, f32 a2, f32 k0, f32 k1, f32 k2) {
    HSD_LObjSetAttnA(lobj, a0, a1, a2);
    HSD_LObjSetAttnK(lobj, k0, k1, k2);
}
s32 LObjLoad(Dst142200 *self, Src142200 *src) {
    extern char lbl_801A6110[];
    extern M2C_UNK lbl_801FF0D0;
    extern M2C_UNK lbl_801FF0F0;
    extern void *HSD_WObjLoadDesc(s32);
    extern void HSD_Panic(void *, s32, void *);
    extern void OSReport(const char *, ...);
    f32 *s;

    HSD_LObjSetColor(self, &src->i0C);
    HSD_LObjSetFlags(self, src->flags);
    switch (src->flags & 3) {
    case 0:
        break;
    case 1:
        HSD_LObjSetPositionWObj(self, HSD_WObjLoadDesc(src->i10));
        break;
    case 2:
        HSD_LObjSetPositionWObj(self, HSD_WObjLoadDesc(src->i10));
        if (src->flagsA & 1) {
            HSD_LObjSetFlags(self, 0x40);
            s = src->vals;
            HSD_LObjSetAttnK(self, s[3], s[4], s[5]);
        } else {
            s = src->vals;
            HSD_LObjSetDistAttn(self, s[1], s[0], ((s32 *)s)[2]);
        }
        break;
    case 3:
        HSD_LObjSetPositionWObj(self, HSD_WObjLoadDesc(src->i10));
        HSD_LObjSetInterestWObj(self, HSD_WObjLoadDesc(src->i14));
        if (src->flagsA != 0) {
            HSD_LObjSetFlags(self, 0x40);
            s = src->vals;
            HSD_LObjSetAttn(self, s[0], s[1], s[2], s[3], s[4], s[5]);
        } else {
            s = src->vals;
            HSD_LObjSetDistAttn(self, s[3], s[2], ((s32 *)s)[4]);
            s = src->vals;
            HSD_LObjSetSpot(self, s[0], ((s32 *)s)[1]);
        }
        break;
    default:
        OSReport(lbl_801A6110, src->flags);
        HSD_Panic(&lbl_801FF0D0, 0x63F, &lbl_801FF0F0);
        break;
    }
    return 0;
}
void *HSD_LObjLoadDesc(void **arg0) {
    extern u32 hsdSearchClassInfo();
    extern void **hsdNew();
    extern M2C_UNK __assert(M2C_UNK *, M2C_UNK, M2C_UNK *);
    extern char lbl_801A5FF8[];
    extern char *lbl_801FFEE0;
    extern M2C_UNK lbl_801FF0D0;
    extern M2C_UNK lbl_801FF0EC;
    extern M2C_UNK lbl_801FF0F4;
    void *head;
    void **tail = &head;
    void **var_r31;
    s32 pad[2];

    while (arg0 != NULL) {
        if ((*arg0 == NULL) || (hsdSearchClassInfo(*arg0) == 0U)) {
            var_r31 = hsdNew(lbl_801FFEE0 ? lbl_801FFEE0 : lbl_801A5FF8);
            if (var_r31 == NULL) {
                __assert(&lbl_801FF0D0, 0x5BB, &lbl_801FF0EC);
            }
            *tail = var_r31;
        } else {
            *tail = hsdNew();
            if (*tail == NULL) {
                __assert(&lbl_801FF0D0, 0x661, &lbl_801FF0F4);
            }
        }
        ((void (*)(void *, void *))(*(void ***)*tail)[0x3C / 4])(*tail, arg0);
        arg0 = (void **)arg0[1];
        tail = (void **)((char *)*tail + 0xC);
    }
    *tail = NULL;
    return head;
}
void HSD_LObjAddAnimAll(char *a, char *b) {
    void *HSD_AObjLoadDesc(void *);
    void HSD_AObjRemove();
    void HSD_WObjAddAnim(void *, void *);
    char *p;
    char *q;
    if (a == NULL) {
        return;
    }
    for (p = a, q = b; p != NULL; p = p ? *(char **)(p + 0xC) : NULL, q = q ? *(char **)q : NULL) {
        if (p != NULL && q != NULL) {
            if (*(void **)(p + 0x48) != NULL) {
                HSD_AObjRemove(*(void **)(p + 0x48));
            }
            *(void **)(p + 0x48) = HSD_AObjLoadDesc(*(void **)(q + 4));
            HSD_WObjAddAnim(p != NULL ? *(void **)(p + 0x18) : NULL, *(void **)(q + 8));
            HSD_WObjAddAnim(p != NULL ? *(void **)(p + 0x1C) : NULL, *(void **)(q + 0xC));
        }
    }
}
void LObjRelease(void *arg0) {
    extern M2C_UNK HSD_AObjRemove(s32);
    extern char lbl_801A5FF8[];
    char *self = (char *)arg0;
    void **obj;
    s32 pad[2];
    HSD_AObjRemove(*(s32 *)(self + 0x48));
    obj = self != NULL ? *(void ***)(self + 0x18) : NULL;
    if (obj != NULL) {
        int r;
        u16 v = *(u16 *)((u8 *)obj + 4);
        r = ((u16)0xFFFF == v);
        switch (r) {
        case 0:
            *(u16 *)((u8 *)obj + 4) = v - 1;
            r = (v == 0);
            break;
        default:
            break;
        }
        if (r != 0 && obj != NULL) {
            (*(void (**)(void *))((u8 *)obj[0] + 0x30))(obj);
            (*(void (**)(void *))((u8 *)obj[0] + 0x34))(obj);
        }
    }
    obj = self != NULL ? *(void ***)(self + 0x1C) : NULL;
    if (obj != NULL) {
        int r;
        u16 v = *(u16 *)((u8 *)obj + 4);
        r = ((u16)0xFFFF == v);
        switch (r) {
        case 0:
            *(u16 *)((u8 *)obj + 4) = v - 1;
            r = (v == 0);
            break;
        default:
            break;
        }
        if (r != 0 && obj != NULL) {
            (*(void (**)(void *))((u8 *)obj[0] + 0x30))(obj);
            (*(void (**)(void *))((u8 *)obj[0] + 0x34))(obj);
        }
    }
    (*(void (**)(void *))(*(char **)(lbl_801A5FF8 + 0x14) + 0x30))(self);
}
extern char lbl_801A5FF8[];
extern u32 lbl_801FFEE0;
extern u32 lbl_801FFEE4;
void LObjAmnesia(void *);
void LObjAmnesia(void *self) {
    if ((u32)self == lbl_801FFEE0) {
        lbl_801FFEE0 = 0;
    }
    if ((u32)self == (u32)lbl_801A5FF8) {
        lbl_801FFEE4 = 0;
    }
    (*(void (**)(void *))(*(char **)(lbl_801A5FF8 + 0x14) + 0x38))(self);
}
void LObjInfoInit(void) {
    extern char lbl_801A5FF8[];
    extern char lbl_801A71B0[];
    void hsdInitClassInfo(void *, void *, void *, void *, int, int);
    void LObjRelease(void *);
    void LObjAmnesia(void *);
    void LObjLoad(void *);
    void LObjUpdateFunc(void *);
    hsdInitClassInfo(lbl_801A5FF8, lbl_801A71B0, lbl_801A5FF8 + 0x13C, lbl_801A5FF8 + 0x154, 0x44, 0xD4);
    *(void **)(lbl_801A5FF8 + 0x30) = LObjRelease;
    *(void **)(lbl_801A5FF8 + 0x38) = LObjAmnesia;
    *(void **)(lbl_801A5FF8 + 0x3C) = LObjLoad;
    *(void **)(lbl_801A5FF8 + 0x40) = LObjUpdateFunc;
}