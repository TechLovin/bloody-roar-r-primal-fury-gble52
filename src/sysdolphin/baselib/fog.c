/* 0x80156E5C-0x80157650. File name from an assert. */
#include "common.h"
#include "sysdolphin/baselib/aobj.h"
#include "sysdolphin/baselib/class.h"
#include "sysdolphin/baselib/cobj.h"
#include "sysdolphin/baselib/debug.h"
#include "sysdolphin/baselib/fog.h"
#include "sysdolphin/baselib/object.h"
#include "dolphin/gx.h"
#include "dolphin/gx/GXGet.h"
#include "dolphin/gx/GXPixel.h"
#include "string.h"

extern char lbl_801FF2C0;

static inline void FogSetParams(HSD_Fog *fog) {
    extern char lbl_801A6FF4[];
    void *cobj = (void *) HSD_CObjGetCurrent();

    if (cobj == NULL) {
        HSD_Panic(&lbl_801FF2C0, 0x4F, lbl_801A6FF4);
    }
    GXSetFog(fog->type, fog->start, fog->end, HSD_CObjGetNear(cobj), HSD_CObjGetFar(cobj), fog->color);
}

void HSD_FogSet(HSD_Fog *fog) {
    HSD_FogAdj *adj;
    s32 flags;

    if (fog == NULL) {
        GXColor color = { 0, 0, 0, 0 };
        GXSetFog(GX_FOG_NONE, 0.0f, 0.0f, 0.0f, 0.0f, color);
        return;
    }
    FogSetParams(fog);
    adj = fog != NULL ? fog->fog_adj : NULL;
    flags = fn_80157338(adj);
    if (adj != NULL && (flags & 7)) {
        GXFogAdjTable table;
        f32 vp[6];
        f32 proj[4][4];
        f32 p[7];
        s32 center;
        s32 width;
        f32 (*mtx)[4];

        GXGetViewportv(vp);
        if (flags & 1) {
            center = vp[0] + vp[2] * (f32)((adj == NULL ? -1 : adj->center) + 320) / 640.0f;
        } else {
            center = vp[0] + vp[2] / 2.0f;
        }
        if (flags & 2) {
            width = adj == NULL ? -1 : adj->width;
        } else {
            width = vp[2];
        }
        if (flags & 4) {
            mtx = adj == NULL ? NULL : adj->mtx;
        } else {
            mtx = proj;
            memset(mtx, 0, sizeof(proj));
            GXGetProjectionv(p);
            switch ((s32)p[0]) {
            case GX_PERSPECTIVE:
                proj[0][0] = p[1];
                proj[0][2] = p[2];
                proj[1][1] = p[3];
                proj[1][2] = p[4];
                proj[2][2] = p[5];
                proj[2][3] = p[6];
                proj[3][2] = -1.0f;
                break;
            default:
                proj[0][0] = p[1];
                proj[0][3] = p[2];
                proj[1][1] = p[3];
                proj[1][3] = p[4];
                proj[2][2] = p[5];
                proj[2][3] = p[6];
                proj[3][3] = 1.0f;
                break;
            }
        }
        GXInitFogAdjTable(&table, width, mtx);
        GXSetFogRangeAdj(GX_ENABLE, center, &table);
        return;
    }
    GXSetFogRangeAdj(GX_DISABLE, 0, NULL);
}

static inline HSD_Fog *HSD_FogAlloc(void) {
    extern char lbl_801FF2C8;
    HSD_Fog *fog = hsdNew(&hsdFog);
    if (fog == NULL) {
        __assert(&lbl_801FF2C0, 0x98, &lbl_801FF2C8);
    }
    return fog;
}

HSD_Fog *HSD_FogLoadDesc(HSD_FogDesc *desc) {
    extern char lbl_801FF2C8;
    HSD_Fog *fog = HSD_FogAlloc();
    s32 pad;

    if (fog == NULL) {
        __assert(&lbl_801FF2C0, 0xA5, &lbl_801FF2C8);
    }
    HSD_FogInit(fog, desc);
    if (desc->fog_adj != NULL) {
        fog->fog_adj = HSD_FogAdjLoadDesc(desc->fog_adj);
    }
    return fog;
}

void HSD_FogInit(HSD_Fog *fog, HSD_FogDesc *desc) {
    f32 vp[6];
    if (fog != NULL) {
        if (desc != NULL) {
            fog->type = desc->type;
            fog->start = desc->start;
            fog->end = desc->end;
            fog->color = desc->color;
        } else {
            GXGetViewportv(vp);
            fog->type = GX_FOG_LIN;
            fog->start = vp[4];
            fog->end = vp[5];
            fog->color.r = 0xFF;
            fog->color.g = 0xFF;
            fog->color.b = 0xFF;
            fog->color.a = 0xFF;
        }
    }
}

