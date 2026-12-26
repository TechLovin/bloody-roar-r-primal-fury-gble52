#ifndef AUTO_TEXT_8004A6F8_H
#define AUTO_TEXT_8004A6F8_H

#include "common.h"
#include "auto/text_8000A300.h"
#include "auto/text_80051E30.h"

s32 pauseDebugInit(void);
s32 pauseDebugItem(s32 unused0, u16 item);
s32 pauseScreenItem(void *menuArg, u32 itemNo);
s32 pauseMenuInit(void);
s32 pauseMenuItem(void *menu, u16 item);
s32 trainingMenuInit(void);
void trainingMenuHelp(DbgMenu *menu, s32 action, s32 unused2);

#endif
