#ifndef SYSDOLPHIN_BASELIB_LOBJ_H
#define SYSDOLPHIN_BASELIB_LOBJ_H

#include "common.h"
#include "dolphin/gx.h"

typedef struct HSD_LObj {
    /* 0x00 */ void *vt;
    /* 0x04 */ u32 ref_count;
    /* 0x08 */ u16 flags;
    /* 0x0A */ u16 priority;
    /* 0x0C */ struct HSD_LObj *next;
    /* 0x10 */ GXColor color;
    /* 0x14 */ GXColor hw_color;
    /* 0x18 */ void *position;
    /* 0x1C */ void *interest;
    /* 0x20 */ f32 attn[6];
    /* 0x38 */ f32 shininess;
    /* 0x3C */ f32 lvec[3];
    /* 0x48 */ void *aobj;
    /* 0x4C */ s32 id;
    /* 0x50 */ u8 lightobj[0x40];
    /* 0x90 */ s32 spec_id;
    /* 0x94 */ u8 spec_lightobj[0x40];
} HSD_LObj;
typedef struct Obj141EDC Obj141EDC;
struct Obj141EDC {
    void **vtbl;
    u16 cnt;
    u16 pad;
    s32 unk8;
    Obj141EDC *next;
};

extern char hsdLObj[68];

void HSD_LObjSetFlags(void *arg0, s32 arg1);
void HSD_LObjClearFlags(void *arg0, s32 arg1);
s32 HSD_LObjGetLightMaskDiffuse(void);
s32 HSD_LObjGetLightMaskAttnFunc(void);
s32 HSD_LObjGetLightMaskAlpha(void);
s32 HSD_LObjGetLightMaskSpecular(void);
s32 HSD_LObjGetNbActive(void);
HSD_LObj *HSD_LObjGetActiveByID(s32 id);
HSD_LObj *HSD_LObjGetActiveByIndex(s32 i);
void LObjUpdateFunc(void *obj, u32 cmd, f32 *val);
void HSD_LObjReqAnimAll(void *arg0, f32 farg0);
void HSD_LObjGetLightVector(void *arg0, void *arg1);
void HSD_LObjSetupSpecularInit(s32 arg);
void setup_spec_lightobj(u8 *self, void *arg1, s32 arg2);
void setup_point_lightobj(u8 *arg0, void *arg1);
void setup_spot_lightobj(u8 *arg0, void *arg1);
void HSD_LObjSetupInit(); /* no parameter list: callers pass different arguments */
void HSD_LObjAddCurrent(void *arg0);
void HSD_LObjDeleteCurrent(Obj141EDC *arg0);
void HSD_LObjDeleteCurrentAll(void *arg0);
void HSD_LObjSetCurrentAll(void *arg0);
void lobjSetCurrentAll(void *arg0);
void *HSD_LObjGetCurrentByType(u32 arg0);
s32 HSD_LightID2Index(s32 arg0);
s32 HSD_Index2LightID(u32 arg0);
void HSD_LObjSetColor(void *arg0, GXColor color);
void HSD_LObjSetSpot(void *arg0, f32 farg0, s32 arg1);
void HSD_LObjSetDistAttn(void *arg0, f32 farg0, f32 farg1, s32 arg1);
void HSD_LObjSetPosition(void *arg0, s32 arg1);
s32 HSD_LObjGetPosition(void *arg0, void *unused1);
void HSD_LObjSetInterest(void *arg0, s32 arg1);
s32 HSD_LObjGetInterest(void *arg0, void *unused1);
void *HSD_LObjAlloc(void);
s32 HSD_LObjGetPositionWObj(void *arg0);
s32 HSD_LObjGetInterestWObj(void *arg0);
void *HSD_LObjLoadDesc(void **arg0);
void HSD_LObjAddAnimAll(char *a, char *b);
void LObjRelease(void *arg0);
void LObjAmnesia(void *self);

#endif
