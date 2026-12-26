#ifndef GAME_OCHI_PUT_H
#define GAME_OCHI_PUT_H

#include "common.h"
#include "auto/text_8000A300.h"
#include "game/gl_tex.h"
#include "sysdolphin/baselib/cobj.h"
#include "sysdolphin/baselib/gobj.h"
#include "sysdolphin/baselib/jobj.h"
#include "sysdolphin/baselib/tobj.h"

/* The model viewer's menu. */
typedef struct ViewMenu {
    /* 0x00 */ DbgMenu menus[4]; /* model, motion, texture, texture file */
    /* 0x70 */ u8 pad70[0xA8 - 0x70];
    /* 0xA8 */ s32 unkA8;
    /* 0xAC */ HSD_JObj *target; /* the selected joint: drawn, and the camera can follow it */
    /* 0xB0 */ HSD_JObj *jobj;
    /* 0xB4 */ HSD_TObj *tobj; /* the selected texture of the model */
    /* 0xB8 */ Txg *textures; /* the selected texture file */
    /* 0xBC */ s16 page; /* 0: closed, 1 to 4: menus[page - 1], 5: move the model */
    /* 0xBE */ s16 modelNo;
    /* 0xC0 */ s16 bone;
    /* 0xC2 */ s16 axis; /* 0: position, 1: scale, 2: rotation, 3: quaternion */
    /* 0xC4 */ s16 lockCam;
    /* 0xC6 */ s16 motionNo;
    /* 0xC8 */ s16 loop;
    /* 0xCA */ s16 reverse;
    /* 0xCC */ s16 move;
    /* 0xCE */ s16 debug;
    /* 0xD0 */ s16 speed; /* percent */
    /* 0xD2 */ s16 textureNo;
    /* 0xD4 */ u8 padD4[0xEA - 0xD4];
    /* 0xEA */ s16 txgNo;
    /* 0xEC */ s16 group;
    /* 0xEE */ s16 image;
    /* 0xF0 */ s16 palette;
    /* 0xF2 */ u8 padF2[0xFC - 0xF2];
} ViewMenu; /* size: 0xFC */

void viewDrawJoint(HSD_JObj *p);
void viewDrawAxes(void);
void viewDrawGrid(void);
void viewCamUpdate(HSD_GObj *gobj);
void viewCamFree(void);
void viewLightFree(void);
void viewModelLoad(void *arg0, s32 arg1, s32 arg2);
s32 viewMenuModel(ViewMenu *menu, u16 arg1);
void jobjSetupDirtyMtx(HSD_JObj *o);
void viewMenuFree(void *data);
void viewMenuUpdate(HSD_GObj *gobj);
void viewMenuDraw(HSD_GObj *gobj, u32 pass);
s32 viewMenuMotion(ViewMenu *menu, u16 arg1);
s32 viewMenuTexture(ViewMenu *menu, u16 arg1);
s32 viewMenuTxg(ViewMenu *menu, u16 cmd);
s32 viewRun(s32 arg0);
s32 fightTestRun(u32 arg0);

#endif
