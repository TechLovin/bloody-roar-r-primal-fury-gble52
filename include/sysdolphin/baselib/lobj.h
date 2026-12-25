#ifndef SYSDOLPHIN_BASELIB_LOBJ_H
#define SYSDOLPHIN_BASELIB_LOBJ_H

#include "common.h"

extern char hsdLObj[68];

void HSD_LObjSetFlags(void *arg0, s32 arg1);
void HSD_LObjClearFlags(void *arg0, s32 arg1);
s32 HSD_LObjGetLightMaskDiffuse(void);
s32 HSD_LObjGetLightMaskAttnFunc(void);
s32 HSD_LObjGetLightMaskAlpha(void);
s32 HSD_LObjGetLightMaskSpecular(void);
s32 HSD_LObjGetNbActive(void);
void LObjUpdateFunc(void *obj, u32 cmd, f32 *val);
void HSD_LObjReqAnimAll(void *arg0, f32 farg0);
void HSD_LObjGetLightVector(void *arg0, void *arg1);
void HSD_LObjSetupSpecularInit(s32 arg);
void setup_spec_lightobj(u8 *self, void *arg1, s32 arg2);
void setup_point_lightobj(u8 *arg0, void *arg1);
void setup_spot_lightobj(u8 *arg0, void *arg1);
void HSD_LObjSetupInit(); /* no parameter list: callers pass different arguments */
void HSD_LObjAddCurrent(void *arg0);
void HSD_LObjDeleteCurrentAll(void *arg0);
void HSD_LObjSetCurrentAll(void *arg0);
void lobjSetCurrentAll(void *arg0);
void *HSD_LObjGetCurrentByType(u32 arg0);
s32 HSD_LightID2Index(s32 arg0);
s32 HSD_Index2LightID(u32 arg0);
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
