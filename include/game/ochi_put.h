#ifndef GAME_OCHI_PUT_H
#define GAME_OCHI_PUT_H

#include "common.h"
#include "sysdolphin/baselib/gobj.h"

typedef struct { f32 x, y, z; } V3_92294;
typedef struct EVtOchiPut { u8 pad[0x40]; void *f40; } EVtOchiPut;
typedef struct Quat_93714 { f32 x, y, z, w; } Quat_93714;
typedef struct EObjOchiPut { EVtOchiPut *vt; u8 pad4[0x10]; u32 flags; void *dobj; Quat_93714 rotate; V3_92294 scale; V3_92294 translate; f32 mtx[3][4]; u8 pad74[0xC]; void *robj; void *id; } EObjOchiPut;

void viewDrawJoint(void *arg0);
void viewDrawAxes(void);
void viewDrawGrid(void);
void viewCamUpdate(HSD_GObj *gobj);
void viewCamFree(void);
void viewLightFree(void);
void viewModelLoad(void *arg0, s32 arg1, s32 arg2);
s32 viewMenuModel(void *arg0, u16 arg1);
void jobjSetupDirtyMtx(EObjOchiPut *o);
void viewMenuFree(void *data);
void viewMenuUpdate(HSD_GObj *gobj);
void viewMenuDraw(HSD_GObj *gobj, u32 pass);
s32 viewMenuMotion(u8 *arg0, u16 arg1);
s32 viewMenuTexture(char *arg0, u16 arg1);
s32 viewMenuTxg(u8 *p, u16 cmd);
s32 viewRun(s32 arg0);
s32 fightTestRun(u32 arg0);

#endif
