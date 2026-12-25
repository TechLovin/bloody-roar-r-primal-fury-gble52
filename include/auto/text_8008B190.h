#ifndef AUTO_TEXT_8008B190_H
#define AUTO_TEXT_8008B190_H

#include "common.h"
#include "sysdolphin/baselib/gobj.h"

void versusTestInit(void);
void versusTestExit(void);
void versusTestCreate(void);
s32 versusTestTask(s32 *arg0, u32 arg1);
void fn_8008B5EC(void);
void versusTestCamCreate(void);
s32 versusTestCamLoad(void);
void versusTestCamUpdate(HSD_GObj *gobj);
void versusTestCamDolly(s32 arg0, s32 arg1, f32 farg0, f32 farg1);
void versusTestCamGetDir(s32 arg0, s32 arg1);
f32 versusTestCamGetDist(s32 arg0);
void versusTestCamApply(s32 o, f32 *p);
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
void versusTestDrawChr(s32 arg0);
void versusTestDrawChrMirror(s32 arg0);
void versusTestDrawName(s32 arg0);
void versusTestDrawNameMirror(s32 arg0);
void versusTestDrawPlate(s32 arg0);
void versusTestDrawPlateMirror(s32 arg0);
void versusTestDrawStage(void);
void versusTestDrawBack(s32 arg0);

#endif
