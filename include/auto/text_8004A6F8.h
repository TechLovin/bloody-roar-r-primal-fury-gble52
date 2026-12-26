#ifndef AUTO_TEXT_8004A6F8_H
#define AUTO_TEXT_8004A6F8_H

#include "common.h"
#include "auto/text_80051E30.h"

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
s32 dbgSelectInit(); /* no parameter list: its caller passes a second argument */
s32 fn_8005082C(s32 unused0, s32 unused1);
s32 dbgSelectUpdate(SelectWork *obj, s32 arg1);
s32 dbgSelectDraw(SelectWork *obj, s32 arg1);

extern char lbl_801FE2F0[4];
extern char lbl_801FE2F4[4];
extern char lbl_801FE2F8[4];
extern char lbl_801FE2FC[4];

#endif
