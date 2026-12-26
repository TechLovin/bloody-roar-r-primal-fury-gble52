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

typedef struct FxCam {
    s32 unk0;
    HSD_GObj *gobj;
} FxCam;

static FxCam *fxCam;
s32 fxTaskPool;
s32 fxTrailTaskPool;
s32 fxTrailMultiTaskPool;
s32 fxTrailClawTaskPool;
s32 fxTrailGlowTaskPool;
s32 fxTrailBoltTaskPool;
s32 fxSparkTaskPool;
s32 fxBoltTaskPool;
s32 fxBoltEntryPool;
s32 fxBoltPool;
s32 **fxSparkPool;
s32 **fxScriptPool;
s32 **fxModelPool;
s32 fxOpModelPool;
s32 **fxAnimPool;
s32 parFollowPool;
s32 **fxHitPool;

s32 poolCreate(s32 arg0, s32 arg1);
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
    b = (FxCam *) heapAlloc((Blk **) mainHeap, sizeof(FxCam));
    memset(b, 0, sizeof(FxCam));
    b->gobj = a;
    GObj_InitUserData(a, 0x14, fxCamFree, b);
    fxCam = b;
}

void fxCamGXProc(HSD_GObj *gobj, u32 unused1) {
    HSD_CObj *temp_r31;
    s32 pad[2];

    temp_r31 = gobj->hsd_obj;
    HSD_StateInvalidate(-1);
    if (HSD_CObjSetCurrent(temp_r31) != 0) {
        gobjRunGXLinks(gobj, 7);
        HSD_CObjEndCurrent();
    }
}

void fxCamFree(void *data) {
    heapFree((Blk **) mainHeap, (Blk *) data);
}

void fxPoolInit(void) {
    s32 poolCreate(M2C_UNK, M2C_UNK);
    fxTaskPool = taskPoolCreate(0x3C, 0x70);
    fxTrailTaskPool = taskPoolCreate(0x18, sizeof(FxTrail));
    fxTrailMultiTaskPool = taskPoolCreate(0x10, sizeof(FxTrailMulti));
    fxTrailClawTaskPool = taskPoolCreate(0x10, sizeof(FxTrailClaw));
    fxTrailGlowTaskPool = taskPoolCreate(0x10, sizeof(FxTrailGlow));
    fxTrailBoltTaskPool = taskPoolCreate(0x18, sizeof(FxTrailBolt));
    fxSparkTaskPool = taskPoolCreate(0x18, 0x70);
    fxBoltTaskPool = taskPoolCreate(0x28, 0x90);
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
    heapFree((Blk **) mainHeap, (Blk *) fxTaskPool);
    heapFree((Blk **) mainHeap, (Blk *) fxTrailTaskPool);
    heapFree((Blk **) mainHeap, (Blk *) fxTrailMultiTaskPool);
    heapFree((Blk **) mainHeap, (Blk *) fxTrailClawTaskPool);
    heapFree((Blk **) mainHeap, (Blk *) fxTrailGlowTaskPool);
    heapFree((Blk **) mainHeap, (Blk *) fxTrailBoltTaskPool);
    heapFree((Blk **) mainHeap, (Blk *) fxSparkTaskPool);
    heapFree((Blk **) mainHeap, (Blk *) fxBoltTaskPool);
    heapFree((Blk **) mainHeap, (Blk *) fxBoltEntryPool);
    heapFree((Blk **) mainHeap, (Blk *) fxBoltPool);
    heapFree((Blk **) mainHeap, (Blk *) fxSparkPool);
    heapFree((Blk **) mainHeap, (Blk *) fxScriptPool);
    heapFree((Blk **) mainHeap, (Blk *) fxModelPool);
    heapFree((Blk **) mainHeap, (Blk *) fxOpModelPool);
    heapFree((Blk **) mainHeap, (Blk *) fxAnimPool);
    heapFree((Blk **) mainHeap, (Blk *) parFollowPool);
    heapFree((Blk **) mainHeap, (Blk *) fxHitPool);
}

void fn_800C9E48(void *unused0) {

}

void fxTexInitObj(void *arg0, S9E4C *arg1, s32 arg2, s32 arg3) {
    char sp20[16];
    u32 type = arg1->type;

    switch (type) {
    case 8:
    case 9: {
        s32 *p = &arg1->items[arg1->count];
        type = (type == 8) ? 0x10 : 0x100;
        GXInitTlutObj((GXTlutObj *) sp20, (void *) p[arg3], arg1->tlutFormat, (u16)type);
        GXLoadTlut((GXTlutObj *) sp20, 0);
        GXInitTexObjCI(arg0, (void *) arg1->items[arg2], (u16)arg1->unkC, (u16)arg1->unk10, arg1->type, 0, 0, 0, 0);
        break;
    }
    case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 14:
        GXInitTexObj(arg0, (void *) arg1->items[arg2], (u16)arg1->unkC, (u16)arg1->unk10, arg1->type, 0, 0, 0);
        break;
    default:
        __assert("eft_main.c", 0x140, "0");
        break;
    }
}

