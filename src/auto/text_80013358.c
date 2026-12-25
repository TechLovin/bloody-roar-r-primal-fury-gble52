/* 0x80013358-0x80013C70. Original file name unknown; boundaries from constant pools. */
#include "common.h"
#include "auto/text_8000984C.h"
#include "auto/text_8000EBC4.h"
#include "auto/text_80013358.h"
#include "auto/text_80096D34.h"
#include "sysdolphin/baselib/fog.h"
#include "sysdolphin/baselib/gobjobject.h"
#include "sysdolphin/baselib/gobjplink.h"
#include "sysdolphin/baselib/lobj.h"
#include "dolphin/gx.h"

extern HSD_Fog *fogCurrent;

static inline s32 cnt80013(u32 *p) {
    s32 n = 0;
    while (*p != 0) { p++; n++; }
    return n;
}

HSD_LObj *lightCreate(void *model, s32 index) {
    Asset *asset;
    SceneData *scene;
    LightSetDesc **ent;
    HSD_LightAnim **anims;
    HSD_LObj *next;
    HSD_LObj *lobj;
    HSD_LObj *p;
    LightSetDesc **lights;
    s32 pad[2];

    asset = *(Asset **) ((u8 *) model + 0x1C);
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
    if (!(*(u32 *) ((u8 *) dbgOptions + 4) & 0x80)) {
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
    if (!(*(u32 *) ((u8 *) dbgOptions + 4) & 0x80)) {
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

s32 fn_80013564(void) {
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
        if (pauseState[0] == 0) {
            HSD_LObjAnimAll(gobj->hsd_obj);
        }
        lobjAddCurrentAll(gobj->hsd_obj);
        HSD_CObjGetCurrent();
        HSD_LObjSetupInit();
    }
}

s32 lightShowAll(s32 unused) {
    s32 i;
    HSD_GObj *n;
    HSD_LObj *s;
    HSD_LObj *next;
    u8 pad[8];
    for (i = 0; i <= HSD_GObjLibInitData.p_link_max; i++) {
        for (n = gobjPLinkHeads[i & 0xFF]; n != 0; n = n->next) {
            if (n->classifier == 0x6000) {
                if (n == 0) {
                    break;
                }
                for (s = n->hsd_obj; s != 0; s = next) {
                    next = (s == 0) ? 0 : s->next;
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
    u8 pad[8];
    for (i = 0; i <= HSD_GObjLibInitData.p_link_max; i++) {
        for (n = gobjPLinkHeads[i & 0xFF]; n != 0; n = n->next) {
            if (n->classifier == 0x6000) {
                if (n == 0) {
                    break;
                }
                for (s = n->hsd_obj; s != 0; s = next) {
                    next = (s == 0) ? 0 : s->next;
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

HSD_LObj *lightCreateAmbient(void) {
    extern void HSD_LObjSetColor(HSD_LObj *, GXColor *); /* needs a pointer here: by value, the copy lands 8 bytes lower */
    GXColor color = { 0xFF, 0xFF, 0xFF, 0xFF };
    GXColor copy;
    s32 pad[2];
    HSD_LObj *lobj;

    lobj = HSD_LObjAlloc();
    HSD_LObjSetFlags(lobj, 0);
    HSD_LObjSetColor(lobj, (copy = color, &copy));
    return lobj;
}

HSD_LObj *lightCreateInfinite(void) {
    extern Vec lbl_80178880;
    GXColor color = { 0xFF, 0xFF, 0xFF, 0xFF };
    Vec pos = lbl_80178880;
    HSD_LObj *lobj;

    lobj = lightNew(5, &color);
    HSD_LObjSetPosition(lobj, &pos);
    return lobj;
}

HSD_LObj *lightCreatePoint(void) {
    extern Vec lbl_8017888C;
    GXColor color = { 0xFF, 0xFF, 0xFF, 0xFF };
    f32 ref_br = 0.0f;
    f32 ref_dist = 100.0f;
    Vec pos = lbl_8017888C;
    HSD_LObj *lobj;

    lobj = lightNew(6, &color);
    HSD_LObjSetPosition(lobj, &pos);
    HSD_LObjSetDistAttn(lobj, ref_dist, ref_br, GX_DA_OFF);
    return lobj;
}

HSD_LObj *lightCreateSpot(void) {
    extern Vec lbl_80178898;
    extern Vec lbl_801788A4;
    GXColor color = { 0xFF, 0xFF, 0xFF, 0xFF };
    f32 cutoff = 90.0f;
    f32 ref_br = 0.0f;
    Vec pos = lbl_80178898;
    f32 ref_dist = 100.0f;
    Vec interest = lbl_801788A4;
    HSD_LObj *lobj;

    lobj = lightNew(7, &color);
    HSD_LObjSetPosition(lobj, &pos);
    HSD_LObjSetInterest(lobj, &interest);
    HSD_LObjSetDistAttn(lobj, ref_dist, ref_br, GX_DA_OFF);
    HSD_LObjSetSpot(lobj, cutoff, GX_SP_OFF);
    return lobj;
}

HSD_Fog *fogCreate(void *model, s32 unused1) {
    Asset *asset = *(Asset **) ((u8 *) model + 0x1C);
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

s32 fn_80013AC4(void) {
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
    s32 pad[2];
    HSD_Fog *fog = gobj->hsd_obj;
    if (*(u32 *)((u8 *)dbgOptions + 4) & 0x100) {
        HSD_FogSet(fog);
        fogCurrent = fog;
        return;
    }
    HSD_FogSet(NULL);
    fogCurrent = NULL;
}

void fogOn(void) {
    if (*(u32 *)((u8 *)dbgOptions + 4) & 0x100) {
        HSD_FogSet(fogCurrent);
    } else {
        HSD_FogSet(NULL);
    }
}

void fogOff(void) {
    HSD_FogSet(NULL);
}

s32 modelCountAnims(void *arg0) {
    u32 **t = *(u32 ***)((char *)arg0 + 0x20);
    if (t[1] != NULL) return cnt80013(t[1]);
    if (t[2] != NULL) return cnt80013(t[2]);
    if (t[3] != NULL) return cnt80013(t[3]);
}
