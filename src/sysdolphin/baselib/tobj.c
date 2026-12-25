/* 0x801398E0-0x8013C7DC. File name from an assert. */
#include "common.h"
#include "sysdolphin/baselib/aobj.h"
#include "sysdolphin/baselib/class.h"
#include "sysdolphin/baselib/cobj.h"
#include "sysdolphin/baselib/debug.h"
#include "sysdolphin/baselib/initialize.h"
#include "sysdolphin/baselib/lobj.h"
#include "sysdolphin/baselib/memory.h"
#include "sysdolphin/baselib/mtx.h"
#include "sysdolphin/baselib/object.h"
#include "sysdolphin/baselib/tev.h"
#include "sysdolphin/baselib/texp.h"
#include "sysdolphin/baselib/tobj.h"
#include "dolphin/gx.h"
#include "dolphin/gx/GXEnum.h"
#include "dolphin/mtx.h"
#include "dolphin/os.h"
#include "string.h"

extern char lbl_801FF064;
extern s32 lbl_801FF048;
extern s32 lbl_801FF060;
extern HSD_TObj *tobjCurrentList;
extern HSD_ClassInfo *tobjDefaultClass;

HSD_TObjInfo hsdTObj = { { { { TObjInfoInit } } } };

typedef struct HSD_CObj {
    u8 pad0[0x54];
    f32 view_mtx[3][4];
} HSD_CObj;

static inline void *HSD_CObjGetViewingMtxPtrDirect(HSD_CObj *cobj) {
    return cobj->view_mtx;
}

static inline HSD_TexAnim *lookupTextureAnim(GXTexMapID id, HSD_TexAnim *texanim) {
    HSD_TexAnim *ta;
    for (ta = texanim; ta != NULL; ta = ta->next) {
        if (ta->id == id) {
            return ta;
        }
    }
    return NULL;
}

void HSD_TObjAddAnim(HSD_TObj *tobj, HSD_TexAnim *texanim) {
    HSD_TexAnim *ta;
    s32 i;

    if (tobj != NULL) {
        ta = lookupTextureAnim(tobj->id, texanim);
        if (ta != NULL) {
            if (tobj->aobj != NULL) {
                HSD_AObjRemove(tobj->aobj);
            }
            tobj->aobj = HSD_AObjLoadDesc(ta->aobjdesc);
            tobj->imagetbl = ta->imagetbl;
            if (tobj->tluttbl != NULL) {
                for (i = 0; tobj->tluttbl[i] != NULL; i++) {
                    HSD_TlutRemove(tobj->tluttbl[i]);
                }
                HSD_Free(tobj->tluttbl);
            }
            if (ta->n_tluttbl != 0) {
                tobj->tluttbl = (HSD_Tlut **) HSD_MemAlloc((ta->n_tluttbl + 1) * sizeof(HSD_Tlut *));
                for (i = 0; i < ta->n_tluttbl; i++) {
                    tobj->tluttbl[i] = HSD_TlutLoadDesc(ta->tluttbl[i]);
                }
                tobj->tluttbl[i] = NULL;
            } else {
                tobj->tluttbl = NULL;
            }
            tobj->tlut_no = 0xFF;
        }
    }
}

void HSD_TObjAddAnimAll(HSD_TObj *tobj, HSD_TexAnim *texanim) {
    HSD_TObj *p;
    if (tobj != NULL) {
        for (p = tobj; p != NULL; p = p->next) {
            HSD_TObjAddAnim(p, texanim);
        }
    }
}

void HSD_TObjReqAnimAllByFlags(HSD_TObj *tobj, u32 flags, f32 frame) {
    HSD_TObj *p;
    if (tobj != NULL) {
        for (p = tobj; p != NULL; p = p->next) {
            if (p != NULL && (flags & 0x10) != 0) {
                HSD_AObjReqAnim(p->aobj, frame);
            }
        }
    }
}

