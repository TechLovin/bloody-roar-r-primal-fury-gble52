#ifndef GAME_PAUSE_MENU_H
#define GAME_PAUSE_MENU_H

#include "common.h"
#include "game/dbg_menu.h"
#include "game/select.h"

s32 pauseDebugInit(void);
s32 pauseDebugItem(s32 unused0, u16 item);
s32 pauseScreenItem(void *menuArg, u32 itemNo);
s32 pauseMenuInit(void);
s32 pauseMenuItem(void *menu, u16 item);
s32 trainingMenuInit(void);
void trainingMenuHelp(DbgMenu *menu, s32 action, s32 unused2);

#endif
