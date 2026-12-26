#ifndef AUTO_TEXT_8004A6F8_H
#define AUTO_TEXT_8004A6F8_H

#include "common.h"
#include "auto/text_8000A300.h"
#include "auto/text_80051E30.h"

s32 pauseDebugInit(void);
s32 pauseDebugItem(s32 arg0, u16 arg1);
s32 pauseScreenItem(void *arg0, u32 arg1);
s32 pauseMenuInit(void);
s32 pauseMenuItem(void *arg0, u16 arg1);
s32 trainingMenuInit(void);
void trainingMenuHelp(DbgMenu *menu, s32 arg1, s32 arg2);

#endif
