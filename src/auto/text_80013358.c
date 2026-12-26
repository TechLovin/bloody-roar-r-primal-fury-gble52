/* 0x80013358-0x80013C70. Original file name unknown; boundaries from constant pools. */
#include "common.h"
#include "auto/text_8000A300.h"
#include "auto/text_8000EBC4.h"
#include "auto/text_80010120.h"
#include "auto/text_80013358.h"
#include "auto/text_80096D34.h"
#include "sysdolphin/baselib/fog.h"
#include "sysdolphin/baselib/gobjobject.h"
#include "sysdolphin/baselib/gobjplink.h"
#include "sysdolphin/baselib/lobj.h"
#include "dolphin/gx.h"

static HSD_Fog *fogCurrent;

static inline s32 cnt80013(u32 *p) {
    s32 n = 0;
    while (*p != 0) { p++; n++; }
    return n;
}

HSD_LObj *lightCreate(void *model, s32 index, s32 unused2) {
    Asset *asset;
    SceneData *scene;
    LightSetDesc **ent;
    HSD_LightAnim **anims;
    HSD_LObj *next;
    HSD_LObj *lobj;
    HSD_LObj *p;
    LightSetDesc **lights;

    asset = ((Model *) model)->asset;
    if (asset == NULL) {
        return NULL;
    }
    scene = asset->sceneData;
    lights = scene->lights;
    if (index >= lightCountList(scene)) {
        return NULL;
    }
    ent = &lights[index];
    lobj = HSD_LObjLoadDesc((*ent)->desc);
    anims = (*ent)->anims;
    if (anims != NULL) {
        HSD_LObjAddAnimAll(lobj, *anims);
    } else {
        HSD_LObjAddAnimAll(lobj, NULL);
    }
    HSD_LObjReqAnimAll(lobj, 0.0f);
    if (!(dbgOptions.flags & DBG_LIGHT)) {
        p = lobj;
        while (p != NULL) {
            if (p == NULL) {
                next = NULL;
            } else {
                next = p->next;
            }
            if (p->flags & 3) {
                HSD_LObjSetFlags(p, 0x20);
            }
            p = next;
        }
    }
    return lobj;
}

HSD_LObj *lightLoad(void *file, s32 index, s32 flags) {
    Asset *asset;
    SceneData *scene;
    LightSetDesc **ent;
    HSD_LightAnim **anims;
    HSD_LObj *next;
    HSD_LObj *lobj;
    HSD_LObj *p;
    LightSetDesc **lights;

    asset = assetLoad((s32) file, flags | 1);
    if (asset == NULL) {
        return NULL;
    }
    scene = asset->sceneData;
    lights = scene->lights;
    if (index >= lightCountList(scene)) {
        return NULL;
    }
    ent = &lights[index];
    lobj = HSD_LObjLoadDesc((*ent)->desc);
    anims = (*ent)->anims;
    if (anims != NULL) {
        HSD_LObjAddAnimAll(lobj, *anims);
    } else {
        HSD_LObjAddAnimAll(lobj, NULL);
    }
    HSD_LObjReqAnimAll(lobj, 0.0f);
    if (!(dbgOptions.flags & DBG_LIGHT)) {
        p = lobj;
        while (p != NULL) {
            if (p == NULL) {
                next = NULL;
            } else {
                next = p->next;
            }
            if (p->flags & 3) {
                HSD_LObjSetFlags(p, 0x20);
            }
            p = next;
        }
    }
    return lobj;
}

s32 fn_80013564(HSD_RObj *unused) {
    return 0;
}

s32 lightFreeAll(void) {
    s32 n = 0;
    HSD_GObj *gobj;

    while (1) {
        gobj = gobjFind(0x6000);
        if (gobj == NULL) {
            break;
        }
        HSD_GObjFree(gobj);
        n++;
    }
    return n;
}

void lightGXProc(HSD_GObj *gobj, u32 pass) {
    if (pass == 0) {
        if (pauseState.active == 0) {
            HSD_LObjAnimAll(gobj->hsd_obj);
        }
        lobjAddCurrentAll(gobj->hsd_obj);
        HSD_LObjSetupInit(HSD_CObjGetCurrent());
    }
}

s32 lightShowAll(s32 unused) {
    s32 i;
    HSD_GObj *n;
    HSD_LObj *s;
    HSD_LObj *next;
    for (i = 0; i <= HSD_GObjLibInitData.p_link_max; i++) {
        for (n = gobjPLinkHeads[i & 0xFF]; n != 0; n = n->next) {
            if (n->classifier == 0x6000) {
                if (n == 0) {
                    break;
                }
                for (s = HSD_GObjGetHSDObj(n); s != 0; s = next) {
                    next = HSD_LObjGetNext(s);
                    if (s->flags & 3) {
                        HSD_LObjClearFlags(s, 0x20);
                    }
                }
            }
        }
    }
    return i;
}

s32 lightHideAll(s32 unused) {
    s32 i;
    HSD_GObj *n;
    HSD_LObj *s;
    HSD_LObj *next;
    for (i = 0; i <= HSD_GObjLibInitData.p_link_max; i++) {
        for (n = gobjPLinkHeads[i & 0xFF]; n != 0; n = n->next) {
            if (n->classifier == 0x6000) {
                if (n == 0) {
                    break;
                }
                for (s = HSD_GObjGetHSDObj(n); s != 0; s = next) {
                    next = HSD_LObjGetNext(s);
                    if (s->flags & 3) {
                        HSD_LObjSetFlags(s, 0x20);
                    }
                }
            }
        }
    }
    return i;
}

