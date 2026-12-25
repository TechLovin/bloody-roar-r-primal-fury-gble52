#ifndef AUTO_TEXT_80051E30_H
#define AUTO_TEXT_80051E30_H

#include "common.h"

typedef struct F5470Obj { u32 workFlags; s32 unk4; s32 state; u8 padC[4]; s32 busyCount; s32 *stages; u32 *chars; s32 stageCount; s32 charCount; s32 stage; s32 unk28; u8 pad2C[8]; s32 decider; s32 flags[4]; s32 decided[4]; s32 cursor[4]; s32 color[4]; s32 memberCount[4]; s32 members[4][9]; s32 memberColors[4][9]; } F5470Obj;
typedef struct F5470Par { u8 pad0[0x148]; u32 flags; u8 pad14C[8]; s32 leftPlayer; s32 rightPlayer; s32 previewWait0; s32 previewWait1; s32 leftWait; s32 rightWait; s32 leftMoveWait; s32 rightMoveWait; } F5470Par;

char *selectCreate(s32 arg0);
s32 selectInit(F5470Obj *obj, F5470Par *par, s32 arg2);
s32 fn_80053D18(s32 unused0, s32 unused1, s32 unused2);
s32 selectOptionShown(void *arg0, s32 idx);
s32 selectUpdate(s32 *a, u8 *b, s32 c);
s32 selectDrawHelp(); /* no parameter list: callers pass different arguments */
void selectCamCreate(void);
void selectCamFree(void);
void selectLightCreate(); /* no parameter list: callers pass different arguments */
void selectLightFree(void);
void selectClearWork(char *a);
void selectInitIcons(u8 *arg0);
s32 selectAnimHidden(); /* no parameter list: callers pass different arguments */
s32 howToLoad(); /* no parameter list: callers pass different arguments */
s32 howToInit(s32 arg0, s32 unused1);
s32 fn_8005A718(s32 unused0, s32 unused1);
s32 fn_8005A720(s32 unused0, s32 unused1);
s32 howToFree(s32 unused0, s32 unused1);
s32 fn_8005A768(void *arg0);

#endif
