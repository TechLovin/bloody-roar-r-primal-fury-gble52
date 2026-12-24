/* 0x801398E0-0x8013C7DC. File name from an assert. */
#include "common.h"

extern void HSD_AObjInterpretAnim();
extern s32 *tbl;
typedef struct Obj139AF4 {
    u8 pad0[0x18]; f32 f18; f32 f1C; f32 f20; f32 f24; f32 f28; f32 f2C; u8 pad30[4]; f32 f34; f32 f38;
    u8 pad3C[0x10]; u32 flags4C; f32 f50; u8 pad54[4]; void **f58; u8 pad5C[4]; f32 *f60; u8 pad64[4];
    void **f68; u8 *f6C; u8 f70; u8 pad71[0x37]; u8 *fA8;
} Obj139AF4;
extern f32 lbl_80201AA0;
extern char lbl_801A550C[];
void hsdFreeMemPiece(void *, int);
typedef struct TexInfo { u32 unk0; u32 unk4; s32 unk8; u16 unkC; } TexInfo;
typedef struct DrawInfo { u32 unk0; u16 unk4; u16 unk6; s32 unk8; u32 unkC; f32 unk10; f32 unk14; } DrawInfo;
typedef struct MatInfo { s32 unk0; f32 unk4; u8 unk8; u8 unk9; s32 unkC; } MatInfo;
typedef struct DrawNode { u8 pad0[8]; struct DrawNode *next; s32 unkC; u8 pad10[0x30]; s32 unk40; s32 unk44; u8 pad48[0xC]; s32 unk54; DrawInfo *unk58; TexInfo *unk5C; MatInfo *unk60; u8 pad64[8]; TexInfo **unk6C; u8 unk70; } DrawNode;
extern void __assert(void *, int, void *);
extern void __assert(void *, int, void *);
extern void PSMTXConcat(void *, void *, void *);
extern void PSMTXScale(f32 m[3][4], f32 x, f32 y, f32 z);
extern void HSD_Panic(void *, s32, void *);
typedef struct S8013A1FC {
    char pad0[0x18];
    float f18, f1c, f20;
    char pad24[4];
    float f28, f2c, f30, f34, f38, f3c;
    char pad40[4];
    int i44;
    unsigned char b48, b49;
    char pad4a[0x74 - 0x4a];
    char m74[0x30];
} S8013A1FC;
extern void OSReport(const char *, ...);
extern void __assert(void *, int, void *);
typedef struct S9E0Src { struct S9E0Src *next; s32 f4; s32 f8; s32 fC; s32 *f10; u8 pad14[2]; u16 f16; } S9E0Src;
extern s32 HSD_AObjLoadDesc(s32);
extern void HSD_TlutRemove(u32);
extern s32 HSD_MemAlloc(s32);
typedef struct S9E0 { u8 pad0[0xC]; s32 fC; u8 pad10[0x64 - 0x10]; s32 f64; s32 f68; s32 *f6C; u8 f70; } S9E0;
typedef struct N8013A6DC { u8 pad0[8]; struct N8013A6DC *next; s32 fC; s32 f10; s32 f14; u8 pad18[0x4C - 0x18]; u32 f4C; u8 pad50[0xA4 - 0x50]; s32 fA4; } N8013A6DC;
extern s32 HSD_TlutAlloc(void);
extern s32 HSD_TObjTevAlloc(void);
typedef struct { s32 a; s32 b; } Pair8;
void __assert(void *, int, void *);
extern void *memcpy(void *, const void *, u32);
extern void HSD_Panic(void *, s32, void *);
extern char lbl_801A54C0[];
extern u32 lbl_801FFE50;
extern u32 lbl_801FFE54;
void hsdFreeMemPiece(void *, int);
void HSD_Free(void *);
void HSD_AObjRemove(void *);
void TObjUpdateFunc(Obj139AF4 *, int, f32 *);
typedef struct { u8 p0[4]; s32 f4, f8, fC; f32 f10, f14, f18; s32 f1C, f20, f24, f28, f2C, f30, f34, f38; u8 f3C, f3D; u8 p3E[2]; s32 f40; f32 f44; s32 f48, f4C, f50, f54, f58; } Src80139EC4;
typedef struct { u8 p0[8]; s32 f8, fC, f10, f14; f32 f18, f1C, f20; u8 p24[4]; s32 f28, f2C, f30, f34, f38, f3C, f40, f44; u8 f48, f49; u8 p4A[2]; s32 f4C; f32 f50; s32 f54, f58, f5C, f60, f64; u8 p68[8]; u8 f70; u8 p71[0x37]; s32 fA8; } Dst80139EC4;
s32 TObjLoad(Dst80139EC4 *, Src80139EC4 *);

