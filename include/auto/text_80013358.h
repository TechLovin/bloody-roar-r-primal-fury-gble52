#ifndef AUTO_TEXT_80013358_H
#define AUTO_TEXT_80013358_H

#include "common.h"
#include "sysdolphin/baselib/gobj.h"

void *lightCreate(); /* no parameter list: callers pass different arguments */
s32 lightLoad(void *arg0, s32 arg1, s32 arg2);
s32 fn_80013564(); /* no parameter list: callers pass different arguments */
s32 lightFreeAll(void);
void lightGXProc(HSD_GObj *gobj, u32 pass);
s32 lightShowAll(s32 unused);
s32 lightHideAll(s32 unused);
s32 lightCreateAmbient(); /* no parameter list: callers pass different arguments */
void *lightCreateInfinite(); /* no parameter list: callers pass different arguments */
s32 lightCreatePoint(s32 arg0, s32 arg1);
s32 lightCreateSpot(); /* no parameter list: callers pass different arguments */
s32 fogCreate(s32 arg0, s32 unused1);
void *fogLoad(s32 arg0, s32 arg1);
s32 fn_80013AC4(); /* no parameter list: callers pass different arguments */
s32 fogFreeAll(void);
void fogGXProc(HSD_GObj *gobj, u32 unused1);
void fogOn(void);
void fogOff(void);
s32 modelCountAnims(void *arg0);

#endif
