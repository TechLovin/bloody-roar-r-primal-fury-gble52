/* 0x801398E0-0x8013C7DC. File name from an assert. */
#include "common.h"
#include "dolphin/gx/GXEnum.h"

extern void HSD_AObjInterpretAnim();
extern s32 *tbl;
typedef struct Obj139AF4 {
    u8 pad0[0x18]; f32 rotX; f32 rotY; f32 rotZ; f32 f24; f32 scaleX; f32 scaleY; u8 pad30[4]; f32 transX; f32 transY;
    u8 pad3C[0x10]; u32 flags; f32 blending; u8 pad54[4]; void **imagedesc; u8 pad5C[4]; f32 *lod; u8 pad64[4];
    void **imagetbl; u8 *tluttbl; u8 tlut_no; u8 pad71[0x37]; u8 *tev;
} Obj139AF4;
extern f32 lbl_80201AA0;
extern char lbl_801A550C[];
void hsdFreeMemPiece(void *, int);
typedef struct TexInfo { u32 lut; u32 fmt; s32 tlut_name; u16 n_entries; } TexInfo;
typedef struct DrawInfo { u32 img_ptr; u16 width; u16 height; GXTexFmt format; u32 mipmap; f32 minLOD; f32 maxLOD; } DrawInfo;
typedef struct MatInfo { s32 minFilt; f32 LODBias; u8 bias_clamp; u8 edgeLODEnable; s32 max_anisotropy; } MatInfo;
typedef struct DrawNode { u8 pad0[8]; struct DrawNode *next; s32 id; u8 pad10[0x30]; s32 wrap_s; s32 wrap_t; u8 pad48[0xC]; s32 magFilt; DrawInfo *imagedesc; TexInfo *tlut; MatInfo *lod; u8 pad64[8]; TexInfo **tluttbl; u8 tlut_no; } DrawNode;
extern void __assert(void *, int, void *);
extern void __assert(void *, int, void *);
extern void PSMTXConcat(void *, void *, void *);
extern void PSMTXScale(f32 m[3][4], f32 x, f32 y, f32 z);
extern void HSD_Panic(void *, s32, void *);
typedef struct S8013A1FC {
    char pad0[0x18];
    float rotX, rotY, rotZ;
    char pad24[4];
    float scaleX, scaleY, scaleZ, transX, transY, transZ;
    char pad40[4];
    int wrap_t;
    unsigned char repeat_s, repeat_t;
    char pad4a[0x74 - 0x4a];
    char mtx[0x30];
} S8013A1FC;
extern void OSReport(const char *, ...);
extern void __assert(void *, int, void *);
typedef struct S9E0Src { struct S9E0Src *next; s32 id; s32 aobjdesc; s32 imagetbl; s32 *tluttbl; u8 pad14[2]; u16 n_tluttbl; } S9E0Src;
extern s32 HSD_AObjLoadDesc(s32);
extern void HSD_TlutRemove(u32);
extern s32 HSD_MemAlloc(s32);
typedef struct S9E0 { u8 pad0[0xC]; s32 id; u8 pad10[0x64 - 0x10]; s32 aobj; s32 imagetbl; s32 *tluttbl; u8 tlut_no; } S9E0;
typedef struct N8013A6DC { u8 pad0[8]; struct N8013A6DC *next; s32 id; s32 src; s32 mtxid; u8 pad18[0x4C - 0x18]; u32 flags; u8 pad50[0xA4 - 0x50]; s32 coord; } N8013A6DC;
extern s32 HSD_TlutAlloc(void);
extern s32 HSD_TObjTevAlloc(void);
typedef struct { s32 a; s32 b; } Pair8;
void __assert(void *, int, void *);
extern void *memcpy(void *, const void *, u32);
extern void HSD_Panic(void *, s32, void *);
extern u32 tobjDefaultClass;
extern u32 tobjCurrentList;
void hsdFreeMemPiece(void *, int);
void HSD_Free(void *);
void HSD_AObjRemove(void *);
void TObjUpdateFunc(Obj139AF4 *, int, f32 *);
typedef struct { u8 p0[4]; s32 next, id, src; f32 rotX, rotY, rotZ; s32 scale, f20, scaleZ, translate, f2C, transZ, wrap_s, wrap_t; u8 repeat_s, repeat_t; u8 p3E[2]; s32 flags; f32 blending; s32 magFilt, imagedesc, tlutdesc, lod, tevdesc; } Src80139EC4;
typedef struct { u8 p0[8]; s32 next, id, src, mtxid; f32 rotX, rotY, rotZ; u8 p24[4]; s32 scaleX, scaleY, scaleZ, transX, transY, transZ, wrap_s, wrap_t; u8 repeat_s, repeat_t; u8 p4A[2]; s32 flags; f32 blending; s32 magFilt, imagedesc, tlut, lod, aobj; u8 p68[8]; u8 tlut_no; u8 p71[0x37]; s32 tev; } Dst80139EC4;
s32 TObjLoad(Dst80139EC4 *, Src80139EC4 *);

void **HSD_TObjLoadDesc(void **arg0);
s32 HSD_TlutLoadDesc(void *arg0);
s32 HSD_TObjTevLoadDesc(void *arg0);
void hsdInvalidateCache(s32 arg0);
void MakeTextureMtx(S8013A1FC *p);
void TObjMakeTExp(char *, int, int, int *, int *, int);
void TObjRelease(void *);
void TObjAmnesia(void *);
typedef struct N8013B9C0 {
    char pad0[8];
    struct N8013B9C0 *next;
    s32 id;
    u32 src;
    u32 mtxid;
    char pad18[0x34];
    u32 flags;
    char pad50[0x54];
    s32 coord;
} N8013B9C0;
s32 HSD_TObjAssignResources(N8013B9C0 *);
typedef struct Node8013A978 {
    char pad0[8];
    struct Node8013A978 *next;
    s32 id;
    char pad10[0x3C];
    u32 flags;
    char pad50[0x54];
    s32 coord;
} Node8013A978;
typedef struct Glob8013A978 {
    char pad0[0x16C];
    s32 f16C, f170, f174, f178, f17C;
    char pad180[0x60];
    s32 f1E0, f1E4, f1E8, f1EC, f1F0, f1F4, f1F8;
    char pad1FC[0x18];
    u8 f214;
    char pad215[7];
    s32 f21C;
} Glob8013A978;
typedef struct {
    s32 pad0; u32 flags; s32 stage, coord, map, color, clr_op, clr_a, clr_b, clr_c, clr_d, clr_scale, clr_bias;
    u8 clr_clamp; u8 pad35[3];
    s32 clr_out_reg, alpha_op, alpha_a, alpha_b, alpha_c, alpha_d, alpha_scale, alpha_bias;
    u8 alpha_clamp; u8 pad59[3];
    s32 alpha_out_reg, pad60, ras_swap, tex_swap, kcsel, kasel;
} S_8013D7D8;
typedef struct TObjTev {
    u8 color_op, alpha_op, color_bias, alpha_bias, color_scale, alpha_scale, color_clamp, alpha_clamp;
    u8 color_in[4];
    u8 alpha_in[4];
    u8 konst[4];
    u8 tev0[4];
    u8 tev1[4];
    u32 active;
} TObjTev;
s32 HSD_StateAssignTev(void);
void HSD_SetupTevStage(S_8013D7D8 *);
void hsdInitClassInfo(void *, void *, void *, void *, int, int);
void HSD_AObjRemove(void *);
void TObjInfoInit(void);