void TObjUpdateFunc(void *obj, s32 type, f32 *val) {
    HSD_TObj *tobj = obj;
    if (tobj == NULL) return;
    switch (type) {
    case 1: {
        int n;
        if (tobj->imagetbl == NULL) __assert(&lbl_801FF048, 0x115, "tobj->imagetbl");
        n = (int) *val;
        if (tobj->imagetbl[(int) *val] != NULL) {
            tobj->imagedesc = tobj->imagetbl[n];
        }
        break;
    }
    case 10:
        if (tobj->tluttbl != NULL) tobj->tlut_no = (s32) *val;
        break;
    case 9:
        tobj->blending = *val;
        break;
    case 6: tobj->rotate.x = *val; goto mtx_dirty;
    case 7: tobj->rotate.y = *val; goto mtx_dirty;
    case 8: tobj->rotate.z = *val; goto mtx_dirty;
    case 2: tobj->translate.x = *val; goto mtx_dirty;
    case 3: tobj->translate.y = *val; goto mtx_dirty;
    case 4: tobj->scale.x = *val; goto mtx_dirty;
    case 5:
        tobj->scale.y = *val;
    mtx_dirty:
        tobj->flags |= 0x80000000;
        break;
    case 11:
        if (tobj->lod != NULL) tobj->lod->LODBias = *val;
        break;
#define TEV_COLOR(n, field) case n: if (tobj->tev != NULL) tobj->tev->field = (s32) (255.0f * *val); break;
    TEV_COLOR(12, konst.r) TEV_COLOR(13, konst.g) TEV_COLOR(14, konst.b) TEV_COLOR(15, konst.a)
    TEV_COLOR(16, tev0.r) TEV_COLOR(17, tev0.g) TEV_COLOR(18, tev0.b) TEV_COLOR(19, tev0.a)
    TEV_COLOR(20, tev1.r) TEV_COLOR(21, tev1.g) TEV_COLOR(22, tev1.b) TEV_COLOR(23, tev1.a)
    case 24:
        tobj->blending = *val;
        break;
    }
}

void HSD_TObjAnimAll(HSD_TObj *tobj) {
    HSD_TObj *p;
    if (tobj != NULL) {
        for (p = tobj; p != NULL; p = p->next) {
            if (p != NULL) {
                HSD_AObjInterpretAnim(p->aobj, p, HSD_TOBJ_METHOD(p)->update);
            }
        }
    }
}

s32 TObjLoad(HSD_TObj *tobj, HSD_TObjDesc *desc) {
    tobj->next = HSD_TObjLoadDesc(desc->next);
    tobj->id = desc->id;
    tobj->src = desc->src;
    tobj->mtxid = GX_IDENTITY;
    tobj->rotate.x = desc->rotate.x;
    tobj->rotate.y = desc->rotate.y;
    tobj->rotate.z = desc->rotate.z;
    tobj->scale = desc->scale;
    tobj->translate = desc->translate;
    tobj->wrap_s = desc->wrap_s;
    tobj->wrap_t = desc->wrap_t;
    tobj->repeat_s = desc->repeat_s;
    tobj->repeat_t = desc->repeat_t;
    tobj->flags = desc->flags;
    tobj->blending = desc->blending;
    tobj->magFilt = desc->magFilt;
    tobj->imagedesc = desc->imagedesc;
    tobj->tlut = HSD_TlutLoadDesc(desc->tlutdesc);
    tobj->lod = desc->lod;
    tobj->aobj = NULL;
    tobj->flags |= 0x80000000;
    tobj->tlut_no = 0xFF;
    tobj->tev = HSD_TObjTevLoadDesc(desc->tevdesc);
    hsdInvalidateCache(2);
    return 0;
}

HSD_TObj *HSD_TObjLoadDesc(HSD_TObjDesc *desc) {
    extern char lbl_801FF050;
    HSD_TObj *tobj;
    HSD_ClassInfo *info;
    if (desc != NULL) {
        if (desc->class_name == NULL || (info = hsdSearchClassInfo(desc->class_name)) == NULL) {
            tobj = HSD_TObjAlloc();
        } else {
            tobj = hsdNew(info);
            if (tobj == NULL) {
                __assert(&lbl_801FF048, 0x1DE, &lbl_801FF050);
            }
        }
        HSD_TOBJ_METHOD(tobj)->load(tobj, desc);
        return tobj;
    }
    return NULL;
}

HSD_Tlut *HSD_TlutLoadDesc(HSD_TlutDesc *desc) {
    HSD_Tlut *tlut;
    if (desc != NULL) {
        tlut = HSD_TlutAlloc();
        memcpy(tlut, desc, sizeof(HSD_Tlut));
        return tlut;
    }
    return NULL;
}

