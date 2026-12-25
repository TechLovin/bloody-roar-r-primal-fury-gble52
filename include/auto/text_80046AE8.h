#ifndef AUTO_TEXT_80046AE8_H
#define AUTO_TEXT_80046AE8_H

#include "common.h"

void stageInit(s32 *p, s32 unused1);
void stageFree(u32 *p);
void stageSetWalls(u8 *obj, s32 mode);
void stageShake(s32 arg0);
void fn_800470B0(s32 arg0, s32 unused1);
f32 stageGetGroundY(s32 unused);
f32 *stageGetCenterMtx(s32 unused0);
s32 stageFindGround(f32 *arg0, f32 *arg1, s32 arg2);
void stagePlayWallSound(void *arg0, s32 arg1);
void stageUpdateWalls(u8 *o, s32 arg1);
s32 fn_80047FB8(s32 *p, s32 arg1);
s32 fn_80047FFC(s32 unused0);
void fn_80048058(s32 unused0, s32 unused1);

#endif
