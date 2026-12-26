#ifndef SYSDOLPHIN_BASELIB_FOG_H
#define SYSDOLPHIN_BASELIB_FOG_H

#include "common.h"
#include "dolphin/gx.h"
#include "sysdolphin/baselib/aobj.h"
#include "sysdolphin/baselib/object.h"

typedef struct HSD_FogAdj {
    /* 0x00 */ HSD_Obj parent;
    /* 0x08 */ s32 flags;
    /* 0x0C */ s16 center;
    /* 0x0E */ u16 width;
    /* 0x10 */ f32 mtx[4][4];
    /* 0x50 */ s32 unk50;
} HSD_FogAdj;

typedef struct HSD_FogAdjDesc {
    /* 0x00 */ s32 flags;
    /* 0x04 */ s16 center;
    /* 0x06 */ u16 width;
    /* 0x08 */ f32 mtx[4][4];
} HSD_FogAdjDesc;

typedef struct HSD_Fog {
    /* 0x00 */ HSD_Obj parent;
    /* 0x08 */ GXFogType type;
    /* 0x0C */ HSD_FogAdj *fog_adj;
    /* 0x10 */ f32 start;
    /* 0x14 */ f32 end;
    /* 0x18 */ GXColor color;
    /* 0x1C */ HSD_AObj *aobj;
} HSD_Fog;

typedef struct HSD_FogDesc {
    /* 0x00 */ GXFogType type;
    /* 0x04 */ HSD_FogAdjDesc *fog_adj;
    /* 0x08 */ f32 start;
    /* 0x0C */ f32 end;
    /* 0x10 */ GXColor color;
} HSD_FogDesc;

typedef struct HSD_FogInfo {
    /* 0x00 */ HSD_ObjInfo parent;
    /* 0x3C */ HSD_ObjUpdateFunc update;
} HSD_FogInfo;

extern HSD_FogInfo hsdFog;
extern HSD_ObjInfo hsdFogAdj;

void HSD_FogSet(HSD_Fog *fog);
HSD_Fog *HSD_FogLoadDesc(HSD_FogDesc *desc);
void HSD_FogInit(HSD_Fog *fog, HSD_FogDesc *desc);
HSD_FogAdj *HSD_FogAdjLoadDesc(HSD_FogAdjDesc *desc);
void HSD_FogAdjInit(HSD_FogAdj *adj, HSD_FogAdjDesc *desc);
s32 fn_80157338(HSD_FogAdj *adj);
void FogUpdateFunc(void *obj, s32 type, HSD_ObjData *val);

#endif
