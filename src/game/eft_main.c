/* 0x800C9A70-0x800CA500. Original file name, from an assert; boundaries from constant pools. */
#include "common.h"
#include "auto/text_80006680.h"
#include "auto/text_80007778.h"
#include "auto/text_800DB7BC.h"
#include "game/eft_main.h"
#include "auto/text_8000A300.h"
#include "string.h"
#include "game/saho_par.h"
#include "sysdolphin/baselib/gobjplink.h"
#include "sysdolphin/baselib/state.h"
#include "sysdolphin/baselib/gobjuserdata.h"
#include "sysdolphin/baselib/gobjobject.h"
#include "sysdolphin/baselib/gobjgxlink.h"
#include "sysdolphin/baselib/gobj.h"
#include "sysdolphin/baselib/cobj.h"
#include "sysdolphin/baselib/debug.h"
#include "dolphin/dtk.h"
#include "dolphin/gx.h"
#include "dolphin/mtx.h"
#include "dolphin/gx/GXTransform.h"

typedef struct FxCam {
    /* 0x0 */ s32 unk0;
    /* 0x4 */ HSD_GObj *gobj;
} FxCam;

static FxCam *fxCam;
void **fxTaskPool;
void **fxTrailTaskPool;
void **fxTrailMultiTaskPool;
void **fxTrailClawTaskPool;
void **fxTrailGlowTaskPool;
void **fxTrailBoltTaskPool;
void **fxSparkTaskPool;
void **fxBoltTaskPool;
s32 fxBoltEntryPool;
s32 fxBoltPool;
s32 **fxSparkPool;
s32 **fxScriptPool;
s32 **fxModelPool;
s32 fxOpModelPool;
s32 **fxAnimPool;
s32 parFollowPool;
s32 **fxHitPool;

s32 poolCreate(s32 count, s32 blockSize);
void fxInit(void) {
    fxPoolInit();
    parInit(0x4B0, 0x78, 0x78);
    fxCamCreate();
}

void fxExit(void) {
    HSD_GObjFree(fxCam->gobj);
    parExit();
    fxPoolFree();
}

static HSD_WObjDesc fxCamEye = {NULL, {0.0f, 0.0f, 1.0f}, NULL};
static HSD_WObjDesc fxCamInterest = {NULL, {0.0f, 0.0f, 0.0f}, NULL};
static HSD_CObjOrthoDesc fxCamDesc = {
    NULL, 0, PROJ_ORTHO, {0, 640, 0, 480}, {0, 640, 0, 480}, &fxCamEye, &fxCamInterest, 0.0f, NULL, 0.0f, 32768.0f,
    0.0f, 480.0f, 0.0f, 640.0f,
};

void fxCamCreate(void) {
    HSD_GObj *a;
    FxCam *b;
    HSD_CObj *n;
    a = GObj_Create(0xA06E, 0xA, 0);
    n = HSD_CObjLoadDesc((HSD_CObjDesc *) &fxCamDesc);
    gobjSetObj(a, gobjKindCObj, n);
    GObj_SetupGXLinkMax(a, fxCamGXProc, 0xE);
    a->gxlink_prios = 0x100000000000;
    b = (FxCam *) heapAlloc(&mainHeap, sizeof(FxCam));
    memset(b, 0, sizeof(FxCam));
    b->gobj = a;
    GObj_InitUserData(a, 0x14, fxCamFree, b);
    fxCam = b;
}

void fxCamGXProc(HSD_GObj *gobj, u32 unused1) {
    HSD_CObj *cobj;

    cobj = HSD_GObjGetHSDObj(gobj);
    HSD_StateInvalidate(-1);
    if (HSD_CObjSetCurrent(cobj) != 0) {
        gobjRunGXLinks(gobj, 7);
        HSD_CObjEndCurrent();
    }
}

void fxCamFree(void *data) {
    heapFree(&mainHeap, data);
}

