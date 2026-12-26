/* 0x80157C30-0x801588A4. File name from an assert. */
#include "common.h"
#include "sysdolphin/baselib/cobj.h"
#include "sysdolphin/baselib/debug.h"
#include "sysdolphin/baselib/jobj.h"
#include "sysdolphin/baselib/list.h"
#include "sysdolphin/baselib/lobj.h"
#include "sysdolphin/baselib/memory.h"
#include "sysdolphin/baselib/mobj.h"
#include "sysdolphin/baselib/objalloc.h"
#include "sysdolphin/baselib/perf.h"
#include "sysdolphin/baselib/pobj.h"
#include "sysdolphin/baselib/shadow.h"
#include "sysdolphin/baselib/state.h"
#include "sysdolphin/baselib/tev.h"
#include "sysdolphin/baselib/tobj.h"
#include "dolphin/gx.h"
#include "dolphin/mtx.h"
#include "string.h"

static HSD_ObjAllocData shadowAllocData;

HSD_ObjAllocData *HSD_ShadowGetAllocData(void) {
    return &shadowAllocData;
}

void HSD_ShadowInitAllocData(void) {
    HSD_ObjAllocInit(&shadowAllocData, sizeof(HSD_Shadow), 4);
}

static inline HSD_TObj *shadowTObjAlloc(void) {
    HSD_TObj *tobj = HSD_TObjAlloc();
    tobj->src = GX_TG_POS;
    tobj->wrap_s = GX_CLAMP;
    tobj->wrap_t = GX_CLAMP;
    tobj->flags = 0x540103;
    tobj->imagedesc = HSD_ImageDescAlloc();
    return tobj;
}

HSD_Shadow *HSD_ShadowAlloc(void) {
    HSD_Shadow *shadow = HSD_ObjAlloc(&shadowAllocData);
    memset(shadow, 0, sizeof(HSD_Shadow));
    shadow->camera = HSD_CObjAlloc();
    shadow->texture = shadowTObjAlloc();
    shadow->scaleS = 0.5f;
    shadow->scaleT = -0.5f;
    shadow->transS = 0.5f;
    shadow->transT = 0.5f;
    shadow->intensity = 0;
    shadow->texture->imagedesc->format = GX_TF_I4;
    shadow->texture->imagedesc->width = 256;
    shadow->texture->imagedesc->height = 256;
    HSD_CObjSetViewportfx4(shadow->camera, 0.0f, 256.0f, 0.0f, 256.0f);
    HSD_CObjSetScissorx4(shadow->camera, 0, 256, 0, 256);
    return shadow;
}

static inline void HSD_CObjUnref(HSD_CObj *cobj) {
    if (cobj != NULL) {
        if (ref_DEC(cobj)) {
            hsdDelete(cobj);
        }
    }
}

static inline void shadowTObjRemove(HSD_TObj *tobj) {
    HSD_ImageDescFree(tobj->imagedesc);
    HSD_TObjFree(tobj);
}

void HSD_ShadowRemove(HSD_Shadow *shadow) {
    if (shadow != NULL) {
        HSD_CObjUnref(shadow->camera);
        HSD_ShadowDeleteObject(shadow, NULL);
        if (shadow->active) {
            HSD_MObjDeleteShadowTexture(shadow->texture);
        }
        if (shadow->texture->imagedesc->img_ptr != NULL) {
            HSD_Free(shadow->texture->imagedesc->img_ptr);
        }
        shadowTObjRemove(shadow->texture);
        HSD_ObjFree(&shadowAllocData, shadow);
    }
}

void HSD_ShadowInit(HSD_Shadow *shadow) {
    HSD_ImageDesc *idesc;
    HSD_ASSERT("shadow.c", 0xF5, shadow);
    idesc = shadow->texture->imagedesc;
    GXSetTexCopySrc(0, 0, idesc->width, idesc->height);
    GXSetTexCopyDst(idesc->width, idesc->height, GX_CTF_R4, GX_FALSE);
}

void HSD_ShadowSetSize(HSD_Shadow *shadow, u16 width, u16 height) {
    HSD_ImageDesc *idesc;
    u32 size;
    HSD_ASSERT("shadow.c", 0x115, shadow);
    HSD_ASSERT("shadow.c", 0x116, width > 0);
    HSD_ASSERT("shadow.c", 0x117, height > 0);
    idesc = shadow->texture->imagedesc;
    if (idesc->img_ptr == NULL || idesc->width != width || idesc->height != height) {
        if (idesc->img_ptr != NULL) {
            HSD_Free(idesc->img_ptr);
        }
        size = GXGetTexBufferSize(width, height, GX_TF_I4, GX_FALSE, 0);
        HSD_ASSERT("shadow.c", 0x122, size > 0);
        idesc->img_ptr = (void *) HSD_MemAlloc(size);
        idesc->width = width;
        idesc->height = height;
        HSD_CObjSetViewportfx4(shadow->camera, 0.0f, width, 0.0f, height);
        HSD_CObjSetScissorx4(shadow->camera, 0, width, 0, height);
    }
}