typedef struct HSD_TObjInfo {
    void (*info_init)(void);
    void *info[18];
} HSD_TObjInfo;
HSD_TObjInfo hsdTObj = { TObjInfoInit };

typedef struct HSD_TObj {
    HSD_TObjInfo *class_info;
    u8 pad4[0x10];
    u32 mtxid;
    u8 pad18[0x34];
    u32 flags;
    u8 pad50[0x24];
    f32 mtx[3][4];
} HSD_TObj;

typedef struct Vec {
    f32 x, y, z;
} Vec;

typedef struct HSD_CObj {
    u8 pad0[0x54];
    f32 view_mtx[3][4];
} HSD_CObj;

static inline void makeReflectionRow(f32 *dst, f32 *src) {
    dst[0] = 0.5f * src[0];
    dst[1] = -0.5f * src[1];
    dst[2] = 0.0f;
    dst[3] = 0.5f * src[0] + 0.5f * src[1] + src[2] + src[3];
}

extern void GXLoadTexMtxImm(f32 (*)[4], u32, s32);

static inline void *HSD_CObjGetViewingMtxPtrDirect(HSD_CObj *cobj) {
    return cobj->view_mtx;
}

static inline S9E0Src *lookupTextureAnim(s32 id, S9E0Src *texanim) {
    S9E0Src *ta;
    for (ta = texanim; ta != NULL; ta = ta->next) {
        if (ta->id == id) {
            return ta;
        }
    }
    return NULL;
}

void HSD_TObjAddAnim(S9E0 *obj, S9E0Src *list) {
    S9E0Src *src;
    s32 i;

    if (obj != NULL) {
        src = lookupTextureAnim(obj->id, list);
        if (src != NULL) {
            if ((u32)obj->aobj != 0) {
                HSD_AObjRemove((void *)obj->aobj);
            }
            obj->aobj = HSD_AObjLoadDesc(src->aobjdesc);
            obj->imagetbl = src->imagetbl;
            if (obj->tluttbl != NULL) {
                for (i = 0; (u32)obj->tluttbl[i] != 0; i++) {
                    HSD_TlutRemove(obj->tluttbl[i]);
                }
                HSD_Free(obj->tluttbl);
            }
            if (src->n_tluttbl != 0) {
                obj->tluttbl = (s32 *)HSD_MemAlloc((src->n_tluttbl + 1) * 4);
                for (i = 0; i < src->n_tluttbl; i++) {
                    obj->tluttbl[i] = HSD_TlutLoadDesc((void *)src->tluttbl[i]);
                }
                obj->tluttbl[i] = 0;
            } else {
                obj->tluttbl = NULL;
            }
            obj->tlut_no = 0xFF;
        }
    }
}

void HSD_TObjAddAnimAll(s32 arg0, s32 arg1) {
    u32 p;
    if ((u32)arg0 != 0) {
        for (p = arg0; p != 0; p = *(u32 *)(p + 8)) {
            HSD_TObjAddAnim((S9E0 *)p, (S9E0Src *)arg1);
        }
    }
}

void HSD_TObjReqAnimAllByFlags(s32 a, s32 b, f32 farg0) {
    extern void HSD_AObjReqAnim(void *, f32);
    u32 arg0 = a;
    u32 arg1 = b;
    u32 p;
    if (arg0 != 0) {
        for (p = arg0; p != 0; p = M2C_FIELD(p, u32 *, 8)) {
            if (p != 0 && (arg1 & 0x10) != 0) {
                HSD_AObjReqAnim(M2C_FIELD(p, void **, 0x64), farg0);
            }
        }
    }
}

void TObjUpdateFunc(Obj139AF4 *obj, int idx, f32 *val) {
    extern char lbl_801FF048;
    if (obj == 0) return;
    switch (idx) {
    case 1: {
        int n;
        if (obj->imagetbl == 0) __assert(&lbl_801FF048, 0x115, "tobj->imagetbl");
        n = (int)*val;
        if (obj->imagetbl[(int)*val] != 0) {
            obj->imagedesc = (void **)obj->imagetbl[n];
        }
        break;
    }
    case 10:
        if (obj->tluttbl != 0) obj->tlut_no = (s32)*val;
        break;
    case 9:
        obj->blending = *val;
        break;
    case 6: obj->rotX = *val; goto flag;
    case 7: obj->rotY = *val; goto flag;
    case 8: obj->rotZ = *val; goto flag;
    case 2: obj->transX = *val; goto flag;
    case 3: obj->transY = *val; goto flag;
    case 4: obj->scaleX = *val; goto flag;
    case 5:
        obj->scaleY = *val;
    flag:
        obj->flags |= 0x80000000;
        break;
    case 11:
        if (obj->lod != 0) obj->lod[1] = *val;
        break;
#define CB(n, o) case n: if (obj->tev != 0) obj->tev[o] = (s32)(255.0f * *val); break;
    CB(12, 0x10) CB(13, 0x11) CB(14, 0x12) CB(15, 0x13) CB(16, 0x14) CB(17, 0x15)
    CB(18, 0x16) CB(19, 0x17) CB(20, 0x18) CB(21, 0x19) CB(22, 0x1A) CB(23, 0x1B)
    case 24:
        obj->blending = *val;
        break;
    }
}

void HSD_TObjAnimAll(void *arg0) {
    extern void HSD_AObjInterpretAnim(s32, void *, s32);
    void *p;
    if (arg0 != NULL) {
        for (p = arg0; p != NULL; p = M2C_FIELD(p, void **, 8)) {
            if (p != NULL) {
                HSD_AObjInterpretAnim(M2C_FIELD(p, s32 *, 0x64), p, M2C_FIELD(M2C_FIELD(p, void **, 0), s32 *, 0x48));
            }
        }
    }
}

s32 TObjLoad(Dst80139EC4 *arg0, Src80139EC4 *arg1) {
    arg0->next = (s32)HSD_TObjLoadDesc((void **)arg1->next);
    arg0->id = arg1->id;
    arg0->src = arg1->src;
    arg0->mtxid = 0x3C;
    arg0->rotX = arg1->rotX;
    arg0->rotY = arg1->rotY;
    arg0->rotZ = arg1->rotZ;
    *(Pair8 *)&arg0->scaleX = *(Pair8 *)&arg1->scale;
    arg0->scaleZ = arg1->scaleZ;
    *(Pair8 *)&arg0->transX = *(Pair8 *)&arg1->translate;
    arg0->transZ = arg1->transZ;
    arg0->wrap_s = arg1->wrap_s;
    arg0->wrap_t = arg1->wrap_t;
    arg0->repeat_s = arg1->repeat_s;
    arg0->repeat_t = arg1->repeat_t;
    arg0->flags = arg1->flags;
    arg0->blending = arg1->blending;
    arg0->magFilt = arg1->magFilt;
    arg0->imagedesc = arg1->imagedesc;
    arg0->tlut = HSD_TlutLoadDesc((void *)arg1->tlutdesc);
    arg0->lod = arg1->lod;
    arg0->aobj = 0;
    arg0->flags |= 0x80000000;
    arg0->tlut_no = 0xFF;
    arg0->tev = HSD_TObjTevLoadDesc((void *)arg1->tevdesc);
    hsdInvalidateCache(2);
    return 0;
}

