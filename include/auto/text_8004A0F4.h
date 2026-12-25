#ifndef AUTO_TEXT_8004A0F4_H
#define AUTO_TEXT_8004A0F4_H

#include "common.h"
#include "sysdolphin/baselib/gobj.h"
#include "sysdolphin/baselib/lobj.h"

typedef struct LightSlot {
    /* 0x00 */ u32 flags;
    /* 0x04 */ s16 x4;
    /* 0x06 */ s16 x6;
    /* 0x08 */ f32 blend;
    /* 0x0C */ f32 speed;
    /* 0x10 */ f32 pos[3];
    /* 0x1C */ f32 to[3];
    /* 0x28 */ f32 from[3];
    /* 0x34 */ HSD_GObj *gobj;
    /* 0x38 */ HSD_LObj *lobj;
} LightSlot;
typedef struct LightSet {
    /* 0x00 */ u8 pad[0x58];
    /* 0x58 */ LightSlot slots[4];
} LightSet;

void *fightLightCreate(u8 *arg0, s32 arg1);
s32 fightLightTask(s32 *arg0, u32 arg1);
LightSlot *fightLightSet(LightSet *set, HSD_LObj *lobj, s32 i, s32 unused3);

#endif
