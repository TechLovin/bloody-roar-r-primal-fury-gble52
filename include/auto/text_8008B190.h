#ifndef AUTO_TEXT_8008B190_H
#define AUTO_TEXT_8008B190_H

#include "common.h"
#include "sysdolphin/baselib/cobj.h"
#include "sysdolphin/baselib/gobj.h"

/* User data of the free camera in the model viewer and the versus test. */
typedef struct DebugCam {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s16 mode; /* 1: orbit, 2: track, 3: dolly, 4: zoom, 5: roll, 6: reset */
    /* 0x08 */ Vec eye;
    /* 0x14 */ Vec interest;
    /* 0x20 */ f32 speed; /* part of the way the camera moves in a frame */
    /* 0x24 */ f32 fov;
    /* 0x28 */ f32 roll;
} DebugCam; /* size: 0x2C */

void versusTestInit(void);
void versusTestExit(void);
void versusTestCreate(void);
s32 versusTestTask(s32 *task, u32 msg);
void fn_8008B5EC(void);
void versusTestCamCreate(void);
HSD_CObj *versusTestCamLoad(void);
void versusTestCamUpdate(HSD_GObj *gobj);
void versusTestCamDolly(HSD_CObj *cobj, DebugCam *cam, f32 dx, f32 dy);
void versusTestCamGetDir(DebugCam *cam, Vec *dir);
f32 versusTestCamGetDist(DebugCam *cam);
void versusTestCamApply(HSD_CObj *o, DebugCam *cam);
void *versusTestCamFree(void);
void versusTestCamFreeData(void *data);
void versusTestGridCreate(void);
void fn_8008C3C8(HSD_GObj *unused0);
void versusTestGridDraw(HSD_GObj *unused0, u32 unused1);
void *versusTestGridFree(void);
void versusTestEditChr1(void);
void versusTestEditChr2(void);
void versusTestEditName1(void);
void versusTestEditName2(void);
void versusTestEditPlate1(void);
void versusTestEditPlate2(void);
void versusTestDrawChr(s32 side);
void versusTestDrawChrMirror(s32 side);
void versusTestDrawName(s32 side);
void versusTestDrawNameMirror(s32 side);
void versusTestDrawPlate(s32 side);
void versusTestDrawPlateMirror(s32 side);
void versusTestDrawStage(void);
void versusTestDrawBack(s32 halves);
void versusTestCamGetUp(DebugCam *cam, void *up);
void versusTestCamGetRight(DebugCam *cam, void *right);

#endif