void **HSD_TObjLoadDesc(void **arg0);
s32 HSD_TlutLoadDesc(void *arg0);
s32 HSD_TObjTevLoadDesc(void *arg0);
void fn_8014F6B4(s32 arg0);
void MakeTextureMtx(S8013A1FC *p);
void TObjMakeTExp(char *, int, int, int *, int *, int);
void TObjRelease(void *);
void TObjAmnesia(void *);
typedef struct N8013B9C0 {
    char pad0[8];
    struct N8013B9C0 *next;
    u32 fC;
    u32 f10;
    u32 f14;
    char pad18[0x34];
    u32 f4C;
    char pad50[0x54];
    s32 fA4;
} N8013B9C0;
s32 HSD_TObjAssignResources(void *);
typedef struct Node8013A978 {
    char pad0[8];
    struct Node8013A978 *next;
    s32 fC;
    char pad10[0x3C];
    u32 f4C;
    char pad50[0x54];
    s32 fA4;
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
    s32 pad0; u32 f4; s32 f8, fC, f10, f14, f18, f1C, f20, f24, f28, f2C, f30;
    u8 f34; u8 pad35[3];
    s32 f38, f3C, f40, f44, f48, f4C, f50, f54;
    u8 f58; u8 pad59[3];
    s32 f5C, pad60, f64, f68, f6C, f70;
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

static inline S9E0Src *lookupTextureAnim(s32 id, S9E0Src *texanim) {
    S9E0Src *ta;
    for (ta = texanim; ta != NULL; ta = ta->next) {
        if (ta->f4 == id) {
            return ta;
        }
    }
    return NULL;
}

void HSD_TObjAddAnim(S9E0 *obj, S9E0Src *list) {
    S9E0Src *src;
    s32 i;

    if (obj != NULL) {
        src = lookupTextureAnim(obj->fC, list);
        if (src != NULL) {
            if ((u32)obj->f64 != 0) {
                HSD_AObjRemove((void *)obj->f64);
            }
            obj->f64 = HSD_AObjLoadDesc(src->f8);
            obj->f68 = src->fC;
            if (obj->f6C != NULL) {
                for (i = 0; (u32)obj->f6C[i] != 0; i++) {
                    HSD_TlutRemove(obj->f6C[i]);
                }
                HSD_Free(obj->f6C);
            }
            if (src->f16 != 0) {
                obj->f6C = (s32 *)HSD_MemAlloc((src->f16 + 1) * 4);
                for (i = 0; i < src->f16; i++) {
                    obj->f6C[i] = HSD_TlutLoadDesc((void *)src->f10[i]);
                }
                obj->f6C[i] = 0;
            } else {
                obj->f6C = NULL;
            }
            obj->f70 = 0xFF;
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
        void **t;
        if (obj->f68 == 0) __assert(&lbl_801FF048, 0x115, "tobj->imagetbl");
        t = (void **)obj->f68;
        if (t[(s32)*val] != 0) {
            obj->f58 = (void **)t[(u32)*val];
        }
        break;
    }
    case 10:
        if (obj->f6C != 0) obj->f70 = (s32)*val;
        break;
    case 9:
        obj->f50 = *val;
        break;
    case 6: obj->f18 = *val; goto flag;
    case 7: obj->f1C = *val; goto flag;
    case 8: obj->f20 = *val; goto flag;
    case 2: obj->f34 = *val; goto flag;
    case 3: obj->f38 = *val; goto flag;
    case 4: obj->f28 = *val; goto flag;
    case 5:
        obj->f2C = *val;
    flag:
        obj->flags4C |= 0x80000000;
        break;
    case 11:
        if (obj->f60 != 0) obj->f60[1] = *val;
        break;
#define CB(n, o) case n: if (obj->fA8 != 0) obj->fA8[o] = (s32)(lbl_80201AA0 * *val); break;
    CB(12, 0x10) CB(13, 0x11) CB(14, 0x12) CB(15, 0x13) CB(16, 0x14) CB(17, 0x15)
    CB(18, 0x16) CB(19, 0x17) CB(20, 0x18) CB(21, 0x19) CB(22, 0x1A) CB(23, 0x1B)
    case 24:
        obj->f50 = *val;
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
    arg0->f8 = (s32)HSD_TObjLoadDesc((void **)arg1->f4);
    arg0->fC = arg1->f8;
    arg0->f10 = arg1->fC;
    arg0->f14 = 0x3C;
    arg0->f18 = arg1->f10;
    arg0->f1C = arg1->f14;
    arg0->f20 = arg1->f18;
    *(Pair8 *)&arg0->f28 = *(Pair8 *)&arg1->f1C;
    arg0->f30 = arg1->f24;
    *(Pair8 *)&arg0->f34 = *(Pair8 *)&arg1->f28;
    arg0->f3C = arg1->f30;
    arg0->f40 = arg1->f34;
    arg0->f44 = arg1->f38;
    arg0->f48 = arg1->f3C;
    arg0->f49 = arg1->f3D;
    arg0->f4C = arg1->f40;
    arg0->f50 = arg1->f44;
    arg0->f54 = arg1->f48;
    arg0->f58 = arg1->f4C;
    arg0->f5C = HSD_TlutLoadDesc((void *)arg1->f50);
    arg0->f60 = arg1->f54;
    arg0->f64 = 0;
    arg0->f4C |= 0x80000000;
    arg0->f70 = 0xFF;
    arg0->fA8 = HSD_TObjTevLoadDesc((void *)arg1->f58);
    fn_8014F6B4(2);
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
        n = (u32 *)lbl_801FFE54;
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

s32 HSD_TexMapID2PTTexMtx(u32 arg0) {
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
    if (p->b48 != 0 && p->b49 != 0) ok = 1;
    if (ok == 0) __assert(&lbl_801FF048, 0x258, "tobj->repeat_s && tobj->repeat_t");
    if (__fabsf(p->f28) < lbl_80201AA4) a = lbl_80201AA8; else a = (float)p->b48 / p->f28;
    if (__fabsf(p->f2c) < lbl_80201AA4) b = lbl_80201AA8; else b = (float)p->b49 / p->f2c;
    c = p->f30;
    sp14[0] = p->f18;
    sp14[1] = p->f1c;
    sp14[2] = -p->f20;
    e = -p->f34;
    if (p->i44 == 2) d = lbl_80201AAC / ((float)p->b49 / p->f2c); else d = lbl_80201AA8;
    PSMTXTrans(p->m74, e, -(p->f38 + d), p->f3c);
    HSD_MkRotationMtx(sp30, sp14);
    PSMTXConcat(sp30, p->m74, p->m74);
    PSMTXScale(sp30, a, b, c);
    PSMTXConcat(sp30, p->m74, p->m74);
}

void TObjSetupMtx(u8 *arg0) {
    extern void PSMTXConcat(void *, void *, void *);
    extern void PSMTXMultVecSR(void *, void *, void *);
    extern void PSVECNormalize(void *, void *);
    extern void GXLoadTexMtxImm();
    extern void HSD_LObjGetLightVector(void *, void *);
    extern void *HSD_LObjGetCurrentByType();
    extern void *HSD_CObjGetInvViewingMtxPtrDirect();
    extern s32 HSD_CObjGetCurrent(void);
    extern void __assert();
    static f32 no_highlight_mtx[3][4] = {
        { 0.0f, 0.0f, 0.0f, 1.0f },
        { 0.0f, 0.0f, 0.0f, 1.0f },
        { 0.0f, 0.0f, 0.0f, 0.0f },
    };
    extern f32 lbl_80201AA8, lbl_80201AAC, lbl_80201AB8, lbl_80201ABC, lbl_80201AC0;
    extern f64 lbl_80201AC8;
    extern char lbl_801FF048, lbl_801FF058;
    f32 m[12];
    f32 v[3];
    f32 p[3];
    f32 q[12];
    f32 s10[12];
    s32 pad;
    u8 *self = arg0;
    u32 t = *(u32 *)(self + 0x4C);
    if ((t & 0xF) != 4) {
        if (t & 0x80000000) {
            (*(void (**)(void *))(*(u8 **)self + 0x3C))(self);
            *(u32 *)(self + 0x4C) &= 0x7FFFFFFF;
        }
        t = *(u32 *)(self + 0x4C);
        switch (t & 0xF) {
        case 1:
            m[0] = lbl_80201AB8 * *(f32 *)(self + 0x74);
            m[1] = lbl_80201ABC * *(f32 *)(self + 0x78);
            m[2] = lbl_80201AA8;
            m[3] = *(f32 *)(self + 0x80) + (*(f32 *)(self + 0x7C) + (lbl_80201AB8 * *(f32 *)(self + 0x74) + lbl_80201AB8 * *(f32 *)(self + 0x78)));
            m[4] = lbl_80201AB8 * *(f32 *)(self + 0x84);
            m[5] = lbl_80201ABC * *(f32 *)(self + 0x88);
            m[6] = lbl_80201AA8;
            m[7] = *(f32 *)(self + 0x90) + (*(f32 *)(self + 0x8C) + (lbl_80201AB8 * *(f32 *)(self + 0x84) + lbl_80201AB8 * *(f32 *)(self + 0x88)));
            m[8] = lbl_80201AB8 * *(f32 *)(self + 0x94);
            m[9] = lbl_80201ABC * *(f32 *)(self + 0x98);
            m[10] = lbl_80201AA8;
            m[11] = *(f32 *)(self + 0xA0) + (*(f32 *)(self + 0x9C) + (lbl_80201AB8 * *(f32 *)(self + 0x94) + lbl_80201AB8 * *(f32 *)(self + 0x98)));
            GXLoadTexMtxImm(m, *(s32 *)(self + 0x14), 0);
            return;
        case 2: {
            void *a = HSD_LObjGetCurrentByType(1);
            if (a != NULL) {
                u8 *b = (u8 *)HSD_CObjGetCurrent();
                if (b == NULL) {
                    __assert(&lbl_801FF048, 0x2B3, &lbl_801FF058);
                }
                HSD_LObjGetLightVector(a, v);
                PSMTXMultVecSR(b + 0x54, v, v);
                v[2] += lbl_80201AC0;
                PSVECNormalize(v, p);
                p[0] = p[0] * lbl_80201AC8;
                p[1] = p[1] * lbl_80201AC8;
                p[2] = p[2] * lbl_80201AC8;
                q[0] = *(f32 *)(self + 0x74) * p[0];
                q[1] = *(f32 *)(self + 0x74) * p[1];
                q[2] = *(f32 *)(self + 0x74) * p[2];
                q[3] = lbl_80201AB8 * *(f32 *)(self + 0x74) + *(f32 *)(self + 0x80);
                q[4] = *(f32 *)(self + 0x84) * p[0];
                q[5] = *(f32 *)(self + 0x84) * p[1];
                q[6] = *(f32 *)(self + 0x84) * p[2];
                q[7] = lbl_80201AB8 * *(f32 *)(self + 0x84) + *(f32 *)(self + 0x90);
                q[10] = lbl_80201AA8;
                q[9] = lbl_80201AA8;
                q[8] = lbl_80201AA8;
                q[11] = lbl_80201AAC;
                GXLoadTexMtxImm(q, *(s32 *)(self + 0x14), 0);
                return;
            }
            GXLoadTexMtxImm(no_highlight_mtx, *(s32 *)(self + 0x14), 0);
            return;
        }
        case 3:
            HSD_CObjGetCurrent();
            PSMTXConcat(self + 0x74, HSD_CObjGetInvViewingMtxPtrDirect(), s10);
            GXLoadTexMtxImm(s10, *(s32 *)(self + 0x14), 0);
            return;
        default:
            if (t & 0x01000000) {
                GXLoadTexMtxImm(self + 0x74, *(s32 *)(self + 0x14), 1);
                return;
            }
            GXLoadTexMtxImm(self + 0x74, *(s32 *)(self + 0x14), 0);
            break;
        }
    }
}

extern void GXSetTexCoordGen2(s32, s32, s32, s32, s32, s32);
void HSD_TObjSetupTextureCoordGen(N8013A6DC *p) {
    extern void GXSetTexCoordGen2(s32, s32, s32, s32, s32, s32);
    extern s32 HSD_TexCoordID2TexGenSrc(u32);
    extern s32 HSD_LObjGetLightMaskDiffuse(void);
    static s32 bump_func[8] = { 2, 3, 4, 5, 6, 7, 8, 9 };
    s32 *tbl = bump_func;
    N8013A6DC *cur = p;
    s32 i;
    for (; cur != 0; cur = cur->next) {
        u32 flags;
        u32 flag;
        s32 bits;
        if (cur->fC == 0xFF) continue;
        flags = cur->f4C;
        flag = flags & 0x01000000;
        if (flag != 0) {
            switch (flags & 0xF) {
            case 3:
                GXSetTexCoordGen2(cur->fA4, 0, 0, 0, 0, cur->f14);
                break;
            case 1:
            case 2:
                GXSetTexCoordGen2(cur->fA4, 0, 1, 0x1E, 1, cur->f14);
                break;
            default:
                if (flag != 0) {
                    GXSetTexCoordGen2(cur->fA4, 1, cur->f10, cur->f14, 0, 0x7D);
                } else {
                    GXSetTexCoordGen2(cur->fA4, 1, cur->f10, 0x3C, 0, cur->f14);
                }
                break;
            }
            bits = HSD_LObjGetLightMaskDiffuse();
            for (i = 0; i < 8; i++) {
                if (bits & (1 << i)) break;
            }
            if (i >= 8) i = 0;
            GXSetTexCoordGen2(cur->fA4 + 1, tbl[i], HSD_TexCoordID2TexGenSrc(cur->fA4), 0x3C, 0, 0x7D);
        } else if ((flags & 0xF) == 4) {
            GXSetTexCoordGen2(cur->fA4, 0xA, cur->f10, 0x3C, 0, 0x7D);
        } else {
            switch (flags & 0xF) {
            case 3:
                GXSetTexCoordGen2(cur->fA4, 0, 0, 0, 0, cur->f14);
                break;
            case 1:
            case 2:
                GXSetTexCoordGen2(cur->fA4, 0, 1, 0x1E, 1, cur->f14);
                break;
            default:
                if (flag != 0) {
                    GXSetTexCoordGen2(cur->fA4, 1, cur->f10, cur->f14, 0, 0x7D);
                } else {
                    GXSetTexCoordGen2(cur->fA4, 1, cur->f10, 0x3C, 0, cur->f14);
                }
                break;
            }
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

    for (; tobj != NULL && (tobj->f4C & 0xF) == 3; tobj = tobj->next) {
        tevdesc.f8 = HSD_StateAssignTev();
        tevdesc.fC = tobj->fA4;
        tevdesc.f10 = tobj->fC;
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
        if (node->fC == 0xFF) {
            continue;
        }
        if (node->f4C & 0x01000000) {
            bump_tevdesc.f8 = HSD_StateAssignTev();
            bump_tevdesc.fC = node->fA4;
            bump_tevdesc.f10 = node->fC;
            bump_tevdesc.f18 = 0;
            bump_tevdesc.f3C = 0;
            bump_tevdesc.f34 = 0;
            HSD_SetupTevStage(&bump_tevdesc);
            bump_tevdesc.f8 = HSD_StateAssignTev();
            bump_tevdesc.fC = node->fA4 + 1;
            bump_tevdesc.f18 = 1;
            bump_tevdesc.f3C = 1;
            bump_tevdesc.f34 = 1;
            HSD_SetupTevStage(&bump_tevdesc);
        }
        if (node->f4C & 0x100) {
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

s32 HSD_TObjAssignResources(void *arg0) {
    extern M2C_UNK lbl_801FF048;
    extern char lbl_801A5580[];
    extern s32 HSD_Index2TexMap(u32);
    extern s32 HSD_Index2TexCoord(u32);
    extern void HSD_Panic(void *, s32, void *);
    N8013B9C0 *head = arg0;
    N8013B9C0 *q4 = NULL;
    N8013B9C0 *q24 = NULL;
    u32 limit = 8;
    s32 b = 0;
    u32 a = 0;
    N8013B9C0 *p;
    N8013B9C0 *s;
    N8013B9C0 *r;

    if (head == NULL) {
        return 0;
    }
    for (s = head; s != NULL; s = s->next) {
        if ((s->f4C & 0xF) == 4) {
            q4 = s;
        } else if (s->f4C & 0x1000000) {
            q24 = s;
        }
    }
    if (q4 != NULL) {
        limit = 7;
    }
    if (q24 != NULL) {
        limit -= 2;
    }
    for (p = head; p != NULL; p = p->next) {
        if ((p->f4C & 0xF) == 4) {
            if (p != q4) {
                p->fC = 0xFF;
            }
        } else if (p->f4C & 0x1000000) {
            if (p != q24) {
                p->fC = 0xFF;
            }
        } else if (a < limit) {
            s32 t;
            p->fC = HSD_Index2TexMap(a++);
            switch (p->fC) {
            case 0: p->f14 = 0x40; break;
            case 1: p->f14 = 0x43; break;
            case 2: p->f14 = 0x46; break;
            case 3: p->f14 = 0x49; break;
            case 4: p->f14 = 0x4C; break;
            case 5: p->f14 = 0x4F; break;
            case 6: p->f14 = 0x52; break;
            case 7: p->f14 = 0x55; break;
            default:
                HSD_Panic(&lbl_801FF048, 0x249, lbl_801A5580);
                p->f14 = 0;
                break;
            }
            t = p->f4C & 0xF;
            if (t >= 1 && t < 4) {
                p->fA4 = HSD_Index2TexCoord(b++);
            }
        } else {
            p->fC = 0xFF;
        }
    }
    for (r = head; r != NULL; r = r->next) {
        if (r->fC != 0xFF && !(r->f4C & 0x1000000) && (r->f4C & 0xF) == 0) {
            r->fA4 = HSD_Index2TexCoord(b++);
        }
    }
    if (q24 != NULL) {
        q24->fC = HSD_Index2TexMap(a++);
        q24->f14 = 0x39;
        q24->fA4 = HSD_Index2TexCoord(b);
        b += 2;
    }
    if (q4 != NULL) {
        q4->fC = HSD_Index2TexMap(a);
        q4->fA4 = HSD_Index2TexCoord(b++);
    }
    return b;
}

void HSD_TObjSetup(DrawNode *node) {
    extern char lbl_801FF048;
    extern char lbl_801FF060;
    extern char lbl_801FF064;
    extern u32 lbl_801FFE54;
    extern s32 HSD_TObjAssignResources(void *);
    extern void HSD_Index2TexCoord(s32);
    extern void HSD_StateRegisterTexGen(void);
    extern void TObjSetupMtx(void *);
    extern void __assert(void *, int, void *);
    extern void GXInitTlutObj(void *, u32, u32, u16);
    extern void GXLoadTlut(void *, s32);
    extern void GXInitTexObjCI(void *, u32, u16, u16, s32, s32, s32, s32, s32);
    extern void GXInitTexObj(void *, u32, u16, u16, s32, s32, s32, s32);
    extern void GXInitTexObjLOD(void *, s32, s32, u8, u8, s32, f32, f32, f32);
    extern void GXLoadTexObj(void *, s32);
    u8 sp58[0x10];
    u8 sp38[0x20];
    TexInfo *list[8];
    s32 count = 0;
    s32 idxA = 0;
    s32 idxB = 0x10;
    char *base = lbl_801A54C0;
    DrawInfo *info;
    MatInfo *mat;
    TexInfo *tex;
    s32 flags;
    s32 i;
    lbl_801FFE54 = (u32)node;
    if (node != 0) {
        s32 n = HSD_TObjAssignResources(node);
        if (n > 0) {
            HSD_Index2TexCoord(n - 1);
            HSD_StateRegisterTexGen();
        }
        for (; node != 0; node = node->next) {
            info = node->unk58;
            if (node->unkC == 0xFF) continue;
            TObjSetupMtx(node);
            if (info == 0) __assert(&lbl_801FF048, 0x635, base + 0x2A8);
            if (info->unk0 == 0) __assert(&lbl_801FF048, 0x636, base + 0x2B4);
            mat = node->unk60 ? node->unk60 : (MatInfo *)(base + 0x298);
            flags = mat->unk0;
            switch (info->unk8) {
            case 8: case 9: case 10:
                if (node->unk70 != 0xFF) tex = node->unk6C[node->unk70];
                else tex = node->unk5C;
                if (tex == 0) __assert(&lbl_801FF048, 0x646, &lbl_801FF064);
                for (i = 0; i < count; i++) {
                    if (list[i]->unkC == tex->unkC) break;
                }
                if (i < count) {
                    tex->unk8 = list[i]->unk8;
                } else if (count < 8) {
                    if (tex->unkC >= 0x100) tex->unk8 = idxB++;
                    else tex->unk8 = idxA++;
                    GXInitTlutObj(sp58, tex->unk0, tex->unk4, tex->unkC);
                    GXLoadTlut(sp58, tex->unk8);
                    list[count] = tex;
                    count++;
                } else {
                    tex->unk8 = 0;
                }
                GXInitTexObjCI(sp38, info->unk0, info->unk4, info->unk6, info->unk8, node->unk40, node->unk44, info->unkC != 0, tex->unk8);
                if (flags == 5) flags = 3;
                break;
            case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 0xE:
                GXInitTexObj(sp38, info->unk0, info->unk4, info->unk6, info->unk8, node->unk40, node->unk44, info->unkC != 0);
                break;
            default:
                __assert(&lbl_801FF048, 0x682, &lbl_801FF060);
                break;
            }
            if (info->unkC == 0) flags &= 1;
            GXInitTexObjLOD(sp38, flags, node->unk54, mat->unk8, mat->unk9, mat->unkC, info->unk10, info->unk14, mat->unk4);
            GXLoadTexObj(sp38, node->unkC);
        }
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
    extern char lbl_801A54C0[];
    extern u32 lbl_801FFE50;
    extern char lbl_801FF048;
    extern char lbl_801FF070;
    void *var_r31 = hsdNew(lbl_801FFE50 ? (char *)lbl_801FFE50 : lbl_801A54C0);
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
    (*(void (**)(void *))(*(char **)(lbl_801A54C0 + 0x14) + 0x30))(self);
}

extern char lbl_801A54C0[];
extern u32 lbl_801FFE50;
extern u32 lbl_801FFE54;
void TObjAmnesia(void *self) {
    if ((u32)self == lbl_801FFE50) {
        lbl_801FFE50 = 0;
    }
    if ((u32)self == (u32)lbl_801A54C0) {
        lbl_801FFE54 = 0;
    }
    (*(void (**)(void *))(*(char **)(lbl_801A54C0 + 0x14) + 0x38))(self);
}

void TObjInfoInit(void) {
    extern char lbl_801A71B0[];
    void hsdInitClassInfo(void *, void *, void *, void *, int, int);
    hsdInitClassInfo(lbl_801A54C0, lbl_801A71B0, lbl_801A54C0 + 0x4A8, lbl_801A54C0 + 0x4C0, 0x4C, 0xAC);
    *(void **)(lbl_801A54C0 + 0x30) = TObjRelease;
    *(void **)(lbl_801A54C0 + 0x38) = TObjAmnesia;
    *(void **)(lbl_801A54C0 + 0x40) = TObjLoad;
    *(void **)(lbl_801A54C0 + 0x44) = TObjMakeTExp;
    *(void **)(lbl_801A54C0 + 0x3C) = MakeTextureMtx;
    *(void **)(lbl_801A54C0 + 0x48) = TObjUpdateFunc;
}