void fxPoolInit(void) {
    fxTaskPool = (void **) taskPoolCreate(0x3C, 0x70);
    fxTrailTaskPool = (void **) taskPoolCreate(0x18, sizeof(FxTrail));
    fxTrailMultiTaskPool = (void **) taskPoolCreate(0x10, sizeof(FxTrailMulti));
    fxTrailClawTaskPool = (void **) taskPoolCreate(0x10, sizeof(FxTrailClaw));
    fxTrailGlowTaskPool = (void **) taskPoolCreate(0x10, sizeof(FxTrailGlow));
    fxTrailBoltTaskPool = (void **) taskPoolCreate(0x18, sizeof(FxTrailBolt));
    fxSparkTaskPool = (void **) taskPoolCreate(0x18, 0x70);
    fxBoltTaskPool = (void **) taskPoolCreate(0x28, 0x90);
    fxBoltEntryPool = poolCreate(0x320, 0x18);
    fxBoltPool = poolCreate(0x12C, 0x70);
    fxSparkPool = (s32 **) poolCreate(0x78, 0x44);
    fxScriptPool = (s32 **) poolCreate(0x8C, 0x70);
    fxModelPool = (s32 **) poolCreate(0x8C, 0x10);
    fxOpModelPool = poolCreate(0x78, 0xA4);
    fxAnimPool = (s32 **) poolCreate(0x190, 0x48);
    parFollowPool = poolCreate(4, 0x14);
    fxHitPool = (s32 **) poolCreate(0x20, 0x40);
}

void fxPoolFree(void) {
    heapFree(&mainHeap, fxTaskPool);
    heapFree(&mainHeap, fxTrailTaskPool);
    heapFree(&mainHeap, fxTrailMultiTaskPool);
    heapFree(&mainHeap, fxTrailClawTaskPool);
    heapFree(&mainHeap, fxTrailGlowTaskPool);
    heapFree(&mainHeap, fxTrailBoltTaskPool);
    heapFree(&mainHeap, fxSparkTaskPool);
    heapFree(&mainHeap, fxBoltTaskPool);
    heapFree(&mainHeap, (void *) fxBoltEntryPool);
    heapFree(&mainHeap, (void *) fxBoltPool);
    heapFree(&mainHeap, fxSparkPool);
    heapFree(&mainHeap, fxScriptPool);
    heapFree(&mainHeap, fxModelPool);
    heapFree(&mainHeap, (void *) fxOpModelPool);
    heapFree(&mainHeap, fxAnimPool);
    heapFree(&mainHeap, (void *) parFollowPool);
    heapFree(&mainHeap, fxHitPool);
}

void fn_800C9E48(void *unused0) {

}

void fxTexInitObj(void *obj, TxgEntry *entry, s32 image, s32 palette) {
    char tlutObj[16];
    u32 type = entry->type;

    switch (type) {
    case 8:
    case 9: {
        u32 *p = &entry->data[entry->count];
        type = (type == 8) ? 0x10 : 0x100;
        GXInitTlutObj((GXTlutObj *) tlutObj, (void *) p[palette], entry->tlutFormat, (u16)type);
        GXLoadTlut((GXTlutObj *) tlutObj, 0);
        GXInitTexObjCI(obj, (void *) entry->data[image], (u16)entry->width, (u16)entry->height, entry->type, 0, 0, 0, 0);
        break;
    }
    case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 14:
        GXInitTexObj(obj, (void *) entry->data[image], (u16)entry->width, (u16)entry->height, entry->type, 0, 0, 0);
        break;
    default:
        __assert("eft_main.c", 0x140, "0");
        break;
    }
}

void fxTexLoad(TxgEntry *entry, s32 image, s32 palette, s32 id) {
    char tlutObj[16];
    char texObj[32];
    u32 type = entry->type;

    switch (type) {
    case 8:
    case 9: {
        u32 *p = &entry->data[entry->count];
        type = (type == 8) ? 0x10 : 0x100;
        GXInitTlutObj((GXTlutObj *) tlutObj, (void *) p[palette], entry->tlutFormat, (u16)type);
        GXLoadTlut((GXTlutObj *) tlutObj, 0);
        GXInitTexObjCI((GXTexObj *) texObj, (void *) entry->data[image], (u16)entry->width, (u16)entry->height, entry->type, 0, 0, 0, 0);
        break;
    }
    case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 14:
        GXInitTexObj((GXTexObj *) texObj, (void *) entry->data[image], (u16)entry->width, (u16)entry->height, entry->type, 0, 0, 0);
        break;
    default:
        __assert("eft_main.c", 0x16C, "0");
        break;
    }
    GXLoadTexObj((GXTexObj *) texObj, id);
}

void fxProject(Vec *out, HSD_CObj *cobj, Vec *pos) {
    char viewMtx[0x30];
    char projMtx[0x40];
    char projection[0x20];
    char viewport[0x20];
    HSD_CObjGetViewingMtx(cobj, (MtxPtr) viewMtx);
    fxPackProjection((f32 *)projection, (f32 *)projMtx, fxMakeProjection(cobj, (Mtx44Ptr) projMtx));
    fxPackViewport((f32 *) viewport, cobj);
    GXProject(pos->x, pos->y, pos->z, (MtxPtr) viewMtx, (f32 *) projection, (f32 *) viewport, &out->x, &out->y, &out->z);
}

