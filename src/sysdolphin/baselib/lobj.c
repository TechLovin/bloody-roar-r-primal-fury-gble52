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
    RcObj142200 *objA; RcObj142200 *objB; f32 a0; f32 a1; f32 a2; f32 k0; f32 k1; f32 k2;
} Dst142200;
typedef struct Src142200 {
    u8 pad0[8]; u16 flags; u16 attnflags; GXColor color; s32 position; s32 interest; f32 *vals;
} Src142200;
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
static HSD_LObj *lobjActive[9];

#define HSD_OBJ_NOREF ((u16) -1)

#define GXInitLightShininess(lobj, shininess) \
    (GXInitLightAttn(lobj, 0.0F, 0.0F, 1.0F, (shininess) / 2.0F, 0.0F, 1.0F - (shininess) / 2.0F))

typedef struct HSD_Obj HSD_Obj;

typedef struct HSD_ObjInfo {
    /* 0x00 */ u8 pad0[0x30];
    /* 0x30 */ void (*release)(HSD_Obj *);
    /* 0x34 */ void (*destroy)(HSD_Obj *);
} HSD_ObjInfo;

struct HSD_Obj {
    /* 0x00 */ HSD_ObjInfo *class_info;
    /* 0x04 */ u16 ref_count;
};

static inline BOOL ref_DEC(void *o) {
    BOOL ret;
    if ((ret = (M2C_FIELD(o, u16 *, 4) == HSD_OBJ_NOREF))) {
        return ret;
    }
    return M2C_FIELD(o, u16 *, 4)-- == 0;
}

static inline void hsdDelete(void *o) {
    if (o != NULL) {
        ((HSD_Obj *) o)->class_info->release(o);
        ((HSD_Obj *) o)->class_info->destroy(o);
    }
}

