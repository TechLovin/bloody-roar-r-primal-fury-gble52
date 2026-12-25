#ifndef GAME_SAHO_PAR_H
#define GAME_SAHO_PAR_H

#include "common.h"

void parDraw(char *arg0);
void parKillRange(u32 lo, u32 hi);
void parKillGame(void);
void parTaskFree(s32 unused0);
void fn_800C9A68(void);
void fn_800C9A6C(void);
void fxInit(void);
void fxExit(void);
void fxCamCreate(void);
void fxCamGXProc(void *arg0);
void fxCamFree(s32 arg0);

#endif
