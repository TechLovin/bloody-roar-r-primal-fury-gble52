#ifndef AUTO_TEXT_8004A0F4_H
#define AUTO_TEXT_8004A0F4_H

#include "common.h"
#include "sysdolphin/baselib/gobj.h"
#include "sysdolphin/baselib/lobj.h"


void *fightLightCreate(struct FightWork *fight, s32 unused1);
s32 fightLightTask(s32 *task, u32 msg);
struct LightSlot *fightLightSet(struct FightWork *fight, HSD_LObj *lobj, s32 i, s32 unused3);

#endif
