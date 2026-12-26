#ifndef GAME_SAHO_PAR_H
#define GAME_SAHO_PAR_H

#include "common.h"
#include "sysdolphin/baselib/generator.h"
#include "sysdolphin/baselib/gobj.h"

extern HSD_psUserFunc *parUserFuncs[]; /* without a size: it is in .data, not .sdata */

void parInit(s32 arg0, s32 arg1, s32 arg2);
void parDraw(HSD_GObj *gobj);
void parExit(void);
void parKillRange(u32 lo, u32 hi);
void parKillGame(void);
void parTaskFree(s32 unused0);
void fn_800C9A68(void);
void fn_800C9A6C(void);

#endif