void **HSD_TObjLoadDesc(void **arg0) {
    extern u32 hsdSearchClassInfo();
    extern void **hsdNew();
    extern void *HSD_TObjAlloc(void);
    extern void __assert(void *, int, void *);
    extern char lbl_801FF048;
    extern char lbl_801FF050;
    void **var_r31;
    if (arg0 != NULL) {
        if ((*arg0 == NULL) || (hsdSearchClassInfo(*arg0) == 0U)) {
            var_r31 = HSD_TObjAlloc();
        } else {
            var_r31 = hsdNew();
            if (var_r31 == NULL) {
                __assert(&lbl_801FF048, 0x1DE, &lbl_801FF050);
            }
        }
        ((void (*)(void *, void *))((void **)*var_r31)[0x40 / 4])(var_r31, arg0);
        return var_r31;
    }
    return NULL;
}

s32 HSD_TlutLoadDesc(void *arg0) {
    s32 r;
    if (arg0 != 0) {
        r = HSD_TlutAlloc();
        memcpy((void *)r, arg0, 0x10);
        return r;
    }
    return 0;
}

s32 HSD_TObjTevLoadDesc(void *arg0) {
    s32 r;
    if (arg0 != 0) {
        r = HSD_TObjTevAlloc();
        memcpy((void *)r, arg0, 0x20);
        return r;
    }
    return 0;
}

extern char lbl_801A5580[];
u32 *_HSD_TObjGetCurrentByType(u32 *arg0, u32 arg1) {
    u32 *n;
    if (arg0 == NULL) {
        n = (u32 *)tobjCurrentList;
    } else {
        n = (u32 *)arg0[2];
    }
    while (n != NULL) {
        if ((n[0x4C / 4] & 0xF) == arg1) {
            return n;
        }
        n = (u32 *)n[2];
    }
    return NULL;
}

s32 HSD_TexMapID2PTTexMtx(s32 arg0) {
    extern M2C_UNK lbl_801FF048;
    switch (arg0) {
    case 0: return 0x40;
    case 1: return 0x43;
    case 2: return 0x46;
    case 3: return 0x49;
    case 4: return 0x4C;
    case 5: return 0x4F;
    case 6: return 0x52;
    case 7: return 0x55;
    }
    HSD_Panic(&lbl_801FF048, 0x249, "unexpected texmap id.\n");
    return 0;
}

void MakeTextureMtx(S8013A1FC *p) {
    extern char lbl_801A55B8[];
    extern M2C_UNK lbl_801FF048;
    extern float lbl_80201AA4, lbl_80201AA8, lbl_80201AAC;
    extern void PSMTXConcat(void *, void *, void *);
    extern void PSMTXTrans(void *, float, float, float);
    extern void PSMTXScale(void *, float, float, float);
    extern void HSD_MkRotationMtx(void *, float *);
    extern void __assert(void *, int, void *);
    char sp30[0x40];
    float sp20[4];
    float sp14[3];
    float sp8[2];
    float a, b, c, d, e;
    int ok = 0;
    if (p->repeat_s != 0 && p->repeat_t != 0) ok = 1;
    if (ok == 0) __assert(&lbl_801FF048, 0x258, "tobj->repeat_s && tobj->repeat_t");
    if (__fabsf(p->scaleX) < 1e-10f) a = 0.0f; else a = (float)p->repeat_s / p->scaleX;
    if (__fabsf(p->scaleY) < 1e-10f) b = 0.0f; else b = (float)p->repeat_t / p->scaleY;
    c = p->scaleZ;
    sp14[0] = p->rotX;
    sp14[1] = p->rotY;
    sp14[2] = -p->rotZ;
    e = -p->transX;
    if (p->wrap_t == 2) d = 1.0f / ((float)p->repeat_t / p->scaleY); else d = 0.0f;
    PSMTXTrans(p->mtx, e, -(p->transY + d), p->transZ);
    HSD_MkRotationMtx(sp30, sp14);
    PSMTXConcat(sp30, p->mtx, p->mtx);
    PSMTXScale(sp30, a, b, c);
    PSMTXConcat(sp30, p->mtx, p->mtx);
}

void TObjSetupMtx(HSD_TObj *tobj) {
    extern void PSMTXConcat(void *, void *, void *);
    extern void PSMTXMultVecSR(void *, Vec *, Vec *);
    extern void PSVECNormalize(Vec *, Vec *);
    extern void HSD_LObjGetLightVector(void *, Vec *);
    extern void *HSD_LObjGetCurrentByType();
    extern void *HSD_CObjGetInvViewingMtxPtrDirect();
    extern s32 HSD_CObjGetCurrent(void);
    extern void __assert();
    extern char lbl_801FF048, lbl_801FF058;
    f32 *row;
    s32 i;

    if ((tobj->flags & 0xF) == 4) {
        return;
    }
    if (tobj->flags & 0x80000000) {
        ((void (**)(HSD_TObj *))tobj->class_info)[0x3C / 4](tobj);
        tobj->flags &= ~0x80000000;
    }
    switch (tobj->flags & 0xF) {
    case 1: {
        f32 mtx[3][4];
        for (i = 0; i < 3; i++) {
            row = mtx[i];
            row[0] = 0.5f * tobj->mtx[i][0];
            row[1] = -0.5f * tobj->mtx[i][1];
            row[2] = 0.0f;
            row[3] = 0.5f * tobj->mtx[i][0] + 0.5f * tobj->mtx[i][1] + tobj->mtx[i][2] + tobj->mtx[i][3];
        }
        GXLoadTexMtxImm(mtx, tobj->mtxid, 0);
        break;
    }
    case 2: {
        static f32 no_highlight_mtx[3][4] = {
            { 0.0f, 0.0f, 0.0f, 1.0f },
            { 0.0f, 0.0f, 0.0f, 1.0f },
            { 0.0f, 0.0f, 0.0f, 0.0f },
        };
        void *lobj = HSD_LObjGetCurrentByType(1);
        if (lobj != NULL) {
            Vec ldir;
            Vec half;
            f32 mtx[3][4];
            void *vmtx;
            HSD_CObj *cobj = (HSD_CObj *)HSD_CObjGetCurrent();
            if (cobj == NULL) {
                __assert(&lbl_801FF048, 0x2B3, &lbl_801FF058);
            }
            vmtx = HSD_CObjGetViewingMtxPtrDirect(cobj);
            HSD_LObjGetLightVector(lobj, &ldir);
            PSMTXMultVecSR(vmtx, &ldir, &ldir);
            ldir.z += -1.0f;
            PSVECNormalize(&ldir, &half);
            half.x *= -0.5;
            half.y *= -0.5;
            half.z *= -0.5;
            row = tobj->mtx[0];
            mtx[0][0] = row[0] * half.x;
            mtx[0][1] = row[0] * half.y;
            mtx[0][2] = row[0] * half.z;
            mtx[0][3] = 0.5f * row[0] + row[3];
            row = tobj->mtx[1];
            mtx[1][0] = row[0] * half.x;
            mtx[1][1] = row[0] * half.y;
            mtx[1][2] = row[0] * half.z;
            mtx[1][3] = 0.5f * row[0] + row[3];
            mtx[2][0] = mtx[2][1] = mtx[2][2] = 0.0f;
            mtx[2][3] = 1.0f;
            GXLoadTexMtxImm(mtx, tobj->mtxid, 0);
        } else {
            GXLoadTexMtxImm(no_highlight_mtx, tobj->mtxid, 0);
        }
        break;
    }
    case 3: {
        f32 mtx[3][4];
        PSMTXConcat(tobj->mtx, HSD_CObjGetInvViewingMtxPtrDirect(HSD_CObjGetCurrent()), mtx);
        GXLoadTexMtxImm(mtx, tobj->mtxid, 0);
        break;
    }
    default:
        if (tobj->flags & 0x01000000) {
            GXLoadTexMtxImm(tobj->mtx, tobj->mtxid, 1);
        } else {
            GXLoadTexMtxImm(tobj->mtx, tobj->mtxid, 0);
        }
        break;
    }
}