s32 fxMakeProjection(HSD_CObj *cobj, Mtx44Ptr mtx) {
    s32 r;
    switch (cobj->projection_type) {
    case 1:
        r = 0;
        C_MTXPerspective(mtx, cobj->projection_param.perspective.fov, cobj->projection_param.perspective.aspect, cobj->near, cobj->far);
        break;
    case 2:
        r = 0;
        C_MTXFrustum(mtx, cobj->projection_param.frustum.top, cobj->projection_param.frustum.bottom, cobj->projection_param.frustum.left, cobj->projection_param.frustum.right, cobj->near, cobj->far);
        break;
    case 3:
        r = 1;
        C_MTXOrtho(mtx, cobj->projection_param.ortho.top, cobj->projection_param.ortho.bottom, cobj->projection_param.ortho.left, cobj->projection_param.ortho.right, cobj->near, cobj->far);
        break;
    }
    return r;
}

void fxPackProjection(f32 *d, f32 *s, s32 n) {
    switch (n) {
    case 0:
        d[0] = 0.0f;
        d[1] = s[0];
        d[2] = s[2];
        d[3] = s[5];
        d[4] = s[6];
        d[5] = s[10];
        d[6] = s[11];
        break;
    case 1:
        d[0] = 1.0f;
        d[1] = s[0];
        d[2] = s[3];
        d[3] = s[5];
        d[4] = s[7];
        d[5] = s[10];
        d[6] = s[11];
        break;
    }
}

void fxPackViewport(f32 *vp, HSD_CObj *cobj) {
    vp[0] = cobj->viewport.left;
    vp[1] = cobj->viewport.top;
    vp[2] = cobj->viewport.right;
    vp[3] = cobj->viewport.bottom;
    vp[4] = 0.0f;
    vp[5] = 1.0f;
}

s32 fxTestDepth(HSD_CObj *cobj, f32 *c, u32 tolerance) {
    extern void GXPeekZ(u32, u32, u32 *); /* used differently here than in its header */
    char projection[0x20];
    f32 viewport[8];
    char viewMtx[0x30];
    char projMtx[0x40];
    f32 o[3];
    u32 peekedZ[2];
    s32 n;
    f32 t;
    s32 a, b, m;
    HSD_CObjGetViewingMtx(cobj, (MtxPtr) viewMtx);
    switch (cobj->projection_type) {
    case 1:
        n = 0;
        C_MTXPerspective((Mtx44Ptr) projMtx, cobj->projection_param.perspective.fov, cobj->projection_param.perspective.aspect, cobj->near, cobj->far);
        break;
    case 2:
        n = 0;
        C_MTXFrustum((Mtx44Ptr) projMtx, cobj->projection_param.frustum.top, cobj->projection_param.frustum.bottom, cobj->projection_param.frustum.left, cobj->projection_param.frustum.right, cobj->near, cobj->far);
        break;
    case 3:
        n = 1;
        C_MTXOrtho((Mtx44Ptr) projMtx, cobj->projection_param.ortho.top, cobj->projection_param.ortho.bottom, cobj->projection_param.ortho.left, cobj->projection_param.ortho.right, cobj->near, cobj->far);
        break;
    }
    fxPackProjection((f32 *)projection, (f32 *)projMtx, n);
    viewport[0] = cobj->viewport.left;
    viewport[1] = cobj->viewport.top;
    viewport[2] = cobj->viewport.right;
    viewport[3] = cobj->viewport.bottom;
    viewport[4] = 0.0f;
    viewport[5] = 1.0f;
    GXProject(c[0], c[1], c[2], (MtxPtr) viewMtx, (f32 *) projection, viewport, &o[0], &o[1], &o[2]);
    if (o[0] < cobj->viewport.left || o[0] > cobj->viewport.right) {
        return 1;
    }
    if (o[1] < cobj->viewport.top || o[1] > cobj->viewport.bottom) {
        return 1;
    }
    GXPeekZ((s32)o[0], (s32)o[1], &peekedZ[1]);
    t = 16777215.0f * o[2];
    a = __cvt_fp2unsigned(t);
    if (peekedZ[1] < __cvt_fp2unsigned(t)) {
        b = peekedZ[1] - a;
        m = b >> 31;
        if ((u32)((m ^ b) - m) > tolerance) {
            return 1;
        }
    }
    return 0;
}
