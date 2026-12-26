#ifndef AUTO_TEXT_80036D40_H
#define AUTO_TEXT_80036D40_H

#include "common.h"

void assetMakePath(char *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, char *arg5);
void packMakePath(char *buf, int mode, int idx, int a, int b, char *name);
void dbgInitGameMenu(s32 arg0, s32 arg1, s32 arg2);
s32 dbgRunGameMenu(s32 arg0);
void dbgInitViewerMenu(s32 unused0);
s32 dbgRunViewerMenu(s32 arg0);
s32 dbgRunPadMenu(s32 arg0);

#endif