extern void GXSetTexCoordGen2(s32, s32, s32, s32, s32, s32);
static inline void GXSetTexCoordGen(s32 dst, s32 func, s32 src, s32 mtx) {
    GXSetTexCoordGen2(dst, func, src, mtx, 0, 0x7D);
}
static inline void setupTextureCoordGen(N8013A6DC *tobj) {
    switch (tobj->flags & 0xF) {
    case 3:
        GXSetTexCoordGen2(tobj->coord, 0, 0, 0, 0, tobj->mtxid);
        break;
    case 1:
    case 2:
        GXSetTexCoordGen2(tobj->coord, 0, 1, 0x1E, 1, tobj->mtxid);
        break;
    default:
        if (tobj->flags & 0x01000000) {
            GXSetTexCoordGen(tobj->coord, 1, tobj->src, tobj->mtxid);
        } else {
            GXSetTexCoordGen2(tobj->coord, 1, tobj->src, 0x3C, 0, tobj->mtxid);
        }
        break;
    }
}
static inline void setupBumpCoordGen(N8013A6DC *tobj) {
    extern s32 HSD_TexCoordID2TexGenSrc(u32);
    extern s32 HSD_LObjGetLightMaskDiffuse(void);
    static s32 bump_func[8] = { 2, 3, 4, 5, 6, 7, 8, 9 };
    u32 lightmask = HSD_LObjGetLightMaskDiffuse();
    int i;

    for (i = 0; i < 8; i++) {
        if (lightmask & (1 << i)) {
            break;
        }
    }
    if (i >= 8) {
        i = 0;
    }
    GXSetTexCoordGen(tobj->coord + 1, bump_func[i], HSD_TexCoordID2TexGenSrc(tobj->coord), 0x3C);
}
void HSD_TObjSetupTextureCoordGen(N8013A6DC *tobj) {
    for (; tobj != NULL; tobj = tobj->next) {
        if (tobj->id == 0xFF) {
            continue;
        }
        if (tobj->flags & 0x01000000) {
            setupTextureCoordGen(tobj);
            setupBumpCoordGen(tobj);
        } else if ((tobj->flags & 0xF) == 4) {
            GXSetTexCoordGen(tobj->coord, 0xA, tobj->src, 0x3C);
        } else {
            setupTextureCoordGen(tobj);
        }
    }
}

static inline void setup_toon_tev(Node8013A978 *tobj) {
    static S_8013D7D8 tevdesc = {
        0, 1, -1, 0xFF, 0xFF, 0xFF, 0, 15, 0, 8, 15, 0, 0,
        1, { 0 },
        0, 0, 7, 7, 7, 0, 0, 0,
        1,
    };

    for (; tobj != NULL && (tobj->flags & 0xF) == 3; tobj = tobj->next) {
        tevdesc.stage = HSD_StateAssignTev();
        tevdesc.coord = tobj->coord;
        tevdesc.map = tobj->id;
        HSD_SetupTevStage(&tevdesc);
    }
}

void HSD_TObjSetupVolatileTev(Node8013A978 *node) {
    static S_8013D7D8 bump_tevdesc = {
        0, 1, -1, 0xFF, 0xFF, 4, 1, 15, 8, 10, 0, 0, 0,
        1, { 0 },
        0, 1, 7, 7, 7, 0, 0, 0,
        1,
    };

    for (; node != NULL; node = node->next) {
        if (node->id == 0xFF) {
            continue;
        }
        if (node->flags & 0x01000000) {
            bump_tevdesc.stage = HSD_StateAssignTev();
            bump_tevdesc.coord = node->coord;
            bump_tevdesc.map = node->id;
            bump_tevdesc.clr_op = 0;
            bump_tevdesc.alpha_op = 0;
            bump_tevdesc.clr_clamp = 0;
            HSD_SetupTevStage(&bump_tevdesc);
            bump_tevdesc.stage = HSD_StateAssignTev();
            bump_tevdesc.coord = node->coord + 1;
            bump_tevdesc.clr_op = 1;
            bump_tevdesc.alpha_op = 1;
            bump_tevdesc.clr_clamp = 1;
            HSD_SetupTevStage(&bump_tevdesc);
        }
        if (node->flags & 0x100) {
            setup_toon_tev(node);
            break;
        }
    }
}