static inline void HSD_LObjUnref(HSD_LObj *lobj) {
    if (lobj != NULL) {
        if (ref_DEC(lobj)) {
            hsdDelete(lobj);
        }
    }
}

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
    extern s32 lobjMaskDiffuse;
    return lobjMaskDiffuse;
}
s32 HSD_LObjGetLightMaskAttnFunc(void) {
    extern s32 lobjMaskAttnFunc;
    return lobjMaskAttnFunc;
}
s32 HSD_LObjGetLightMaskAlpha(void) {
    extern s32 lobjMaskAlpha;
    return lobjMaskAlpha;
}
s32 HSD_LObjGetLightMaskSpecular(void) {
    extern s32 lobjMaskSpecular;
    return lobjMaskSpecular;
}
s32 HSD_LObjGetNbActive(void) {
    extern s32 lobjActiveCount;
    return lobjActiveCount;
}
HSD_LObj *HSD_LObjGetActiveByID(s32 id) {
    s32 i = HSD_LightID2Index(id);
    if (i >= 0 && i < 9) {
        return (HSD_LObj *)lobjActive[i];
    }
    return NULL;
}
HSD_LObj *HSD_LObjGetActiveByIndex(s32 i) {
    if (i >= 0 && i < 8) {
        return (HSD_LObj *)lobjActive[i];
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
    extern void GXInitLightAttn(void*, f32, f32, f32, f32, f32, f32);
    extern void GXInitLightColor(void*, s32*);
    extern void GXLoadLightObjImm(void*, s32);
    s32 tmp;
    s32 pad;
    u16 fl = *(u16*)(self + 8);
    if ((fl & 0x20) || (fl & 3) == 0) {
        return;
    }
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
            *(f32*)(self + 0x38) = val;
            GXInitLightShininess(self + 0x94, val);
            *(u16*)(self + 8) |= 0x100;
        }
        if (*(u16*)(self + 8) & 0x100) {
            GXLoadLightObjImm(self + 0x94, *(s32*)(self + 0x90));
            *(u16*)(self + 8) &= ~0x100;
        }
    }
}
void HSD_LObjSetupSpecularInit(s32 arg) {
    extern void PSVECSubtract(void *, void *, void *);
    extern void PSVECAdd(void *, void *, void *);
    extern void GXInitLightDir(void *, f32, f32, f32);
    f32 *pmtx = (f32 *)arg;
    s32 i;
    s32 num;
    HSD_LObj *lobj;
    f32 ncdir[3];
    f32 cdir[3];
    f32 half[3];
    f32 ldir[3];

    cdir[0] = pmtx[3];
    cdir[1] = pmtx[7];
    cdir[2] = pmtx[11];
    PSVECNormalize(cdir, ncdir);
    num = HSD_LObjGetNbActive();
    for (i = 0; i < num; i++) {
        lobj = HSD_LObjGetActiveByIndex(i);
        if (lobj->spec_id != 0) {
            switch (lobj->flags & 3) {
            case 2:
            case 3:
                PSVECSubtract(cdir, lobj->lvec, ldir);
                PSVECNormalize(ldir, ldir);
                PSVECAdd(ldir, ncdir, half);
                break;
            case 1:
                PSVECAdd(lobj->lvec, ncdir, half);
                break;
            default:
                __assert(&lbl_801FF0D0, 0x26B, &lbl_801FF0D8);
                break;
            }
            PSVECNormalize(half, half);
            GXInitLightDir(lobj->spec_lightobj, half[0], half[1], half[2]);
            lobj->flags |= 0x100;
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
    extern s32 lobjMaskSpecular;
    s32 sp2C;
    *(s32 *)(self + 0x90) = arg2;
    if (arg2 != 0) {
        s32 *p = &sp2C;
        sp2C = *(s32 *)(self + 0x10);
        GXInitLightColor(self + 0x94, p);
        *(f32 *)(self + 0x38) = 50.0F;
        GXInitLightShininess(self + 0x94, *(f32 *)(self + 0x38));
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
        lobjMaskSpecular |= arg2;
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
        GXInitLightAttn(arg0 + 0x50, 1.0f, 0.0f, 0.0f, *(f32 *)(arg0 + 0x2C), *(f32 *)(arg0 + 0x30), *(f32 *)(arg0 + 0x34));
        return;
    } else {
        f32 a = *(f32 *)(arg0 + 0x28);
        f32 b = *(f32 *)(arg0 + 0x2C);
        s32 c = *(s32 *)(arg0 + 0x30);
        GXInitLightDistAttn(arg0 + 0x50, c, b, a);
        GXInitLightSpot(arg0 + 0x50, 0, 0.0f);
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
static inline u32 get_light_flags(HSD_LObj *lobj) {
    return lobj->flags;
}
static inline void clear_active_lights(HSD_LObj **active_lights) {
    int i;
    for (i = 0; i < 9; i++) {
        active_lights[i] = NULL;
    }
}
static inline u32 get_light_type(HSD_LObj *lobj) {
    return lobj->flags & 3;
}
static inline HSD_LObj *get_active_by_id(HSD_LObj **active_lights, s32 id) {
    s32 i = HSD_LightID2Index(id);
    if (i >= 0 && i < 9) {
        return active_lights[i];
    }
    return NULL;
}
static inline HSD_LObj *get_light_in_slot(HSD_LObj **slot, s32 i) {
    if (i >= 0 && i < 8) {
        return *slot;
    }
    return NULL;
}
static inline void activate_light(HSD_LObj **active_lights, HSD_LObj *lobj) {
    extern s32 lobjActiveCount;
    extern s32 HSD_Index2LightID(u32);
    s32 idx;
    if (get_light_type(lobj) == 0) {
        idx = 8;
        if (active_lights[8] != NULL) {
            return;
        }
    } else {
        idx = lobjActiveCount++;
    }
    active_lights[idx] = lobj;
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
    extern s32 lobjMaskDiffuse, lobjMaskAttnFunc, lobjMaskAlpha;
    extern void GXInitLightColor(void *, GXColor);
    GXInitLightColor(lobj->lightobj, lobj->color);
    lobj->hw_color = lobj->color;
    lobj->flags |= 0x80;
    switch (get_light_type(lobj)) {
    case 1:
        break;
    case 2:
    case 3:
        lobjMaskAttnFunc |= lobj->id;
        break;
    default:
        __assert(&lbl_801FF0D0, 0x283, &lbl_801FF0D8);
        break;
    }
    if (lobj->flags & 4) {
        lobjMaskDiffuse |= lobj->id;
    }
    if (lobj->flags & 0x10) {
        lobjMaskAlpha |= lobj->id;
    }
}
void HSD_LObjSetupInit(u8 *cobj) {
    typedef struct LightList { struct LightList *next; HSD_LObj *data; } LightList;
    extern LightList *lobjCurrentList;
    extern s32 lobjActiveCount, lobjMaskDiffuse, lobjMaskSpecular, lobjMaskAttnFunc, lobjMaskAlpha;
    extern void HSD_LObjSetup(HSD_LObj *, GXColor, f32);
    extern void setup_spec_lightobj(void *, void *, s32);
    extern void setup_point_lightobj(void *, void *);
    extern void setup_spot_lightobj(void *, void *);
    extern s32 HSD_Index2LightID(u32);
    void *vmtx = cobj + 0x54;
    int num = 0;
    LightList *list;
    HSD_LObj *lobj;
    int i;
    int nb_active;
    HSD_LObj *active;

    lobjMaskDiffuse = 0;
    lobjMaskSpecular = 0;
    lobjMaskAttnFunc = 0;
    lobjMaskAlpha = 0;
    clear_active_lights(lobjActive);
    lobjActiveCount = 0;
    for (list = lobjCurrentList; num < 8 && list != NULL; list = list->next) {
        lobj = list->data;
        if (lobj != NULL && !(lobj->flags & 0x20)) {
            u32 diff_spec = get_light_flags(lobj) & 0x1C;
            u32 type = get_light_type(lobj);
            if (diff_spec == 0) {
                continue;
            }
            activate_light(lobjActive, lobj);
            num = lobjActiveCount;
            lobj->spec_id = 0;
            switch (type) {
            case 0:
                continue;
            case 1:
                setup_infinite_lightobj(lobj, vmtx);
                break;
            case 2:
                setup_point_lightobj(lobj, vmtx);
                break;
            case 3:
                setup_spot_lightobj(lobj, vmtx);
                break;
            }
            if (diff_spec & 0x14) {
                setup_diffuse_lightobj(lobj);
            } else if (diff_spec & 8) {
                setup_spec_lightobj(lobj, vmtx, lobj->id);
            }
        }
    }
    if (HSD_LObjGetActiveByID(0x100) == NULL) {
        for (; list != NULL; list = list->next) {
            lobj = list->data;
            if (lobj != NULL && !(lobj->flags & 0x20) && get_light_type(lobj) == 0 && (lobj->flags & 0x14)) {
                activate_light(lobjActive, lobj);
                break;
            }
        }
    }
    nb_active = HSD_LObjGetNbActive();
    for (i = 0; num < 8 && i < nb_active; i++) {
        active = lobj = HSD_LObjGetActiveByIndex(i);
        if (active != NULL && (lobj->flags & 8) && (lobj->flags & 0x14)) {
            setup_spec_lightobj(active, vmtx, HSD_Index2LightID(num++));
        }
    }
    for (i = 0; i < nb_active; i++) {
        lobj = HSD_LObjGetActiveByIndex(i);
        if (lobj != NULL) {
            HSD_LObjSetup(lobj, lobj->color, lobj->shininess);
        }
    }
}
void HSD_LObjAddCurrent(void *arg0) {
    extern LNode14167C *lobjCurrentList;
    extern u8 lbl_801A6074[], lbl_801A6080[];
    extern LNode14167C *HSD_SListAllocAndPrepend(LNode14167C *, void *);
    extern void HSD_LObjDeleteCurrent(void *);
    LNode14167C **pp;
    LNode14167C *n;
    if (arg0 != 0) {
        for (n = lobjCurrentList; n != 0; n = n->next) {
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
        pp = &lobjCurrentList;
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
void lobjAddCurrentAll(void *arg0) {
    LNode14179C *p;
    for (p = arg0; p != 0; p = p->next) {
        HSD_LObjAddCurrent(p);
    }
}
void HSD_LObjDeleteCurrent(Obj141EDC *arg0) {
    extern LNode14167C *lobjCurrentList;
    extern LNode14167C *HSD_SListRemove(LNode14167C *);
    s32 *p;
    s32 i;
    s32 r;
    u16 v;
    LNode14167C **pp;
    if (arg0 != NULL) {
        for (pp = &lobjCurrentList; *pp != NULL; pp = (LNode14167C **)*pp) {
            if ((void *)(*pp)->data == (void *)arg0) {
                p = (s32 *)lobjActive;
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
    extern LNode14167C *lobjCurrentList;
    extern LNode14167C *HSD_SListRemove(LNode14167C *);
    extern s32 lobjActiveCount;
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
            lobjActive[i] = 0;
        }
        lobjActiveCount = 0;
        while (lobjCurrentList) {
            if ((obj = (Obj14167C *)lobjCurrentList->data) != NULL) {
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
            lobjCurrentList = HSD_SListRemove(lobjCurrentList);
        }
    }
}
static inline void delete_current_all(HSD_LObj *lobj) {
    extern LNode14167C *lobjCurrentList;
    extern LNode14167C *HSD_SListRemove(LNode14167C *);
    extern s32 lobjActiveCount;
    extern void HSD_LObjDeleteCurrent(void *);
    if (lobj != NULL) {
        for (; lobj != NULL; lobj = lobj->next) {
            HSD_LObjDeleteCurrent(lobj);
        }
    } else {
        clear_active_lights(lobjActive);
        lobjActiveCount = 0;
        while (lobjCurrentList) {
            HSD_LObjUnref((HSD_LObj *)lobjCurrentList->data);
            lobjCurrentList = HSD_SListRemove(lobjCurrentList);
        }
    }
}
void HSD_LObjSetCurrentAll(void *arg0) {
    delete_current_all(NULL);
    HSD_LObjAddCurrent(arg0);
}
void lobjSetCurrentAll(void *arg0) {
    delete_current_all(NULL);
    lobjAddCurrentAll(arg0);
}
void *HSD_LObjGetCurrentByType(u32 arg0) {
    extern LNode141D4C *lobjCurrentList;
    LNode141D4C *n = lobjCurrentList;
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

void HSD_LObjRemoveAll(HSD_LObj *lobj) {
    void HSD_LObjDeleteCurrent(void *);
    HSD_LObj *next;

    while (lobj != NULL) {
        next = lobj->next;
        HSD_LObjDeleteCurrent(lobj);
        HSD_LObjUnref(lobj);
        lobj = next;
    }
}
void HSD_LObjSetColor(void *arg0, GXColor color) {
    M2C_FIELD(arg0, GXColor *, 0x10) = color;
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
    struct S { char pad[0x18]; void *position; } *p = arg0;
    extern void HSD_WObjSetPosition(void *, s32);
    extern void *HSD_WObjAlloc();
    extern M2C_UNK __assert(M2C_UNK *, M2C_UNK, M2C_UNK *);
    extern M2C_UNK lbl_801A60CC[];
    extern M2C_UNK lbl_801FF0D0;
    extern M2C_UNK lbl_801FF0E4;
    if (p == NULL) {
        __assert(&lbl_801FF0D0, 0x54E, &lbl_801FF0E4);
    }
    if (p->position == NULL) {
        p->position = HSD_WObjAlloc();
        if (p->position == NULL) {
            __assert(&lbl_801FF0D0, 0x551, lbl_801A60CC);
        }
    }
    HSD_WObjSetPosition(p->position, arg1);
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
    struct S { char pad[0x1C]; void *interest; } *p = arg0;
    extern void HSD_WObjSetPosition(void *, s32);
    extern void *HSD_WObjAlloc();
    extern M2C_UNK __assert(M2C_UNK *, M2C_UNK, M2C_UNK *);
    extern M2C_UNK lbl_801A60DC[];
    extern M2C_UNK lbl_801FF0D0;
    extern M2C_UNK lbl_801FF0E4;
    if (p == NULL) {
        __assert(&lbl_801FF0D0, 0x572, &lbl_801FF0E4);
    }
    if (p->interest == NULL) {
        p->interest = HSD_WObjAlloc();
        if (p->interest == NULL) {
            __assert(&lbl_801FF0D0, 0x575, lbl_801A60DC);
        }
    }
    HSD_WObjSetPosition(p->interest, arg1);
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
    extern char hsdLObj[];
    extern M2C_UNK lbl_801FF0D0;
    extern M2C_UNK lbl_801FF0EC;
    extern char *lobjDefaultClass;
    void *var_r31;

    var_r31 = hsdNew(lobjDefaultClass ? lobjDefaultClass : hsdLObj);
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
static inline void HSD_LObjSetAttnA(Dst142200 *lobj, f32 a0, f32 a1, f32 a2) {
    if (lobj != NULL) {
        lobj->a0 = a0;
        lobj->a1 = a1;
        lobj->a2 = a2;
    }
}
static inline void HSD_LObjSetAttnK(Dst142200 *lobj, f32 k0, f32 k1, f32 k2) {
    if (lobj != NULL) {
        lobj->k0 = k0;
        lobj->k1 = k1;
        lobj->k2 = k2;
    }
}
static inline void HSD_LObjSetAttn(Dst142200 *lobj, f32 a0, f32 a1, f32 a2, f32 k0, f32 k1, f32 k2) {
    HSD_LObjSetAttnA(lobj, a0, a1, a2);
    HSD_LObjSetAttnK(lobj, k0, k1, k2);
}
static inline void HSD_WObjUnref(void *wobj) {
    if (wobj != NULL) {
        if (ref_DEC(wobj)) {
            hsdDelete(wobj);
        }
    }
}
static inline void HSD_LObjSetPositionWObj(Dst142200 *lobj, void *wobj) {
    if (lobj != NULL) {
        HSD_WObjUnref(lobj->objA);
        lobj->objA = wobj;
    }
}
static inline void HSD_LObjSetInterestWObj(Dst142200 *lobj, void *wobj) {
    if (lobj != NULL) {
        HSD_WObjUnref(lobj->objB);
        lobj->objB = wobj;
    }
}
s32 LObjLoad(Dst142200 *self, Src142200 *src) {
    extern char lbl_801A6110[];
    extern M2C_UNK lbl_801FF0D0;
    extern M2C_UNK lbl_801FF0F0;
    extern void *HSD_WObjLoadDesc(s32);
    extern void HSD_Panic(void *, s32, void *);
    extern void OSReport(const char *, ...);
    f32 *s;

    HSD_LObjSetColor(self, src->color);
    HSD_LObjSetFlags(self, src->flags);
    switch (src->flags & 3) {
    case 0:
        break;
    case 1:
        HSD_LObjSetPositionWObj(self, HSD_WObjLoadDesc(src->position));
        break;
    case 2:
        HSD_LObjSetPositionWObj(self, HSD_WObjLoadDesc(src->position));
        if (src->attnflags & 1) {
            HSD_LObjSetFlags(self, 0x40);
            s = src->vals;
            HSD_LObjSetAttnK(self, s[3], s[4], s[5]);
        } else {
            s = src->vals;
            HSD_LObjSetDistAttn(self, s[1], s[0], ((s32 *)s)[2]);
        }
        break;
    case 3:
        HSD_LObjSetPositionWObj(self, HSD_WObjLoadDesc(src->position));
        HSD_LObjSetInterestWObj(self, HSD_WObjLoadDesc(src->interest));
        if (src->attnflags != 0) {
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
    extern char hsdLObj[];
    extern char *lobjDefaultClass;
    extern M2C_UNK lbl_801FF0D0;
    extern M2C_UNK lbl_801FF0EC;
    extern M2C_UNK lbl_801FF0F4;
    void *head;
    void **tail = &head;
    void **var_r31;
    s32 pad[2];

    while (arg0 != NULL) {
        if ((*arg0 == NULL) || (hsdSearchClassInfo(*arg0) == 0U)) {
            var_r31 = hsdNew(lobjDefaultClass ? lobjDefaultClass : hsdLObj);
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
    extern char hsdLObj[];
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
    (*(void (**)(void *))(*(char **)(hsdLObj + 0x14) + 0x30))(self);
}
extern char hsdLObj[];
extern u32 lobjDefaultClass;
extern u32 lobjCurrentList;
void LObjAmnesia(void *);
void LObjAmnesia(void *self) {
    if ((u32)self == lobjDefaultClass) {
        lobjDefaultClass = 0;
    }
    if ((u32)self == (u32)hsdLObj) {
        lobjCurrentList = 0;
    }
    (*(void (**)(void *))(*(char **)(hsdLObj + 0x14) + 0x38))(self);
}
void LObjInfoInit(void) {
    extern char hsdLObj[];
    extern char hsdObj[];
    void hsdInitClassInfo(void *, void *, void *, void *, int, int);
    void LObjRelease(void *);
    void LObjAmnesia(void *);
    void LObjLoad(void *);
    void LObjUpdateFunc(void *);
    hsdInitClassInfo(hsdLObj, hsdObj, hsdLObj + 0x13C, hsdLObj + 0x154, 0x44, 0xD4);
    *(void **)(hsdLObj + 0x30) = LObjRelease;
    *(void **)(hsdLObj + 0x38) = LObjAmnesia;
    *(void **)(hsdLObj + 0x3C) = LObjLoad;
    *(void **)(hsdLObj + 0x40) = LObjUpdateFunc;
}