static inline HSD_LObj *lightNew(u32 flags, GXColor *color) {
    HSD_LObj *lobj = HSD_LObjAlloc();
    HSD_LObjSetFlags(lobj, flags);
    HSD_LObjSetColor(lobj, *color);
    return lobj;
}

HSD_LObj *lightCreateAmbient(s32 unused0, s32 unused1) {
    extern void HSD_LObjSetColor(HSD_LObj *, GXColor *); /* needs a pointer here: by value, the copy lands 8 bytes lower */
    GXColor color = { 0xFF, 0xFF, 0xFF, 0xFF };
    GXColor copy;
    HSD_LObj *lobj;

    lobj = HSD_LObjAlloc();
    HSD_LObjSetFlags(lobj, 0);
    HSD_LObjSetColor(lobj, (copy = color, &copy));
    return lobj;
}

HSD_LObj *lightCreateInfinite(void) {
    GXColor color = { 0xFF, 0xFF, 0xFF, 0xFF };
    Vec pos = { 0.0f, 0.0f, 0.0f };
    HSD_LObj *lobj;

    lobj = lightNew(5, &color);
    HSD_LObjSetPosition(lobj, &pos);
    return lobj;
}

HSD_LObj *lightCreatePoint(void) {
    GXColor color = { 0xFF, 0xFF, 0xFF, 0xFF };
    f32 ref_br = 0.0f;
    f32 ref_dist = 100.0f;
    Vec pos = { 0.0f, 0.0f, 0.0f };
    HSD_LObj *lobj;

    lobj = lightNew(6, &color);
    HSD_LObjSetPosition(lobj, &pos);
    HSD_LObjSetDistAttn(lobj, ref_dist, ref_br, GX_DA_OFF);
    return lobj;
}

HSD_LObj *lightCreateSpot(void) {
    GXColor color = { 0xFF, 0xFF, 0xFF, 0xFF };
    f32 cutoff = 90.0f;
    f32 ref_br = 0.0f;
    Vec pos = { 0.0f, 0.0f, 0.0f };
    f32 ref_dist = 100.0f;
    Vec interest = { 1.0f, 1.0f, 1.0f };
    HSD_LObj *lobj;

    lobj = lightNew(7, &color);
    HSD_LObjSetPosition(lobj, &pos);
    HSD_LObjSetInterest(lobj, &interest);
    HSD_LObjSetDistAttn(lobj, ref_dist, ref_br, GX_DA_OFF);
    HSD_LObjSetSpot(lobj, cutoff, GX_SP_OFF);
    return lobj;
}

HSD_Fog *fogCreate(void *model, s32 unused1) {
    Asset *asset = ((Model *) model)->asset;
    HSD_FogDesc **descs;
    HSD_Fog *fog;
    if (asset == NULL) {
        return NULL;
    }
    descs = asset->sceneData->fogs;
    if (descs == NULL) {
        return NULL;
    }
    fog = HSD_FogLoadDesc(*descs);
    fogCurrent = fog;
    if (fog != NULL) {
        fog->type = GX_FOG_EXP;
    }
    return fog;
}

HSD_Fog *fogLoad(void *file, s32 flags) {
    Asset *asset = assetLoad((s32) file, flags | 1);
    HSD_FogDesc **descs;
    HSD_Fog *fog;
    if (asset == NULL) {
        return NULL;
    }
    descs = asset->sceneData->fogs;
    if (descs == NULL) {
        return NULL;
    }
    fog = HSD_FogLoadDesc(*descs);
    fogCurrent = fog;
    if (fog != NULL) {
        fog->type = GX_FOG_EXP;
    }
    return fog;
}

s32 fn_80013AC4(HSD_RObj *unused) {
    return 0;
}

s32 fogFreeAll(void) {
    s32 n = 0;
    HSD_GObj *gobj;

    while (1) {
        gobj = gobjFind(0x7000);
        if (gobj == NULL) {
            break;
        }
        HSD_GObjFree(gobj);
        n++;
    }
    HSD_FogSet(NULL);
    fogCurrent = NULL;
    return n;
}

void fogGXProc(HSD_GObj *gobj, u32 unused1) {
    DbgOptions *opt = &dbgOptions;
    HSD_Fog *fog = gobj->hsd_obj;
    if (opt->flags & DBG_FOG) {
        HSD_FogSet(fog);
        fogCurrent = fog;
        return;
    }
    HSD_FogSet(NULL);
    fogCurrent = NULL;
}

void fogOn(void) {
    if (dbgOptions.flags & DBG_FOG) {
        HSD_FogSet(fogCurrent);
    } else {
        HSD_FogSet(NULL);
    }
}

void fogOff(void) {
    HSD_FogSet(NULL);
}

s32 modelCountAnims(Model *model) {
    ModelDesc *desc = model->desc;
    if (desc->anims != NULL) return cnt80013((u32 *) desc->anims);
    if (desc->matAnims != NULL) return cnt80013((u32 *) desc->matAnims);
    if (desc->shapeAnims != NULL) return cnt80013((u32 *) desc->shapeAnims);
}
