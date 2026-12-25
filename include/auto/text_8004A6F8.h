#ifndef AUTO_TEXT_8004A6F8_H
#define AUTO_TEXT_8004A6F8_H

#include "common.h"

typedef struct Fn50F90Obj {
    u32 workFlags;
    s32 unk4;
    s32 state;
    u8 padC[4];
    s32 busyCount;
    s32 *stages;
    s32 *chars;
    s32 stageCount;
    s32 charCount;
    s32 stage;
    s32 unk28;
    u8 pad2C[8];
    s32 decider;
    s32 flags[4];
    s32 decided[4];
    s32 cursor[4];
    s32 color[4];
    s32 memberCount[4];
    s32 members[4][9];
    s32 memberColors[4][9];
} Fn50F90Obj;

extern char *chrNames[];

s32 pauseDebugInit(void);
s32 pauseDebugItem(s32 arg0, u16 arg1);
s32 pauseScreenOpen(s32 arg0);
s32 pauseScreenTask(u8 *arg0, u32 arg1);
s32 pauseScreenItem(void *arg0, u32 arg1);
s32 pauseGameOpen(s32 arg0);
s32 pauseGameTask(u8 *arg0, u32 arg1);
s32 pauseGameItem(s16 *p, u16 arg1);
s32 pauseMenuInit(void);
s32 pauseMenuItem(void *arg0, u16 arg1);
s32 trainingMenuInit(void);
void trainingMenuHelp(u8 *arg0, s32 arg1, s32 arg2);
s32 dbgSelectInit(Fn50F90Obj *obj);
s32 fn_8005082C(s32 unused0, s32 unused1);
s32 dbgSelectUpdate(Fn50F90Obj *obj, s32 arg1);
s32 dbgSelectDraw(int *p, s32 arg1);

#endif
