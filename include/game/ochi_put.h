#ifndef GAME_OCHI_PUT_H
#define GAME_OCHI_PUT_H

#include "common.h"

void viewDrawJoint(void *arg0);
void viewDrawAxes(void);
void viewDrawGrid(void);
void viewCamUpdate(s32 arg0);
void viewCamFree(void);
void viewLightFree(void);
void viewModelLoad(void *arg0, s32 arg1, s32 arg2);
s32 viewMenuModel(void *arg0, u16 arg1);
void viewMenuFree(s32 arg0);
void viewMenuUpdate(u8 *arg0);
void viewMenuDraw(u8 *arg0, u32 arg1);
s32 viewMenuMotion(u8 *arg0, u16 arg1);
s32 viewMenuTexture(char *arg0, u16 arg1);
s32 viewMenuTxg(u8 *p, u16 cmd);
s32 viewRun(s32 arg0);
s32 fightTestRun(u32 arg0);

#endif