void fxTexLoad(S9E4C *arg0, s32 arg1, s32 arg2, s32 arg3) {
    char sp40[16];
    char sp20[32];
    u32 type = arg0->type;

    switch (type) {
    case 8:
    case 9: {
        s32 *p = &arg0->items[arg0->count];
        type = (type == 8) ? 0x10 : 0x100;
        GXInitTlutObj((GXTlutObj *) sp40, (void *) p[arg2], arg0->tlutFormat, (u16)type);
        GXLoadTlut((GXTlutObj *) sp40, 0);
        GXInitTexObjCI((GXTexObj *) sp20, (void *) arg0->items[arg1], (u16)arg0->unkC, (u16)arg0->unk10, arg0->type, 0, 0, 0, 0);
        break;
    }
    case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 14:
        GXInitTexObj((GXTexObj *) sp20, (void *) arg0->items[arg1], (u16)arg0->unkC, (u16)arg0->unk10, arg0->type, 0, 0, 0);
        break;
    default:
        __assert("eft_main.c", 0x16C, "0");
        break;
    }
    GXLoadTexObj((GXTexObj *) sp20, arg3);
}

void fxProject(char *a, HSD_CObj *cobj, f32 *c) {
    extern void GXProject(void *, void *, void *, void *, void *, void *, f32, f32, f32); /* used differently here than in its header */
    char sp94[0x30];
    char sp54[0x40];
    char sp34[0x20];
    char sp14[0x20];
    HSD_CObjGetViewingMtx(cobj, (MtxPtr) sp94);
    fxPackProjection((f32 *)sp34, (f32 *)sp54, fxMakeProjection(cobj, (Mtx44Ptr) sp54));
    fxPackViewport((f32 *) sp14, cobj);
    GXProject(sp94, sp34, sp14, a, a + 4, a + 8, c[0], c[1], c[2]);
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

s32 fxTestDepth(HSD_CObj *cobj, f32 *c, u32 arg2) {
    extern void GXPeekZ(u32, u32, u32 *); /* used differently here than in its header */
    extern void GXProject(void *, void *, void *, void *, void *, void *, f32, f32, f32); /* used differently here than in its header */
    char spB8[0x20];
    f32 sp98[8];
    char sp68[0x30];
    char sp28[0x40];
    f32 o[3];
    u32 sp18[2];
    s32 n;
    f32 t;
    s32 a, b, m;
    HSD_CObjGetViewingMtx(cobj, (MtxPtr) sp68);
    switch (cobj->projection_type) {
    case 1:
        n = 0;
        C_MTXPerspective((Mtx44Ptr) sp28, cobj->projection_param.perspective.fov, cobj->projection_param.perspective.aspect, cobj->near, cobj->far);
        break;
    case 2:
        n = 0;
        C_MTXFrustum((Mtx44Ptr) sp28, cobj->projection_param.frustum.top, cobj->projection_param.frustum.bottom, cobj->projection_param.frustum.left, cobj->projection_param.frustum.right, cobj->near, cobj->far);
        break;
    case 3:
        n = 1;
        C_MTXOrtho((Mtx44Ptr) sp28, cobj->projection_param.ortho.top, cobj->projection_param.ortho.bottom, cobj->projection_param.ortho.left, cobj->projection_param.ortho.right, cobj->near, cobj->far);
        break;
    }
    fxPackProjection((f32 *)spB8, (f32 *)sp28, n);
    sp98[0] = cobj->viewport.left;
    sp98[1] = cobj->viewport.top;
    sp98[2] = cobj->viewport.right;
    sp98[3] = cobj->viewport.bottom;
    sp98[4] = 0.0f;
    sp98[5] = 1.0f;
    GXProject(sp68, spB8, sp98, &o[0], &o[1], &o[2], c[0], c[1], c[2]);
    if (o[0] < cobj->viewport.left || o[0] > cobj->viewport.right) {
        return 1;
    }
    if (o[1] < cobj->viewport.top || o[1] > cobj->viewport.bottom) {
        return 1;
    }
    GXPeekZ((s32)o[0], (s32)o[1], &sp18[1]);
    t = 16777215.0f * o[2];
    a = __cvt_fp2unsigned(t);
    if (sp18[1] < __cvt_fp2unsigned(t)) {
        b = sp18[1] - a;
        m = b >> 31;
        if ((u32)((m ^ b) - m) > arg2) {
            return 1;
        }
    }
    return 0;
}