static inline HSD_FogAdj *HSD_FogAdjAlloc(void) {
    extern char lbl_801FF2CC;
    HSD_FogAdj *adj = hsdNew(&hsdFogAdj);
    if (adj == NULL) {
        __assert(&lbl_801FF2C0, 0xE2, &lbl_801FF2CC);
    }
    return adj;
}

HSD_FogAdj *HSD_FogAdjLoadDesc(HSD_FogAdjDesc *desc) {
    extern char lbl_801FF2CC;
    HSD_FogAdj *adj = HSD_FogAdjAlloc();
    s32 pad;

    if (adj == NULL) {
        __assert(&lbl_801FF2C0, 0xF2, &lbl_801FF2CC);
    }
    HSD_FogAdjInit(adj, desc);
    return adj;
}

void HSD_FogAdjInit(HSD_FogAdj *adj, HSD_FogAdjDesc *desc) {
    if (adj != NULL) {
        if (desc != NULL) {
            adj->flags = desc->flags;
            adj->width = desc->width;
            adj->center = desc->center;
            memcpy(adj->mtx, desc->mtx, sizeof(adj->mtx));
        } else {
            adj->flags = 0;
            adj->width = 0;
            adj->center = 0;
            memset(adj->mtx, 0, sizeof(adj->mtx));
        }
    }
}

s32 fn_80157338(HSD_FogAdj *adj) {
    if (adj != NULL) {
        return adj->flags;
    }
    return 0;
}

static inline void HSD_FogAdjSetCenter(HSD_FogAdj *adj, s32 center) {
    if (adj != NULL) {
        if (center <= -320) {
            adj->center = -320;
        } else if (center >= 320) {
            adj->center = 320;
        } else {
            adj->center = center;
        }
    }
}

static inline void HSD_FogAdjSetWidth(HSD_FogAdj *adj, s32 width) {
    if (adj != NULL) {
        if (width <= 0) {
            adj->width = 0;
        } else if (width >= 640) {
            adj->width = 640;
        } else {
            adj->width = width;
        }
    }
}

void FogUpdateFunc(void *obj, s32 type, f32 *val) {
    HSD_Fog *fog = obj;
    if (fog != NULL) {
        switch (type) {
        case 1:
            fog->start = *val;
            break;
        case 2:
            fog->end = *val;
            break;
        case 5:
            fog->color.r = (s32) (255.0f * *val);
            break;
        case 6:
            fog->color.g = (s32) (255.0f * *val);
            break;
        case 7:
            fog->color.b = (s32) (255.0f * *val);
            break;
        case 8:
            fog->color.a = (s32) (255.0f * *val);
            break;
        case 20:
            HSD_FogAdjSetCenter(fog != NULL ? fog->fog_adj : NULL, *val);
            break;
        case 21:
            HSD_FogAdjSetWidth(fog != NULL ? fog->fog_adj : NULL, *val);
            break;
        case 0:
        case 3:
        case 4:
            break;
        }
    }
}

static inline void HSD_FogAdjUnref(HSD_FogAdj *adj) {
    if (adj != NULL) {
        if (ref_DEC(adj)) {
            hsdDelete(adj);
        }
    }
}

void FogRelease(void *self) {
    HSD_Fog *fog = self;

    HSD_FogAdjUnref(fog->fog_adj);
    HSD_AObjRemove(fog->aobj);
    HSD_PARENT_INFO(&hsdFog)->release(self);
}

void FogInfoInit(void) {
    extern char lbl_801FF2D0[4];
    hsdInitClassInfo(&hsdFog, &hsdObj, (char *) &hsdFog + 0xF4, lbl_801FF2D0, sizeof(HSD_FogInfo), sizeof(HSD_Fog));
    HSD_CLASS_INFO(&hsdFog)->release = FogRelease;
    hsdFog.update = FogUpdateFunc;
}

void FogAdjInfoInit(void) {
    /* the two classes lie next to each other in this file's data */
    hsdInitClassInfo((char *) &hsdFog + 0x40, &hsdObj, (char *) &hsdFog + 0xF4, (char *) &hsdFog + 0x10C, sizeof(HSD_ObjInfo), sizeof(HSD_FogAdj));
}
