#ifndef GAME_OCHI_PUT_H
#define GAME_OCHI_PUT_H

#include "common.h"
#include "sysdolphin/baselib/cobj.h"
#include "sysdolphin/baselib/gobj.h"
#include "sysdolphin/baselib/jobj.h"


void viewDrawJoint(void *arg0);
void viewDrawAxes(void);
void viewDrawGrid(void);
void viewCamUpdate(HSD_GObj *gobj);
void viewCamFree(void);
void viewLightFree(void);
void viewModelLoad(void *arg0, s32 arg1, s32 arg2);
s32 viewMenuModel(void *arg0, u16 arg1);
void jobjSetupDirtyMtx(HSD_JObj *o);
void viewMenuFree(void *data);
void viewMenuUpdate(HSD_GObj *gobj);
void viewMenuDraw(HSD_GObj *gobj, u32 pass);
s32 viewMenuMotion(u8 *arg0, u16 arg1);
s32 viewMenuTexture(char *arg0, u16 arg1);
s32 viewMenuTxg(u8 *p, u16 cmd);
s32 viewRun(s32 arg0);
s32 fightTestRun(u32 arg0);

#endif
