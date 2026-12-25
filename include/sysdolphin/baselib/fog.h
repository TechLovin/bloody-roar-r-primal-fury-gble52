#ifndef SYSDOLPHIN_BASELIB_FOG_H
#define SYSDOLPHIN_BASELIB_FOG_H

#include "common.h"
#include "dolphin/gx.h"
#include "sysdolphin/baselib/aobj.h"

typedef struct HSD_Obj HSD_Obj;
typedef struct HSD_ObjInfo {
    /* 0x00 */ u8 pad0[0x14];
    /* 0x14 */ struct HSD_ObjInfo *parent;
    /* 0x18 */ u8 pad18[0x18];
    /* 0x30 */ void (*release)(HSD_Obj *);
    /* 0x34 */ void (*destroy)(HSD_Obj *);
} HSD_ObjInfo;
struct HSD_Obj {
    /* 0x00 */ HSD_ObjInfo *class_info;
    /* 0x04 */ u16 ref_count;
};
typedef struct HSD_Fog {
    /* 0x00 */ HSD_Obj object;
    /* 0x08 */ GXFogType type;
    /* 0x0C */ HSD_Obj *fog_adj;
    /* 0x10 */ f32 start;
    /* 0x14 */ f32 end;
    /* 0x18 */ GXColor color;
    /* 0x1C */ Obj8013F8EC *aobj;
} HSD_Fog;

void HSD_FogSet(HSD_Fog *fog);
void *HSD_FogLoadDesc(void *arg0);
void HSD_FogInit(void *a, void *b);
void *HSD_FogAdjLoadDesc(void *arg0);
void HSD_FogAdjInit(u8 *a, u8 *b);
s32 fn_80157338(void *arg0);
void FogUpdateFunc(u8 *p, u32 id, f32 *v);

#endif