HSD_TObjTev *HSD_TObjTevLoadDesc(HSD_TObjTev *desc) {
    HSD_TObjTev *tev;
    if (desc != NULL) {
        tev = HSD_TObjTevAlloc();
        memcpy(tev, desc, sizeof(HSD_TObjTev));
        return tev;
    }
    return NULL;
}

HSD_TObj *_HSD_TObjGetCurrentByType(HSD_TObj *from, u32 mapping) {
    HSD_TObj *tobj;
    if (from == NULL) {
        tobj = tobjCurrentList;
    } else {
        tobj = from->next;
    }
    while (tobj != NULL) {
        if ((tobj->flags & 0xF) == mapping) {
            return tobj;
        }
        tobj = tobj->next;
    }
    return NULL;
}

s32 HSD_TexMapID2PTTexMtx(s32 id) {
    switch (id) {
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

void MakeTextureMtx(HSD_TObj *tobj) {
    s32 pad[4];
    Mtx mtx;
    s32 pad2[4];
    Vec rot;
    s32 pad3[2];
    float scale_s, scale_t, scale_r, offset, trans;
    int ok = 0;
    if (tobj->repeat_s != 0 && tobj->repeat_t != 0) ok = 1;
    if (ok == 0) __assert(&lbl_801FF048, 0x258, "tobj->repeat_s && tobj->repeat_t");
    if (__fabsf(tobj->scale.x) < 1e-10f) scale_s = 0.0f; else scale_s = (float) tobj->repeat_s / tobj->scale.x;
    if (__fabsf(tobj->scale.y) < 1e-10f) scale_t = 0.0f; else scale_t = (float) tobj->repeat_t / tobj->scale.y;
    scale_r = tobj->scale.z;
    rot.x = tobj->rotate.x;
    rot.y = tobj->rotate.y;
    rot.z = -tobj->rotate.z;
    trans = -tobj->translate.x;
    if (tobj->wrap_t == GX_MIRROR) offset = 1.0f / ((float) tobj->repeat_t / tobj->scale.y); else offset = 0.0f;
    PSMTXTrans(tobj->mtx, trans, -(tobj->translate.y + offset), tobj->translate.z);
    HSD_MkRotationMtx(mtx, &rot);
    PSMTXConcat(mtx, tobj->mtx, tobj->mtx);
    PSMTXScale(mtx, scale_s, scale_t, scale_r);
    PSMTXConcat(mtx, tobj->mtx, tobj->mtx);
}

void TObjSetupMtx(HSD_TObj *tobj) {
    extern char lbl_801FF058;
    f32 *row;
    s32 i;

    if ((tobj->flags & 0xF) == 4) {
        return;
    }
    if (tobj->flags & 0x80000000) {
        HSD_TOBJ_METHOD(tobj)->make_mtx(tobj);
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
        HSD_LObj *lobj = HSD_LObjGetCurrentByType(1);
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
        PSMTXConcat(tobj->mtx, HSD_CObjGetInvViewingMtxPtrDirect((void *) HSD_CObjGetCurrent()), mtx);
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

static inline void setupTextureCoordGen(HSD_TObj *tobj) {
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
static inline void setupBumpCoordGen(HSD_TObj *tobj) {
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
void HSD_TObjSetupTextureCoordGen(HSD_TObj *tobj) {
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

static inline void setup_toon_tev(HSD_TObj *tobj) {
    static HSD_TevDesc tevdesc = {
        0, 1, -1, 0xFF, 0xFF, 0xFF, 0, 15, 0, 8, 15, 0, 0,
        1,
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

void HSD_TObjSetupVolatileTev(HSD_TObj *tobj, u32 unusedRendermode) {
    static HSD_TevDesc bump_tevdesc = {
        0, 1, -1, 0xFF, 0xFF, 4, 1, 15, 8, 10, 0, 0, 0,
        1,
        0, 1, 7, 7, 7, 0, 0, 0,
        1,
    };

    for (; tobj != NULL; tobj = tobj->next) {
        if (tobj->id == 0xFF) {
            continue;
        }
        if (tobj->flags & 0x01000000) {
            bump_tevdesc.stage = HSD_StateAssignTev();
            bump_tevdesc.coord = tobj->coord;
            bump_tevdesc.map = tobj->id;
            bump_tevdesc.clr_op = 0;
            bump_tevdesc.alpha_op = 0;
            bump_tevdesc.clr_clamp = 0;
            HSD_SetupTevStage(&bump_tevdesc);
            bump_tevdesc.stage = HSD_StateAssignTev();
            bump_tevdesc.coord = tobj->coord + 1;
            bump_tevdesc.clr_op = 1;
            bump_tevdesc.alpha_op = 1;
            bump_tevdesc.clr_clamp = 1;
            HSD_SetupTevStage(&bump_tevdesc);
        }
        if (tobj->flags & 0x100) {
            setup_toon_tev(tobj);
            break;
        }
    }
}

void MakeColorGenTExp(u32 unusedLightmap, HSD_TObj *tobj, HSD_TExp **c, HSD_TExp **a, HSD_TExp **list, int unusedRepeat) {
    HSD_TObjTev *tev = tobj->tev;
    int use_konst_rgb = 0, use_konst_r = 0, use_konst_g = 0, use_konst_b = 0, use_konst_a = 0, use_tev0_rgb = 0, use_tev0_a = 0, use_tev1_rgb = 0, use_tev1_a = 0;
    int i;
    HSD_TExp *texp;
    HSD_TExp *texp2;
    HSD_TExp *konst_rgb, *konst_r, *konst_g, *konst_b, *konst_a, *tev0_rgb, *tev0_a, *tev1_rgb, *tev1_a;
    u8 *in;

    in = tev->color_in;
    for (i = 0; i < 4; i++) {
        switch (in[i]) {
        case 0x80: use_konst_rgb = 1; break;
        case 0x81: use_konst_r = 1; break;
        case 0x82: use_konst_g = 1; break;
        case 0x83: use_konst_b = 1; break;
        case 0x84: use_konst_a = 1; break;
        case 0x85: use_tev0_rgb = 1; break;
        case 0x86: use_tev0_a = 1; break;
        case 0x87: use_tev1_rgb = 1; break;
        case 0x88: use_tev1_a = 1; break;
        }
    }
    in = tev->alpha_in;
    for (i = 0; i < 4; i++) {
        switch (in[i]) {
        case 0x40: use_konst_r = 1; break;
        case 0x41: use_konst_g = 1; break;
        case 0x42: use_konst_b = 1; break;
        case 0x43: use_konst_a = 1; break;
        case 0x44: use_tev0_a = 1; break;
        case 0x45: use_tev1_a = 1; break;
        }
    }
    if (use_konst_rgb) konst_rgb = HSD_TExpCnst(&tobj->tev->konst, 1, 0, list);
    if (use_konst_r) konst_r = HSD_TExpCnst(&tobj->tev->konst.r, 6, 0, list);
    if (use_konst_g) konst_g = HSD_TExpCnst(&tobj->tev->konst.g, 6, 0, list);
    if (use_konst_b) konst_b = HSD_TExpCnst(&tobj->tev->konst.b, 6, 0, list);
    if (use_konst_a) konst_a = HSD_TExpCnst(&tobj->tev->konst.a, 6, 0, list);
    if (use_tev0_rgb) tev0_rgb = HSD_TExpCnst(&tobj->tev->tev0, 1, 0, list);
    if (use_tev0_a) tev0_a = HSD_TExpCnst(&tobj->tev->tev0.a, 6, 0, list);
    if (use_tev1_rgb) tev1_rgb = HSD_TExpCnst(&tobj->tev->tev1, 1, 0, list);
    if (use_tev1_a) tev1_a = HSD_TExpCnst(&tobj->tev->tev1.a, 6, 0, list);
    texp = HSD_TExpTev(list);
    HSD_TExpOrder(texp, tobj, 0xFF);
    if (tev->active & 0x40000000) {
        int sels[4];
        HSD_TExp *exps[4];
        in = tev->color_in;
        for (i = 0; i < 4; i++) {
            switch (in[i]) {
            case 0xF: sels[i] = 7; exps[i] = NULL; break;
            case 0xC: sels[i] = 8; exps[i] = NULL; break;
            case 0xD: sels[i] = 0xC; exps[i] = NULL; break;
            case 8: sels[i] = 1; exps[i] = HSD_TEXP_TEX; break;
            case 9: sels[i] = 5; exps[i] = HSD_TEXP_TEX; break;
            case 0x80: sels[i] = 1; exps[i] = konst_rgb; break;
            case 0x81: sels[i] = 6; exps[i] = konst_r; break;
            case 0x82: sels[i] = 6; exps[i] = konst_g; break;
            case 0x83: sels[i] = 6; exps[i] = konst_b; break;
            case 0x84: sels[i] = 6; exps[i] = konst_a; break;
            case 0x85:
                texp2 = HSD_TExpTev(list);
                HSD_TExpOrder(texp2, NULL, 0xFF);
                HSD_TExpColorOp(texp2, 0, 0, 0, 1);
                HSD_TExpColorIn(texp2, 7, NULL, 7, NULL, 7, NULL, 1, tev0_rgb);
                sels[i] = 1; exps[i] = texp2;
                break;
            case 0x86:
                texp2 = HSD_TExpTev(list);
                HSD_TExpOrder(texp2, NULL, 0xFF);
                HSD_TExpColorOp(texp2, 0, 0, 0, 1);
                HSD_TExpColorIn(texp2, 7, NULL, 7, NULL, 7, NULL, 6, tev0_a);
                sels[i] = 1; exps[i] = texp2;
                break;
            case 0x87:
                texp2 = HSD_TExpTev(list);
                HSD_TExpOrder(texp2, NULL, 0xFF);
                HSD_TExpColorOp(texp2, 0, 0, 0, 1);
                HSD_TExpColorIn(texp2, 7, NULL, 7, NULL, 7, NULL, 1, tev1_rgb);
                sels[i] = 1; exps[i] = texp2;
                break;
            case 0x88:
                texp2 = HSD_TExpTev(list);
                HSD_TExpOrder(texp2, NULL, 0xFF);
                HSD_TExpColorOp(texp2, 0, 0, 0, 1);
                HSD_TExpColorIn(texp2, 7, NULL, 7, NULL, 7, NULL, 6, tev1_a);
                sels[i] = 1; exps[i] = texp2;
                break;
            default:
                __assert(&lbl_801FF048, 0x4B2, &lbl_801FF060);
                break;
            }
        }
        HSD_TExpColorOp(texp, tev->color_op, tev->color_bias, tev->color_scale, tev->color_clamp);
        HSD_TExpColorIn(texp, sels[0], exps[0], sels[1], exps[1], sels[2], exps[2], sels[3], exps[3]);
        *c = texp;
    }
    if (tev->active & 0x80000000) {
        int sels[4];
        HSD_TExp *exps[4];
        in = tev->alpha_in;
        for (i = 0; i < 4; i++) {
            switch (in[i]) {
            case 7: sels[i] = 7; exps[i] = NULL; break;
            case 4: sels[i] = 5; exps[i] = HSD_TEXP_TEX; break;
            case 0x40: sels[i] = 6; exps[i] = konst_r; break;
            case 0x41: sels[i] = 6; exps[i] = konst_g; break;
            case 0x42: sels[i] = 6; exps[i] = konst_b; break;
            case 0x43: sels[i] = 6; exps[i] = konst_a; break;
            case 0x44:
                texp2 = HSD_TExpTev(list);
                HSD_TExpOrder(texp2, NULL, 0xFF);
                HSD_TExpAlphaOp(texp2, 0, 0, 0, 1);
                HSD_TExpAlphaIn(texp2, 7, NULL, 7, NULL, 7, NULL, 6, tev0_a);
                sels[i] = 5; exps[i] = texp2;
                break;
            case 0x45:
                texp2 = HSD_TExpTev(list);
                HSD_TExpOrder(texp2, NULL, 0xFF);
                HSD_TExpAlphaOp(texp2, 0, 0, 0, 1);
                HSD_TExpAlphaIn(texp2, 7, NULL, 7, NULL, 7, NULL, 6, tev1_a);
                sels[i] = 5; exps[i] = texp2;
                break;
            default:
                __assert(&lbl_801FF048, 0x4FB, &lbl_801FF060);
                break;
            }
        }
        HSD_TExpAlphaOp(texp, tev->alpha_op, tev->alpha_bias, tev->alpha_scale, tev->alpha_clamp);
        HSD_TExpAlphaIn(texp, sels[0], exps[0], sels[1], exps[1], sels[2], exps[2], sels[3], exps[3]);
        *a = texp;
    }
}

void TObjMakeTExp(HSD_TObj *tobj, u32 lightmap, u32 lightmap_done, HSD_TExp **c, HSD_TExp **a, HSD_TExp **list) {
    HSD_TExp *texp;
    int repeat;
    HSD_TExp *c_src;
    HSD_TExp *a_src;
    int done;
    HSD_TExp *cnst;
    done = lightmap_done & (tobj->flags & 0x1F0);
    c_src = HSD_TEXP_TEX;
    a_src = HSD_TEXP_TEX;
    repeat = done != 0;
    texp = HSD_TExpTev(list);
    if (tobj->tev != NULL && (tobj->tev->active & 0xC0000000)) {
        MakeColorGenTExp(lightmap, tobj, &c_src, &a_src, list, repeat);
    }
    HSD_TExpOrder(texp, tobj, 0xFF);
    switch (tobj->flags & 0xF0000) {
    case 0x10000:
        HSD_TExpColorOp(texp, 0, 0, 0, 1);
        HSD_TExpColorIn(texp, 1, *c, 1, c_src, 5, a_src, 7, NULL);
        break;
    case 0x20000:
        HSD_TExpColorOp(texp, 0, 0, 0, 1);
        HSD_TExpColorIn(texp, 1, *c, 1, c_src, 1, c_src, 7, NULL);
        break;
    case 0x30000:
        cnst = HSD_TExpCnst(&tobj->blending, 6, 3, list);
        HSD_TExpColorOp(texp, 0, 0, 0, 1);
        HSD_TExpColorIn(texp, 1, *c, 1, c_src, 6, cnst, 7, NULL);
        break;
    case 0x40000:
        HSD_TExpColorOp(texp, 0, 0, 0, 1);
        HSD_TExpColorIn(texp, 7, NULL, 1, *c, 1, c_src, 7, NULL);
        break;
    case 0x50000:
        HSD_TExpColorOp(texp, 0, 0, 0, 1);
        HSD_TExpColorIn(texp, 7, NULL, 7, NULL, 7, NULL, 1, c_src);
        break;
    case 0x60000:
    case 0:
        HSD_TExpColorOp(texp, 0, 0, 0, 1);
        HSD_TExpColorIn(texp, 7, NULL, 7, NULL, 7, NULL, 1, *c);
        break;
    case 0x70000:
        HSD_TExpColorOp(texp, 0, 0, 0, 1);
        HSD_TExpColorIn(texp, 1, c_src, 7, NULL, 7, NULL, 1, *c);
        break;
    case 0x80000:
        HSD_TExpColorOp(texp, 1, 0, 0, 1);
        HSD_TExpColorIn(texp, 1, c_src, 7, NULL, 7, NULL, 1, *c);
        break;
    default:
        __assert(&lbl_801FF048, 0x567, &lbl_801FF060);
        break;
    }
    *c = texp;
    if (repeat == 0) {
        switch (tobj->flags & 0xF00000) {
        case 0x100000:
            HSD_TExpAlphaOp(texp, 0, 0, 0, 1);
            HSD_TExpAlphaIn(texp, 5, *a, 5, a_src, 5, a_src, 7, NULL);
            break;
        case 0x200000:
            cnst = HSD_TExpCnst(&tobj->blending, 6, 3, list);
            HSD_TExpAlphaOp(texp, 0, 0, 0, 1);
            HSD_TExpAlphaIn(texp, 5, *a, 5, a_src, 6, cnst, 7, NULL);
            break;
        case 0x300000:
            HSD_TExpAlphaOp(texp, 0, 0, 0, 1);
            HSD_TExpAlphaIn(texp, 7, NULL, 5, *a, 5, a_src, 7, NULL);
            break;
        case 0x400000:
            HSD_TExpAlphaOp(texp, 0, 0, 0, 1);
            HSD_TExpAlphaIn(texp, 7, NULL, 7, NULL, 7, NULL, 5, a_src);
            break;
        case 0x500000:
        case 0:
            HSD_TExpAlphaOp(texp, 0, 0, 0, 1);
            HSD_TExpAlphaIn(texp, 7, NULL, 7, NULL, 7, NULL, 5, *a);
            break;
        case 0x600000:
            HSD_TExpAlphaOp(texp, 0, 0, 0, 1);
            HSD_TExpAlphaIn(texp, 5, a_src, 7, NULL, 7, NULL, 5, *a);
            break;
        case 0x700000:
            HSD_TExpAlphaOp(texp, 1, 0, 0, 1);
            HSD_TExpAlphaIn(texp, 5, a_src, 7, NULL, 7, NULL, 5, *a);
            break;
        default:
            __assert(&lbl_801FF048, 0x5A1, &lbl_801FF060);
            break;
        }
        *a = texp;
    }
}

s32 HSD_TObjAssignResources(HSD_TObj *tobj_top) {
    HSD_TObj *p;
    u32 texmap = 0;
    u32 texcoord = 0;
    u32 limit = 8;
    HSD_TObj *bump = NULL;
    HSD_TObj *toon = NULL;

    if (tobj_top == NULL) {
        return 0;
    }
    for (p = tobj_top; p != NULL; p = p->next) {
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
    for (p = tobj_top; p != NULL; p = p->next) {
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
    for (p = tobj_top; p != NULL; p = p->next) {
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

static inline s32 tlutcmp(HSD_Tlut *a, HSD_Tlut *b) {
    s32 result = 1;
    if (a->n_entries == b->n_entries) {
        result = 0;
    }
    return result;
}

void HSD_TObjSetup(HSD_TObj *tobj) {
    GXTlutObj tlutobj;
    GXTexObj texobj;
    HSD_Tlut *list[8];
    s32 count = 0;
    s32 small_no = 0;
    s32 large_no = 0x10;
    char *base = ((char *)&hsdTObj);
    s32 n;

    tobjCurrentList = tobj;
    if (tobj == NULL) return;
    n = HSD_TObjAssignResources(tobj);
    if (n > 0) {
        HSD_StateRegisterTexGen(HSD_Index2TexCoord(n - 1));
    }
    for (; tobj != NULL; tobj = tobj->next) {
        HSD_ImageDesc *image = tobj->imagedesc;
        HSD_TexLODDesc *lod;
        s32 min_filt;

        if (tobj->id == 0xFF) continue;
        TObjSetupMtx(tobj);
        if (image == NULL) __assert(&lbl_801FF048, 0x635, base + 0x2A8);
        if (image->img_ptr == NULL) __assert(&lbl_801FF048, 0x636, base + 0x2B4);
        lod = tobj->lod ? tobj->lod : (HSD_TexLODDesc *)(base + 0x298);
        min_filt = lod->minFilt;
        switch (image->format) {
        case 8: case 9: case 10: {
            HSD_Tlut *tlut;
            s32 i;

            if (tobj->tlut_no != 0xFF) tlut = tobj->tluttbl[tobj->tlut_no];
            else tlut = tobj->tlut;
            if (tlut == NULL) __assert(&lbl_801FF048, 0x646, &lbl_801FF064);
            for (i = 0; i < count; i++) {
                if (!tlutcmp(list[i], tlut)) break;
            }
            if (i < count) {
                tlut->tlut_name = list[i]->tlut_name;
            } else if (count < 8) {
                if (tlut->n_entries >= 0x100) tlut->tlut_name = large_no++;
                else tlut->tlut_name = small_no++;
                GXInitTlutObj(&tlutobj, tlut->lut, tlut->fmt, tlut->n_entries);
                GXLoadTlut(&tlutobj, tlut->tlut_name);
                list[count++] = tlut;
            } else {
                tlut->tlut_name = 0;
            }
            GXInitTexObjCI(&texobj, image->img_ptr, image->width, image->height, image->format, tobj->wrap_s, tobj->wrap_t, image->mipmap ? GX_TRUE : GX_FALSE, tlut->tlut_name);
            if (min_filt == 5) min_filt = 3;
            break;
        }
        case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 0xE:
            GXInitTexObj(&texobj, image->img_ptr, image->width, image->height, image->format, tobj->wrap_s, tobj->wrap_t, image->mipmap ? GX_TRUE : GX_FALSE);
            break;
        default:
            __assert(&lbl_801FF048, 0x682, &lbl_801FF060);
            break;
        }
        if (image->mipmap == 0) min_filt &= 1;
        GXInitTexObjLOD(&texobj, min_filt, tobj->magFilt, image->minLOD, image->maxLOD, lod->LODBias, lod->bias_clamp, lod->edgeLODEnable, lod->max_anisotropy);
        GXLoadTexObj(&texobj, tobj->id);
    }
}

s32 HSD_TGTex2Index(u32 arg0) {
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
    extern char lbl_801A580C[];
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
    extern M2C_UNK lbl_801FF06C;
    extern char lbl_801A58AC[];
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

void HSD_TObjRemoveAll(HSD_TObj *tobj) {
    HSD_TObj *next;
    while (tobj != NULL) {
        next = tobj->next;
        hsdDelete(tobj);
        tobj = next;
    }
}

HSD_TObj *HSD_TObjAlloc(void) {
    extern char lbl_801FF070;
    HSD_TObj *tobj = hsdNew(tobjDefaultClass != NULL ? tobjDefaultClass : HSD_CLASS_INFO(&hsdTObj));
    if (tobj == NULL) {
        __assert(&lbl_801FF048, 0x803, &lbl_801FF070);
    }
    return tobj;
}

void HSD_TObjFree(HSD_TObj *tobj) {
    if (tobj != NULL) {
        HSD_CLASS_INFO(HSD_TOBJ_METHOD(tobj))->destroy(tobj);
    }
}

HSD_Tlut *HSD_TlutAlloc(void) {
    HSD_Tlut *tlut = hsdAllocMemPiece(sizeof(HSD_Tlut));
    if (tlut == NULL) {
        __assert(&lbl_801FF048, 0x820, &lbl_801FF064);
    }
    memset(tlut, 0, sizeof(HSD_Tlut));
    return tlut;
}

void HSD_TlutRemove(HSD_Tlut *tlut) {
    if (tlut != NULL) {
        hsdFreeMemPiece(tlut, sizeof(HSD_Tlut));
    }
}

HSD_TObjTev *HSD_TObjTevAlloc(void) {
    extern char lbl_801FF074;
    HSD_TObjTev *tev = hsdAllocMemPiece(sizeof(HSD_TObjTev));
    if (tev == NULL) {
        __assert(&lbl_801FF048, 0x84B, &lbl_801FF074);
    }
    memset(tev, 0, sizeof(HSD_TObjTev));
    return tev;
}

HSD_ImageDesc *HSD_ImageDescAlloc(void) {
    extern char lbl_801FF078;
    HSD_ImageDesc *desc = hsdAllocMemPiece(sizeof(HSD_ImageDesc));
    if (desc == NULL) {
        __assert(&lbl_801FF048, 0x876, &lbl_801FF078);
    }
    memset(desc, 0, sizeof(HSD_ImageDesc));
    return desc;
}

void HSD_ImageDescFree(HSD_ImageDesc *desc) {
    hsdFreeMemPiece(desc, sizeof(HSD_ImageDesc));
}

void TObjRelease(void *self) {
    HSD_TObj *tobj = self;
    int i;
    HSD_AObjRemove(tobj->aobj);
    if (tobj->tlut != NULL) {
        hsdFreeMemPiece(tobj->tlut, sizeof(HSD_Tlut));
    }
    if (tobj->tev != NULL) {
        hsdFreeMemPiece(tobj->tev, sizeof(HSD_TObjTev));
    }
    if (tobj->tluttbl != NULL) {
        for (i = 0; tobj->tluttbl[i] != NULL; i++) {
            HSD_TlutRemove(tobj->tluttbl[i]);
        }
        HSD_Free(tobj->tluttbl);
    }
    HSD_PARENT_INFO(&hsdTObj)->release(self);
}

void TObjAmnesia(HSD_ClassInfo *info) {
    if (info == tobjDefaultClass) {
        tobjDefaultClass = NULL;
    }
    if (info == HSD_CLASS_INFO(&hsdTObj)) {
        tobjCurrentList = NULL;
    }
    HSD_PARENT_INFO(&hsdTObj)->amnesia(info);
}

void TObjInfoInit(void) {
    hsdInitClassInfo(&hsdTObj, &hsdObj, (char *) &hsdTObj + 0x4A8, (char *) &hsdTObj + 0x4C0, sizeof(HSD_TObjInfo), sizeof(HSD_TObj));
    HSD_CLASS_INFO(&hsdTObj)->release = TObjRelease;
    HSD_CLASS_INFO(&hsdTObj)->amnesia = TObjAmnesia;
    hsdTObj.load = TObjLoad;
    hsdTObj.make_texp = TObjMakeTExp;
    hsdTObj.make_mtx = MakeTextureMtx;
    hsdTObj.update = TObjUpdateFunc;
}
