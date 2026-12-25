#ifndef GAME_SAHO_PAR_H
#define GAME_SAHO_PAR_H

#include "common.h"
#include "sysdolphin/baselib/gobj.h"

void parDraw(HSD_GObj *gobj);
void parKillRange(u32 lo, u32 hi);
void parKillGame(void);
void parTaskFree(s32 unused0);
void fn_800C9A68(void);
void fn_800C9A6C(void);
void fxInit(void);
void fxExit(void);
void fxCamCreate(void);
void fxCamGXProc(HSD_GObj *gobj, u32 unused1);
void fxCamFree(void *data);

#endif