void MakeColorGenTExp(int a1, char *obj, int *out1, int *out2, int a5, int flag) {
    extern int HSD_TExpTev(int);
    extern void HSD_TExpOrder(int, void *, int);
    extern int HSD_TExpCnst(void *, int, int, int);
    extern void HSD_TExpColorOp(int, int, int, int, int);
    extern void HSD_TExpAlphaOp(int, int, int, int, int);
    extern void HSD_TExpColorIn(int, int, int, int, int, int, int, int, int);
    extern void HSD_TExpAlphaIn(int, int, int, int, int, int, int, int, int);
    extern void __assert(void *, int, void *);
    extern char lbl_801FF048, lbl_801FF060;
    TObjTev *tev = *(TObjTev **)(obj + 0xA8);
    int has80 = 0, has81 = 0, has82 = 0, has83 = 0, has84 = 0, has85 = 0, has86 = 0, has87 = 0, has88 = 0;
    int i, h, h2;
    int v80, v81, v82, v83, v84, v85, v86, v87, v88;
    u8 *in;

    in = tev->color_in;
    for (i = 0; i < 4; i++) {
        switch (in[i]) {
        case 0x80: has80 = 1; break;
        case 0x81: has81 = 1; break;
        case 0x82: has82 = 1; break;
        case 0x83: has83 = 1; break;
        case 0x84: has84 = 1; break;
        case 0x85: has85 = 1; break;
        case 0x86: has86 = 1; break;
        case 0x87: has87 = 1; break;
        case 0x88: has88 = 1; break;
        }
    }
    in = tev->alpha_in;
    for (i = 0; i < 4; i++) {
        switch (in[i]) {
        case 0x40: has81 = 1; break;
        case 0x41: has82 = 1; break;
        case 0x42: has83 = 1; break;
        case 0x43: has84 = 1; break;
        case 0x44: has86 = 1; break;
        case 0x45: has88 = 1; break;
        }
    }
    if (has80) v80 = HSD_TExpCnst(&(*(TObjTev **)(obj + 0xA8))->konst[0], 1, 0, a5);
    if (has81) v81 = HSD_TExpCnst(&(*(TObjTev **)(obj + 0xA8))->konst[0], 6, 0, a5);
    if (has82) v82 = HSD_TExpCnst(&(*(TObjTev **)(obj + 0xA8))->konst[1], 6, 0, a5);
    if (has83) v83 = HSD_TExpCnst(&(*(TObjTev **)(obj + 0xA8))->konst[2], 6, 0, a5);
    if (has84) v84 = HSD_TExpCnst(&(*(TObjTev **)(obj + 0xA8))->konst[3], 6, 0, a5);
    if (has85) v85 = HSD_TExpCnst(&(*(TObjTev **)(obj + 0xA8))->tev0[0], 1, 0, a5);
    if (has86) v86 = HSD_TExpCnst(&(*(TObjTev **)(obj + 0xA8))->tev0[3], 6, 0, a5);
    if (has87) v87 = HSD_TExpCnst(&(*(TObjTev **)(obj + 0xA8))->tev1[0], 1, 0, a5);
    if (has88) v88 = HSD_TExpCnst(&(*(TObjTev **)(obj + 0xA8))->tev1[3], 6, 0, a5);
    h = HSD_TExpTev(a5);
    HSD_TExpOrder(h, obj, 0xFF);
    if (tev->active & 0x40000000) {
        int types[4];
        int vals[4];
        in = tev->color_in;
        for (i = 0; i < 4; i++) {
            switch (in[i]) {
            case 0xF: types[i] = 7; vals[i] = 0; break;
            case 0xC: types[i] = 8; vals[i] = 0; break;
            case 0xD: types[i] = 0xC; vals[i] = 0; break;
            case 8: types[i] = 1; vals[i] = -1; break;
            case 9: types[i] = 5; vals[i] = -1; break;
            case 0x80: types[i] = 1; vals[i] = v80; break;
            case 0x81: types[i] = 6; vals[i] = v81; break;
            case 0x82: types[i] = 6; vals[i] = v82; break;
            case 0x83: types[i] = 6; vals[i] = v83; break;
            case 0x84: types[i] = 6; vals[i] = v84; break;
            case 0x85:
                h2 = HSD_TExpTev(a5);
                HSD_TExpOrder(h2, 0, 0xFF);
                HSD_TExpColorOp(h2, 0, 0, 0, 1);
                HSD_TExpColorIn(h2, 7, 0, 7, 0, 7, 0, 1, v85);
                types[i] = 1; vals[i] = h2;
                break;
            case 0x86:
                h2 = HSD_TExpTev(a5);
                HSD_TExpOrder(h2, 0, 0xFF);
                HSD_TExpColorOp(h2, 0, 0, 0, 1);
                HSD_TExpColorIn(h2, 7, 0, 7, 0, 7, 0, 6, v86);
                types[i] = 1; vals[i] = h2;
                break;
            case 0x87:
                h2 = HSD_TExpTev(a5);
                HSD_TExpOrder(h2, 0, 0xFF);
                HSD_TExpColorOp(h2, 0, 0, 0, 1);
                HSD_TExpColorIn(h2, 7, 0, 7, 0, 7, 0, 1, v87);
                types[i] = 1; vals[i] = h2;
                break;
            case 0x88:
                h2 = HSD_TExpTev(a5);
                HSD_TExpOrder(h2, 0, 0xFF);
                HSD_TExpColorOp(h2, 0, 0, 0, 1);
                HSD_TExpColorIn(h2, 7, 0, 7, 0, 7, 0, 6, v88);
                types[i] = 1; vals[i] = h2;
                break;
            default:
                __assert(&lbl_801FF048, 0x4B2, &lbl_801FF060);
                break;
            }
        }
        HSD_TExpColorOp(h, tev->color_op, tev->color_bias, tev->color_scale, tev->color_clamp);
        HSD_TExpColorIn(h, types[0], vals[0], types[1], vals[1], types[2], vals[2], types[3], vals[3]);
        *out1 = h;
    }
    if (tev->active & 0x80000000) {
        int types[4];
        int vals[4];
        in = tev->alpha_in;
        for (i = 0; i < 4; i++) {
            switch (in[i]) {
            case 7: types[i] = 7; vals[i] = 0; break;
            case 4: types[i] = 5; vals[i] = -1; break;
            case 0x40: types[i] = 6; vals[i] = v81; break;
            case 0x41: types[i] = 6; vals[i] = v82; break;
            case 0x42: types[i] = 6; vals[i] = v83; break;
            case 0x43: types[i] = 6; vals[i] = v84; break;
            case 0x44:
                h2 = HSD_TExpTev(a5);
                HSD_TExpOrder(h2, 0, 0xFF);
                HSD_TExpAlphaOp(h2, 0, 0, 0, 1);
                HSD_TExpAlphaIn(h2, 7, 0, 7, 0, 7, 0, 6, v86);
                types[i] = 5; vals[i] = h2;
                break;
            case 0x45:
                h2 = HSD_TExpTev(a5);
                HSD_TExpOrder(h2, 0, 0xFF);
                HSD_TExpAlphaOp(h2, 0, 0, 0, 1);
                HSD_TExpAlphaIn(h2, 7, 0, 7, 0, 7, 0, 6, v88);
                types[i] = 5; vals[i] = h2;
                break;
            default:
                __assert(&lbl_801FF048, 0x4FB, &lbl_801FF060);
                break;
            }
        }
        HSD_TExpAlphaOp(h, tev->alpha_op, tev->alpha_bias, tev->alpha_scale, tev->alpha_clamp);
        HSD_TExpAlphaIn(h, types[0], vals[0], types[1], vals[1], types[2], vals[2], types[3], vals[3]);
        *out2 = h;
    }
}