void drawBackgroundRect(HSD_Shadow *shadow) {
    extern Mtx lbl_801A6CF0; /* identity */
    HSD_CObj *cobj = shadow->camera;
    f32 top, bottom, left, right, z;
    GXLoadPosMtxImm(lbl_801A6CF0, GX_PNMTX0);
    perfStat.nb_mtx_load++;
    GXSetCurrentMtx(0);
    HSD_ClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    HSD_StateSetCullMode(2);
    top = HSD_CObjGetTop(cobj);
    bottom = HSD_CObjGetBottom(cobj);
    left = HSD_CObjGetLeft(cobj);
    right = HSD_CObjGetRight(cobj);
    z = HSD_CObjGetNear(cobj);
    top *= 1.2f;
    bottom *= 1.2f;
    left *= 1.2f;
    right *= 1.2f;
    z *= -1.1f;
    GXBegin(0x80, 0, 4);
    GXPosition3f32(left, top, z);
    GXPosition3f32(right, top, z);
    GXPosition3f32(right, bottom, z);
    GXPosition3f32(left, bottom, z);
}

static HSD_Chan shadow_chan = {
    NULL, 4, 0, { 0, 0, 0, 0 }, { 0, 0, 0, 0xFF }, 0, 0, 0, 0, 2, 2, NULL,
};

static HSD_TevDesc shadow_tev = {
    NULL, 1, 0, 0xFF, 0xFF, 4,
    0, 15, 15, 15, 10, 0, 0, 1, 0,
    0, 7, 7, 7, 5, 0, 0, 1, 0,
    0, 0, 0, 0, 0,
};

static HSD_PEDesc shadow_pe = { 9, 0, 0, 0, 0, 4, 5, 15, 7, 7, 0, 7 };

void HSD_ShadowStartRender(HSD_Shadow *shadow) {
    HSD_CObj *cobj;
    HSD_ImageDesc *idesc;
    HSD_SList *list;
    HSD_ASSERT("shadow.c", 0x167, shadow);
    HSD_ASSERT("shadow.c", 0x168, shadow->camera);
    HSD_ASSERT("shadow.c", 0x169, shadow->texture);
    HSD_ASSERT("shadow.c", 0x16A, shadow->texture->imagedesc);
    cobj = shadow->camera;
    idesc = shadow->texture->imagedesc;
    if (shadow->objects != NULL) {
        HSD_CObjSetCurrent(cobj);
        HSD_StateInitTev();
        HSD_SetupTevStageAll(&shadow_tev);
        HSD_StateSetNumTexGens();
        HSD_SetupPEMode(0, &shadow_pe);
        shadow_chan.mat_color.r = 0xFF;
        shadow_chan.mat_color.g = 0xFF;
        shadow_chan.mat_color.b = 0xFF;
        HSD_SetupChannelAll(&shadow_chan);
        GXSetScissor(0, 0, idesc->width, idesc->height);
        drawBackgroundRect(shadow);
        shadow_chan.mat_color.r = shadow->intensity;
        shadow_chan.mat_color.g = shadow->intensity;
        shadow_chan.mat_color.b = shadow->intensity;
        HSD_SetupChannelAll(&shadow_chan);
        GXSetScissor(2, 2, idesc->width - 4, idesc->height - 4);
        for (list = shadow->objects; list != NULL; list = list->next) {
            HSD_JObjDispAll(list->data, NULL, 5, 0x4000000);
        }
        HSD_CObjEndCurrent();
    }
}

void HSD_ShadowEndRender(HSD_Shadow *shadow) {
    HSD_ImageDesc *idesc;
    HSD_ASSERT("shadow.c", 0x1F5, shadow);
    idesc = shadow->texture->imagedesc;
    if (idesc->img_ptr == NULL) {
        HSD_ShadowSetSize(shadow, idesc->width, idesc->height);
    }
    GXCopyTex(idesc->img_ptr, GX_TRUE);
    GXPixModeSync();
    GXInvalidateTexAll();
    makeMatrix(shadow);
}

void shadowSetupCamera(HSD_Shadow *shadow, HSD_LObj *lobj, f32 distance) {
    Vec eye;
    Vec interest;
    Vec dir;

    HSD_ASSERT("shadow.c", 0x219, shadow);
    HSD_ASSERT("shadow.c", 0x21A, lobj);
    switch (lobj->flags & 3) {
    case 1:
        HSD_ASSERT("shadow.c", 0x21E, distance > 0.0F);
        HSD_CObjGetInterest(shadow->camera, &interest);
        HSD_LObjGetPosition(lobj, &dir);
        PSVECScale(&dir, &dir, distance / PSVECMag(&dir));
        PSVECAdd(&interest, &dir, &eye);
        HSD_CObjSetEyePosition(shadow->camera, &eye);
        break;
    case 2:
    case 3:
        HSD_LObjGetPosition(lobj, &eye);
        HSD_CObjSetEyePosition(shadow->camera, &eye);
        break;
    default:
        HSD_ASSERT("shadow.c", 0x22E, 0);
        break;
    }
}

