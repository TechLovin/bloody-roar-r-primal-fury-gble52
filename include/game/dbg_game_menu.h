#ifndef GAME_DBG_GAME_MENU_H
#define GAME_DBG_GAME_MENU_H

#include "common.h"

void assetMakePath(char *path, s32 dir, s32 type, s32 body, s32 no, char *ext);
void packMakePath(char *buf, int mode, int idx, int a, int b, char *name);
void dbgInitGameMenu(s32 stage, s32 type1, s32 type2);
s32 dbgRunGameMenu(s32 page);
void dbgInitViewerMenu(s32 unused0);
s32 dbgRunViewerMenu(s32 page);
s32 dbgRunPadMenu(s32 page);

#endif