void TObjMakeTExp(char *obj, int a1, int mask, int *out1, int *out2, int a5) {
    extern int HSD_TExpTev(int);
    extern void MakeColorGenTExp(int, void *, int *, int *, int, int);
    extern void HSD_TExpOrder(int, void *, int);
    extern int HSD_TExpCnst(void *, int, int, int);
    extern void HSD_TExpColorOp(int, int, int, int, int);
    extern void HSD_TExpAlphaOp(int, int, int, int, int);
    extern void HSD_TExpColorIn(int, int, int, int, int, int, int, int, int);
    extern void HSD_TExpAlphaIn(int, int, int, int, int, int, int, int, int);
    extern void __assert(void *, int, void *);
    extern char lbl_801FF048, lbl_801FF060;
    int h;
    int flag;
    int sp2C;
    int sp28;
    int m;
    int t;
    m = mask & (*(u32 *)(obj + 0x4C) & 0x1F0);
    sp2C = -1;
    sp28 = -1;
    flag = m != 0;
    h = HSD_TExpTev(a5);
    if (*(char **)(obj + 0xA8) != 0 && (*(u32 *)(*(char **)(obj + 0xA8) + 0x1C) & 0xC0000000)) {
        MakeColorGenTExp(a1, obj, &sp2C, &sp28, a5, flag);
    }
    HSD_TExpOrder(h, obj, 0xFF);
    switch (*(u32 *)(obj + 0x4C) & 0xF0000) {
    case 0x10000:
        HSD_TExpColorOp(h, 0, 0, 0, 1);
        HSD_TExpColorIn(h, 1, *out1, 1, sp2C, 5, sp28, 7, 0);
        break;
    case 0x20000:
        HSD_TExpColorOp(h, 0, 0, 0, 1);
        HSD_TExpColorIn(h, 1, *out1, 1, sp2C, 1, sp2C, 7, 0);
        break;
    case 0x30000:
        t = HSD_TExpCnst(obj + 0x50, 6, 3, a5);
        HSD_TExpColorOp(h, 0, 0, 0, 1);
        HSD_TExpColorIn(h, 1, *out1, 1, sp2C, 6, t, 7, 0);
        break;
    case 0x40000:
        HSD_TExpColorOp(h, 0, 0, 0, 1);
        HSD_TExpColorIn(h, 7, 0, 1, *out1, 1, sp2C, 7, 0);
        break;
    case 0x50000:
        HSD_TExpColorOp(h, 0, 0, 0, 1);
        HSD_TExpColorIn(h, 7, 0, 7, 0, 7, 0, 1, sp2C);
        break;
    case 0x60000:
    case 0:
        HSD_TExpColorOp(h, 0, 0, 0, 1);
        HSD_TExpColorIn(h, 7, 0, 7, 0, 7, 0, 1, *out1);
        break;
    case 0x70000:
        HSD_TExpColorOp(h, 0, 0, 0, 1);
        HSD_TExpColorIn(h, 1, sp2C, 7, 0, 7, 0, 1, *out1);
        break;
    case 0x80000:
        HSD_TExpColorOp(h, 1, 0, 0, 1);
        HSD_TExpColorIn(h, 1, sp2C, 7, 0, 7, 0, 1, *out1);
        break;
    default:
        __assert(&lbl_801FF048, 0x567, &lbl_801FF060);
        break;
    }
    *out1 = h;
    if (flag == 0) {
        switch (*(u32 *)(obj + 0x4C) & 0xF00000) {
        case 0x100000:
            HSD_TExpAlphaOp(h, 0, 0, 0, 1);
            HSD_TExpAlphaIn(h, 5, *out2, 5, sp28, 5, sp28, 7, 0);
            break;
        case 0x200000:
            t = HSD_TExpCnst(obj + 0x50, 6, 3, a5);
            HSD_TExpAlphaOp(h, 0, 0, 0, 1);
            HSD_TExpAlphaIn(h, 5, *out2, 5, sp28, 6, t, 7, 0);
            break;
        case 0x300000:
            HSD_TExpAlphaOp(h, 0, 0, 0, 1);
            HSD_TExpAlphaIn(h, 7, 0, 5, *out2, 5, sp28, 7, 0);
            break;
        case 0x400000:
            HSD_TExpAlphaOp(h, 0, 0, 0, 1);
            HSD_TExpAlphaIn(h, 7, 0, 7, 0, 7, 0, 5, sp28);
            break;
        case 0x500000:
        case 0:
            HSD_TExpAlphaOp(h, 0, 0, 0, 1);
            HSD_TExpAlphaIn(h, 7, 0, 7, 0, 7, 0, 5, *out2);
            break;
        case 0x600000:
            HSD_TExpAlphaOp(h, 0, 0, 0, 1);
            HSD_TExpAlphaIn(h, 5, sp28, 7, 0, 7, 0, 5, *out2);
            break;
        case 0x700000:
            HSD_TExpAlphaOp(h, 1, 0, 0, 1);
            HSD_TExpAlphaIn(h, 5, sp28, 7, 0, 7, 0, 5, *out2);
            break;
        default:
            __assert(&lbl_801FF048, 0x5A1, &lbl_801FF060);
            break;
        }
        *out2 = h;
    }
}

s32 HSD_TObjAssignResources(N8013B9C0 *head) {
    extern s32 HSD_Index2TexMap(u32);
    extern s32 HSD_Index2TexCoord(u32);
    N8013B9C0 *p;
    u32 texmap = 0;
    u32 texcoord = 0;
    u32 limit = 8;
    N8013B9C0 *bump = NULL;
    N8013B9C0 *toon = NULL;

    if (head == NULL) {
        return 0;
    }
    for (p = head; p != NULL; p = p->next) {
        if ((p->flags & 0xF) == 4) {
            toon = p;
        } else if (p->flags & 0x1000000) {
            bump = p;
        }
    }
    if (toon != NULL) {
        limit = 7;
    }
    if (bump != NULL) {
        limit -= 2;
    }
    for (p = head; p != NULL; p = p->next) {
        if ((p->flags & 0xF) == 4) {
            if (p != toon) {
                p->id = 0xFF;
            }
        } else if (p->flags & 0x1000000) {
            if (p != bump) {
                p->id = 0xFF;
            }
        } else if (texmap < limit) {
            p->id = HSD_Index2TexMap(texmap++);
            p->mtxid = HSD_TexMapID2PTTexMtx(p->id);
            switch (p->flags & 0xF) {
            case 1:
            case 2:
            case 3:
                p->coord = HSD_Index2TexCoord(texcoord++);
                break;
            }
        } else {
            p->id = 0xFF;
        }
    }
    for (p = head; p != NULL; p = p->next) {
        if (p->id != 0xFF && !(p->flags & 0x1000000)) {
            switch (p->flags & 0xF) {
            case 0:
                p->coord = HSD_Index2TexCoord(texcoord++);
                break;
            }
        }
    }
    if (bump != NULL) {
        bump->id = HSD_Index2TexMap(texmap++);
        bump->mtxid = 0x39;
        bump->coord = HSD_Index2TexCoord(texcoord);
        texcoord += 2;
    }
    if (toon != NULL) {
        toon->id = HSD_Index2TexMap(texmap++);
        toon->coord = HSD_Index2TexCoord(texcoord++);
    }
    return texcoord;
}

static inline s32 tlutcmp(TexInfo *a, TexInfo *b) {
    s32 result = 1;
    if (a->n_entries == b->n_entries) {
        result = 0;
    }
    return result;
}