void HSD_ShadowSetActive(HSD_Shadow *shadow, s32 active) {
    HSD_ASSERT("shadow.c", 0x244, shadow);
    if ((shadow->active && active) || (!shadow->active && !active)) {
        return;
    }
    shadow->active = active;
    if (active) {
        HSD_ImageDesc *idesc = shadow->texture->imagedesc;
        if (idesc->img_ptr == NULL) {
            HSD_ShadowSetSize(shadow, idesc->width, idesc->height);
        }
        HSD_MObjAddShadowTexture(shadow->texture);
    } else {
        HSD_MObjDeleteShadowTexture(shadow->texture);
    }
}

/* object.h inline */
static inline void ref_INC(void *o) {
    if (o != NULL) {
        HSD_OBJ(o)->ref_count++;
        HSD_ASSERT("object.h", 0x5D, HSD_OBJ(o)->ref_count != HSD_OBJ_NOREF);
    }
}

void HSD_ShadowAddObject(HSD_Shadow *shadow, HSD_JObj *jobj) {
    HSD_SList *list;
    if (shadow == NULL || jobj == NULL) {
        return;
    }
    for (list = shadow->objects; list != NULL; list = list->next) {
        if (list->data == jobj) {
            return;
        }
    }
    shadow->objects = HSD_SListAllocAndPrepend(shadow->objects, jobj);
    ref_INC(jobj);
}

void HSD_ShadowDeleteObject(HSD_Shadow *shadow, HSD_JObj *jobj) {
    HSD_SList **list;
    if (shadow != NULL) {
        if (jobj != NULL) {
            list = &shadow->objects;
            while (*list != NULL) {
                if ((*list)->data == jobj) {
                    HSD_JObjUnref(jobj);
                    *list = HSD_SListRemove(*list);
                    return;
                }
                list = &(*list)->next;
            }
        } else {
            while (shadow->objects != NULL) {
                HSD_JObjUnref(shadow->objects->data);
                shadow->objects = HSD_SListRemove(shadow->objects);
            }
        }
    }
}

/* The next three are not in the game, but their assert strings are; GUESS: names and code */
void HSD_ShadowSetScale(HSD_Shadow *shadow, f32 scale) {
    HSD_ASSERT("shadow.c", 0, scale > 0.0F);
    shadow->scaleS = shadow->scaleT = scale;
}

void HSD_ViewingRectAddSphere(HSD_ViewingRect *rect, Vec *position, f32 radius) {
    HSD_ASSERT("shadow.c", 0, position);
    HSD_ASSERT("shadow.c", 0, radius > 0.0F);
}

static f32 viewingRectSolve(f32 a) {
    HSD_ASSERT("shadow.c", 0, a > 0.0F);
    return a;
}

void makeMatrix(HSD_Shadow *shadow) {
    Mtx mtx;
    HSD_CObj *cobj = shadow->camera;
    f32 pad[1];
    pad[0] = 0;
    switch (HSD_CObjGetProjectionType(cobj)) {
    case PROJ_PERSPECTIVE:
        cobj = shadow->camera;
        C_MTXLightPerspective(mtx, cobj->projection_param.perspective.fov, cobj->projection_param.perspective.aspect, shadow->scaleS, shadow->scaleT, shadow->transS, shadow->transT);
        break;
    case PROJ_FRUSTUM:
        cobj = shadow->camera;
        C_MTXLightFrustum(mtx, cobj->projection_param.frustum.top, cobj->projection_param.frustum.bottom, cobj->projection_param.frustum.left, cobj->projection_param.frustum.right, cobj->near, shadow->scaleS, shadow->scaleT, shadow->transS, shadow->transT);
        break;
    case PROJ_ORTHO:
        cobj = shadow->camera;
        C_MTXLightOrtho(mtx, cobj->projection_param.ortho.top, cobj->projection_param.ortho.bottom, cobj->projection_param.ortho.left, cobj->projection_param.ortho.right, shadow->scaleS, shadow->scaleT, shadow->transS, shadow->transT);
        break;
    default:
        HSD_ASSERT("shadow.c", 0x2BA, 0);
        break;
    }
    PSMTXConcat(mtx, shadow->camera->view_mtx, shadow->texture->mtx);
}

void HSD_ViewingRectInit(HSD_ViewingRect *rect, Vec *position, Vec *interest, Vec *up, s32 perspective) {
    Vec dir;

    HSD_ASSERT("shadow.c", 0x31B, rect);
    rect->position = *position;
    PSVECSubtract(interest, position, &rect->look_vec);
    PSVECNormalize(&rect->look_vec, &rect->look);
    PSVECNormalize(up, &dir);
    PSVECCrossProduct(&rect->look, &dir, &rect->right);
    PSVECCrossProduct(&rect->right, &rect->look, &rect->up);
    rect->distance = PSVECMag(&rect->look_vec);
    rect->top = rect->right_max = -3.4028235e38f;
    rect->bottom = rect->left = 3.4028235e38f;
    rect->perspective = perspective;
}
