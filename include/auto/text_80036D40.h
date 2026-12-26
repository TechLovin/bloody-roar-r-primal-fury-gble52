#ifndef AUTO_TEXT_80036D40_H
#define AUTO_TEXT_80036D40_H

#include "common.h"

void assetMakePath(char *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, char *arg5);
void packMakePath(char *buf, int mode, int idx, int a, int b, char *name);
void dbgInitGameMenu(s32 arg0, s32 arg1, s32 arg2);
s32 dbgRunGameMenu(s32 arg0);
s32 dbgGameMenu0(void *arg0, u16 arg1);
s32 dbgGameMenu1(u8 *arg0, u16 arg1);
void dbgInitViewerMenu(s32 unused0);
s32 dbgRunViewerMenu(s32 arg0);
s32 dbgViewerMenu(u8 *arg0, u32 arg1);
s32 dbgViewerMenuItem(char *p, u16 cmd);
s32 dbgRunPadMenu(s32 arg0);
s32 dbgPadMenuItem(u8 *arg0, u16 arg1);

#endif
