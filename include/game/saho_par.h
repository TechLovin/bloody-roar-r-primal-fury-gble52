#ifndef GAME_SAHO_PAR_H
#define GAME_SAHO_PAR_H

#include "common.h"
#include "sysdolphin/baselib/generator.h"
#include "sysdolphin/baselib/gobj.h"

struct ParTask;

extern HSD_psUserFunc *parUserFuncs[]; /* without a size: it is in .data, not .sdata */

void parInit(s32 numParticles, s32 numGenerators, s32 num);
s32 parTask(struct ParTask *task, u32 msg);
void parDraw(HSD_GObj *gobj);
void parExit(void);
void parKillRange(u32 lo, u32 hi);
void parKillGame(void);
void parTaskFree(void *data);
void fn_800C9A68(void);
void fn_800C9A6C(void);

#endif