void HSD_TObjSetup(DrawNode *node) {
    extern char lbl_801FF048;
    extern char lbl_801FF060;
    extern char lbl_801FF064;
    extern u32 tobjCurrentList;
    extern s32 HSD_Index2TexCoord(u32);
    extern void HSD_StateRegisterTexGen(s32);
    extern void TObjSetupMtx(void *);
    extern void __assert(void *, int, void *);
    extern void GXInitTlutObj(void *, u32, u32, u16);
    extern void GXLoadTlut(void *, s32);
    extern void GXInitTexObjCI(void *, u32, u16, u16, GXTexFmt, s32, s32, s32, u32);
    extern void GXInitTexObj(void *, u32, u16, u16, GXTexFmt, s32, s32, s32);
    extern void GXInitTexObjLOD(void *, s32, s32, f32, f32, f32, u8, u8, s32);
    extern void GXLoadTexObj(void *, s32);
    u32 tlutobj[3];
    u32 texobj[8];
    TexInfo *list[8];
    s32 count = 0;
    s32 idxA = 0;
    s32 idxB = 0x10;
    char *base = ((char *)&hsdTObj);
    s32 n;

    tobjCurrentList = (u32)node;
    if (node == 0) return;
    n = HSD_TObjAssignResources((N8013B9C0 *)node);
    if (n > 0) {
        HSD_StateRegisterTexGen(HSD_Index2TexCoord(n - 1));
    }
    for (; node != 0; node = node->next) {
        DrawInfo *info = node->imagedesc;
        MatInfo *mat;
        s32 flags;

        if (node->id == 0xFF) continue;
        TObjSetupMtx(node);
        if (info == 0) __assert(&lbl_801FF048, 0x635, base + 0x2A8);
        if (info->img_ptr == 0) __assert(&lbl_801FF048, 0x636, base + 0x2B4);
        mat = node->lod ? node->lod : (MatInfo *)(base + 0x298);
        flags = mat->minFilt;
        switch (info->format) {
        case 8: case 9: case 10: {
            TexInfo *tex;
            s32 i;

            if (node->tlut_no != 0xFF) tex = node->tluttbl[node->tlut_no];
            else tex = node->tlut;
            if (tex == 0) __assert(&lbl_801FF048, 0x646, &lbl_801FF064);
            for (i = 0; i < count; i++) {
                if (!tlutcmp(list[i], tex)) break;
            }
            if (i < count) {
                tex->tlut_name = list[i]->tlut_name;
            } else if (count < 8) {
                if (tex->n_entries >= 0x100) tex->tlut_name = idxB++;
                else tex->tlut_name = idxA++;
                GXInitTlutObj(tlutobj, tex->lut, tex->fmt, tex->n_entries);
                GXLoadTlut(tlutobj, tex->tlut_name);
                list[count++] = tex;
            } else {
                tex->tlut_name = 0;
            }
            GXInitTexObjCI(texobj, info->img_ptr, info->width, info->height, info->format, node->wrap_s, node->wrap_t, info->mipmap ? 1 : 0, tex->tlut_name);
            if (flags == 5) flags = 3;
            break;
        }
        case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 0xE:
            GXInitTexObj(texobj, info->img_ptr, info->width, info->height, info->format, node->wrap_s, node->wrap_t, info->mipmap ? 1 : 0);
            break;
        default:
            __assert(&lbl_801FF048, 0x682, &lbl_801FF060);
            break;
        }
        if (info->mipmap == 0) flags &= 1;
        GXInitTexObjLOD(texobj, flags, node->magFilt, info->minLOD, info->maxLOD, mat->LODBias, mat->bias_clamp, mat->edgeLODEnable, mat->max_anisotropy);
        GXLoadTexObj(texobj, node->id);
    }
}

s32 HSD_TGTex2Index(u32 arg0) {
    extern M2C_UNK lbl_801FF048;
    extern M2C_UNK lbl_801FF060;
    extern void __assert(M2C_UNK *, M2C_UNK, M2C_UNK *);
    switch (arg0) {
    case 4: return 0;
    case 5: return 1;
    case 6: return 2;
    case 7: return 3;
    case 8: return 4;
    case 9: return 5;
    case 10: return 6;
    case 11: return 7;
    }
    __assert(&lbl_801FF048, 0x6b0, &lbl_801FF060);
    return 4;
}

s32 HSD_TexCoordID2TexGenSrc(u32 arg0) {
    extern M2C_UNK lbl_801FF048;
    extern M2C_UNK lbl_801FF060;
    extern void __assert(M2C_UNK *, M2C_UNK, M2C_UNK *);
    switch (arg0) {
    case 0: return 12;
    case 1: return 13;
    case 2: return 14;
    case 3: return 15;
    case 4: return 16;
    case 5: return 17;
    case 6: return 18;
    case 7: break;
    }
    __assert(&lbl_801FF048, 0x6d5, &lbl_801FF060);
    return 12;
}

s32 HSD_TexCoord2Index(u32 arg0) {
    extern M2C_UNK lbl_801FF048;
    extern M2C_UNK lbl_801FF060;
    extern void __assert(M2C_UNK *, M2C_UNK, M2C_UNK *);
    switch (arg0) {
    case 0: return 0;
    case 1: return 1;
    case 2: return 2;
    case 3: return 3;
    case 4: return 4;
    case 5: return 5;
    case 6: return 6;
    case 7: return 7;
    }
    __assert(&lbl_801FF048, 0x6fb, &lbl_801FF060);
    return 0;
}

s32 HSD_Index2TexCoord(u32 arg0) {
    extern M2C_UNK lbl_801FF048;
    extern M2C_UNK lbl_801FF060;
    extern void __assert(M2C_UNK *, M2C_UNK, M2C_UNK *);
    switch (arg0) {
    case 0: return 0;
    case 1: return 1;
    case 2: return 2;
    case 3: return 3;
    case 4: return 4;
    case 5: return 5;
    case 6: return 6;
    case 7: return 7;
    }
    __assert(&lbl_801FF048, 0x713, &lbl_801FF060);
    return 0;
}

s32 HSD_TexMtx2Index(s32 arg0) {
    extern M2C_UNK lbl_801FF048;
    extern char lbl_801A580C[];
    extern void HSD_Panic(M2C_UNK *, M2C_UNK, char *);
    switch (arg0) {
    case 30: return 0;
    case 33: return 1;
    case 36: return 2;
    case 39: return 3;
    case 42: return 4;
    case 45: return 5;
    case 48: return 6;
    case 51: return 7;
    case 54: return 8;
    case 57: return 9;
    case 60: return 10;
    case 31: break;
    }
    HSD_Panic(&lbl_801FF048, 0x740, lbl_801A580C);
    return -1;
}

