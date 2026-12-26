#ifndef SYSDOLPHIN_BASELIB_LOBJ_H
#define SYSDOLPHIN_BASELIB_LOBJ_H

#include "common.h"
#include "dolphin/gx.h"
#include "dolphin/mtx.h"
#include "sysdolphin/baselib/aobj.h"
#include "sysdolphin/baselib/list.h"
#include "sysdolphin/baselib/object.h"
#include "sysdolphin/baselib/wobj.h"

typedef struct HSD_LightAttn {
    /* 0x00 */ f32 a0;
    /* 0x04 */ f32 a1;
    /* 0x08 */ f32 a2;
    /* 0x0C */ f32 k0;
    /* 0x10 */ f32 k1;
    /* 0x14 */ f32 k2;
} HSD_LightAttn;

typedef struct HSD_LightPointDesc {
    /* 0x00 */ f32 ref_br;
    /* 0x04 */ f32 ref_dist;
    /* 0x08 */ GXDistAttnFn dist_func;
} HSD_LightPointDesc;

typedef struct HSD_LightSpot {
    /* 0x00 */ f32 cutoff;
    /* 0x04 */ GXSpotFn spot_func;
    /* 0x08 */ f32 ref_br;
    /* 0x0C */ f32 ref_dist;
    /* 0x10 */ GXDistAttnFn dist_func;
} HSD_LightSpot;

/* A light. The attenuation is given either by its coefficients (flag 0x40) or by GX's spot and distance functions. */
typedef struct HSD_LObj {
    /* 0x00 */ HSD_Obj parent;
    /* 0x08 */ u16 flags;
    /* 0x0A */ u16 priority;
    /* 0x0C */ struct HSD_LObj *next;
    /* 0x10 */ GXColor color;
    /* 0x14 */ GXColor hw_color;
    /* 0x18 */ HSD_WObj *position;
    /* 0x1C */ HSD_WObj *interest;
    /* 0x20 */ union {
        HSD_LightAttn attn;
        HSD_LightSpot spot;
    } u;
    /* 0x38 */ f32 shininess;
    /* 0x3C */ Vec lvec;
    /* 0x48 */ HSD_AObj *aobj;
    /* 0x4C */ GXLightID id;
    /* 0x50 */ GXLightObj lightobj;
    /* 0x90 */ GXLightID spec_id;
    /* 0x94 */ GXLightObj spec_lightobj;
} HSD_LObj;

typedef struct HSD_LObjDesc {
    /* 0x00 */ char *class_name;
    /* 0x04 */ struct HSD_LObjDesc *next;
    /* 0x08 */ u16 flags;
    /* 0x0A */ u16 attnflags;
    /* 0x0C */ GXColor color;
    /* 0x10 */ HSD_WObjDesc *position;
    /* 0x14 */ HSD_WObjDesc *interest;
    /* 0x18 */ union {
        void *p;
        HSD_LightAttn *attn;
        HSD_LightPointDesc *point;
        HSD_LightSpot *spot;
    } u;
} HSD_LObjDesc;

typedef struct HSD_LightAnim {
    /* 0x00 */ struct HSD_LightAnim *next;
    /* 0x04 */ HSD_AObjDesc *aobjdesc;
    /* 0x08 */ HSD_WObjAnim *position_anim;
    /* 0x0C */ HSD_WObjAnim *interest_anim;
} HSD_LightAnim;

typedef struct HSD_LObjInfo {
    /* 0x00 */ HSD_ObjInfo parent;
    /* 0x3C */ s32 (*load)(HSD_LObj *lobj, HSD_LObjDesc *desc);
    /* 0x40 */ HSD_ObjUpdateFunc update;
} HSD_LObjInfo;

extern HSD_LObjInfo hsdLObj;
extern HSD_SList *lobjCurrentList;
extern HSD_ClassInfo *lobjDefaultClass;

#define HSD_LOBJ_METHOD(o) ((HSD_LObjInfo *) ((HSD_Class *) (o))->class_info)

void HSD_LObjSetFlags(HSD_LObj *lobj, u32 flags);
void HSD_LObjClearFlags(HSD_LObj *lobj, u32 flags);
s32 HSD_LObjGetLightMaskDiffuse(void);
s32 HSD_LObjGetLightMaskAttnFunc(void);
s32 HSD_LObjGetLightMaskAlpha(void);
s32 HSD_LObjGetLightMaskSpecular(void);
s32 HSD_LObjGetNbActive(void);
HSD_LObj *HSD_LObjGetActiveByID(s32 id);
HSD_LObj *HSD_LObjGetActiveByIndex(s32 i);
void LObjUpdateFunc(void *obj, s32 type, f32 *val);
void HSD_LObjAnimAll(HSD_LObj *lobj);
void HSD_LObjReqAnimAll(HSD_LObj *lobj, f32 frame);
void HSD_LObjGetLightVector(HSD_LObj *lobj, Vec *dir);
void HSD_LObjSetupSpecularInit(Mtx pmtx);
void HSD_LObjSetup(HSD_LObj *lobj, GXColor color, f32 shininess);
void setup_spec_lightobj(HSD_LObj *lobj, Mtx vmtx, GXLightID spec_id);
void setup_point_lightobj(HSD_LObj *lobj, Mtx vmtx);
void setup_spot_lightobj(HSD_LObj *lobj, Mtx vmtx);
void HSD_LObjSetupInit(); /* no parameter list: callers pass different arguments */
void HSD_LObjAddCurrent(HSD_LObj *lobj);
void lobjAddCurrentAll(HSD_LObj *lobj);
void HSD_LObjDeleteCurrent(HSD_LObj *lobj);
void HSD_LObjDeleteCurrentAll(HSD_LObj *lobj);
void HSD_LObjSetCurrentAll(HSD_LObj *lobj);
void lobjSetCurrentAll(HSD_LObj *lobj);
HSD_LObj *HSD_LObjGetCurrentByType(u32 type);
s32 HSD_LightID2Index(GXLightID id);
GXLightID HSD_Index2LightID(u32 index);
void HSD_LObjSetColor(HSD_LObj *lobj, GXColor color);
void HSD_LObjSetSpot(HSD_LObj *lobj, f32 cutoff, GXSpotFn spot_func);
void HSD_LObjSetDistAttn(HSD_LObj *lobj, f32 ref_dist, f32 ref_br, GXDistAttnFn dist_func);
void HSD_LObjSetPosition(HSD_LObj *lobj, Vec *pos);
s32 HSD_LObjGetPosition(HSD_LObj *lobj, Vec *pos);
void HSD_LObjSetInterest(HSD_LObj *lobj, Vec *pos);
s32 HSD_LObjGetInterest(HSD_LObj *lobj, Vec *pos);
void HSD_LObjRemoveAll(HSD_LObj *lobj);
HSD_LObj *HSD_LObjAlloc(void);
HSD_WObj *HSD_LObjGetPositionWObj(HSD_LObj *lobj);
HSD_WObj *HSD_LObjGetInterestWObj(HSD_LObj *lobj);
HSD_LObj *HSD_LObjLoadDesc(HSD_LObjDesc *desc);
void HSD_LObjAddAnimAll(HSD_LObj *lobj, HSD_LightAnim *anim);
void LObjRelease(void *self);
void LObjAmnesia(HSD_ClassInfo *info);

static inline HSD_LObj *HSD_LObjGetNext(HSD_LObj *lobj) {
    return lobj == NULL ? NULL : lobj->next;
}

#endif
