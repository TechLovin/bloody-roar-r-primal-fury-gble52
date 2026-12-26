#ifndef AUTO_TEXT_80013358_H
#define AUTO_TEXT_80013358_H

#include "common.h"
#include "sysdolphin/baselib/fog.h"
#include "sysdolphin/baselib/gobj.h"
#include "sysdolphin/baselib/lobj.h"

HSD_LObj *lightCreate(void *model, s32 index, s32 unused2);
HSD_LObj *lightLoad(void *file, s32 index, s32 flags);
s32 fn_80013564(HSD_RObj *unused);
s32 lightFreeAll(void);
void lightGXProc(HSD_GObj *gobj, u32 pass);
s32 lightShowAll(s32 unused);
s32 lightHideAll(s32 unused);
HSD_LObj *lightCreateAmbient(s32 unused0, s32 unused1);
HSD_LObj *lightCreateInfinite(); /* no parameter list: callers pass different arguments */
HSD_LObj *lightCreatePoint(); /* no parameter list: callers pass different arguments */
HSD_LObj *lightCreateSpot(); /* no parameter list: callers pass different arguments */
HSD_Fog *fogCreate(void *model, s32 unused1);
HSD_Fog *fogLoad(void *file, s32 flags);
s32 fn_80013AC4(HSD_RObj *unused);
s32 fogFreeAll(void);
void fogGXProc(HSD_GObj *gobj, u32 unused1);
void fogOn(void);
void fogOff(void);
struct Model;
s32 modelCountAnims(struct Model *model);

#endif