s32 HSD_Index2TexMtx(u32 arg0) {
    extern M2C_UNK lbl_801FF048;
    extern M2C_UNK lbl_801FF06C;
    extern char lbl_801A58AC[];
    extern void OSReport(char *, ...);
    extern void HSD_Panic(M2C_UNK *, M2C_UNK, M2C_UNK *);
    switch (arg0) {
    case 0: return 30;
    case 1: return 33;
    case 2: return 36;
    case 3: return 39;
    case 4: return 42;
    case 5: return 45;
    case 6: return 48;
    case 7: return 51;
    case 8: return 54;
    case 9: return 57;
    case 10: return 60;
    }
    OSReport(lbl_801A58AC, arg0);
    HSD_Panic(&lbl_801FF048, 0x760, &lbl_801FF06C);
    return 60;
}

s32 HSD_Index2TexMap(u32 arg0) {
    extern M2C_UNK lbl_801FF048;
    extern M2C_UNK lbl_801FF060;
    extern void __assert(M2C_UNK *, M2C_UNK, M2C_UNK *);
    switch (arg0) {
    case 0: return 0;
    case 1: return 1;
    case 2: return 2;
    case 3: return 3;
    case 4: return 4;
    case 5: return 5;
    case 6: return 6;
    case 7: return 7;
    }
    __assert(&lbl_801FF048, 0x786, &lbl_801FF060);
    return 0;
}

s32 HSD_TexMap2Index(u32 arg0) {
    extern M2C_UNK lbl_801FF048;
    extern M2C_UNK lbl_801FF060;
    extern void __assert(M2C_UNK *, M2C_UNK, M2C_UNK *);
    switch (arg0) {
    case 0: return 0;
    case 1: return 1;
    case 2: return 2;
    case 3: return 3;
    case 4: return 4;
    case 5: return 5;
    case 6: return 6;
    case 7: return 7;
    }
    __assert(&lbl_801FF048, 0x79e, &lbl_801FF060);
    return 0;
}

void HSD_TObjRemoveAll(void *arg0) {
    void *next;
    while (arg0 != NULL) {
        next = ((void **)arg0)[2];
        if (arg0 != NULL) {
            ((void (*)(void *))((void **)((void **)arg0)[0])[0x30 / 4])(arg0);
            ((void (*)(void *))((void **)((void **)arg0)[0])[0x34 / 4])(arg0);
        }
        arg0 = next;
    }
}

void *HSD_TObjAlloc(void) {
    extern void *hsdNew();
    extern void __assert(void *, int, void *);
    extern u32 tobjDefaultClass;
    extern char lbl_801FF048;
    extern char lbl_801FF070;
    void *var_r31 = hsdNew(tobjDefaultClass ? (char *)tobjDefaultClass : ((char *)&hsdTObj));
    if (var_r31 == NULL) {
        __assert(&lbl_801FF048, 0x803, &lbl_801FF070);
    }
    return var_r31;
}

void HSD_TObjFree(void **arg0) {
    void *temp_r4;

    if (arg0 != NULL) {
        temp_r4 = *arg0;
        (*(void (**)(void *))((char *)temp_r4 + 0x34))(arg0);
    }
}

s32 HSD_TlutAlloc(void) {
    s32 hsdAllocMemPiece(M2C_UNK);
    M2C_UNK memset(s32, M2C_UNK, M2C_UNK);
    extern M2C_UNK lbl_801FF048;
    extern M2C_UNK lbl_801FF064;
    s32 temp_r3;

    temp_r3 = hsdAllocMemPiece(0x10);
    if (temp_r3 == 0) {
        __assert(&lbl_801FF048, 0x820, &lbl_801FF064);
    }
    memset(temp_r3, 0, 0x10);
    return temp_r3;
}

void HSD_TlutRemove(u32 arg0) {
    M2C_UNK hsdFreeMemPiece(M2C_UNK, M2C_UNK);
    if (arg0 != 0U) {
        hsdFreeMemPiece(arg0, 0x10);
    }
}

s32 HSD_TObjTevAlloc(void) {
    s32 hsdAllocMemPiece(M2C_UNK);
    M2C_UNK memset(s32, M2C_UNK, M2C_UNK);
    extern M2C_UNK lbl_801FF048;
    extern M2C_UNK lbl_801FF074;
    s32 temp_r3;

    temp_r3 = hsdAllocMemPiece(0x20);
    if (temp_r3 == 0) {
        __assert(&lbl_801FF048, 0x84B, &lbl_801FF074);
    }
    memset(temp_r3, 0, 0x20);
    return temp_r3;
}

s32 HSD_ImageDescAlloc(void) {
    s32 hsdAllocMemPiece(M2C_UNK);
    M2C_UNK memset(s32, M2C_UNK, M2C_UNK);
    extern M2C_UNK lbl_801FF048;
    extern M2C_UNK lbl_801FF078;
    s32 temp_r3;

    temp_r3 = hsdAllocMemPiece(0x18);
    if (temp_r3 == 0) {
        __assert(&lbl_801FF048, 0x876, &lbl_801FF078);
    }
    memset(temp_r3, 0, 0x18);
    return temp_r3;
}

void HSD_ImageDescFree(void *a) {
    hsdFreeMemPiece(a, 0x18);
}

void TObjRelease(void *self) {
    char *p = self;
    int i;
    void *v;
    HSD_AObjRemove(*(void **)(p + 0x64));
    if (*(void **)(p + 0x5C) != 0) {
        hsdFreeMemPiece(*(void **)(p + 0x5C), 0x10);
    }
    if (*(void **)(p + 0xA8) != 0) {
        hsdFreeMemPiece(*(void **)(p + 0xA8), 0x20);
    }
    if (*(u32 *)(p + 0x6C) != 0) {
        for (i = 0; (v = *(void **)(*(char **)(p + 0x6C) + i)) != 0; i += 4) {
            if (v != 0) {
                hsdFreeMemPiece(v, 0x10);
            }
        }
        HSD_Free(*(void **)(p + 0x6C));
    }
    (*(void (**)(void *))(*(char **)(((char *)&hsdTObj) + 0x14) + 0x30))(self);
}

extern u32 tobjDefaultClass;
extern u32 tobjCurrentList;
void TObjAmnesia(void *self) {
    if ((u32)self == tobjDefaultClass) {
        tobjDefaultClass = 0;
    }
    if ((u32)self == (u32)((char *)&hsdTObj)) {
        tobjCurrentList = 0;
    }
    (*(void (**)(void *))(*(char **)(((char *)&hsdTObj) + 0x14) + 0x38))(self);
}

void TObjInfoInit(void) {
    extern char hsdObj[];
    void hsdInitClassInfo(void *, void *, void *, void *, int, int);
    hsdInitClassInfo(((char *)&hsdTObj), hsdObj, ((char *)&hsdTObj) + 0x4A8, ((char *)&hsdTObj) + 0x4C0, 0x4C, 0xAC);
    *(void **)(((char *)&hsdTObj) + 0x30) = TObjRelease;
    *(void **)(((char *)&hsdTObj) + 0x38) = TObjAmnesia;
    *(void **)(((char *)&hsdTObj) + 0x40) = TObjLoad;
    *(void **)(((char *)&hsdTObj) + 0x44) = TObjMakeTExp;
    *(void **)(((char *)&hsdTObj) + 0x3C) = MakeTextureMtx;
    *(void **)(((char *)&hsdTObj) + 0x48) = TObjUpdateFunc;
}
