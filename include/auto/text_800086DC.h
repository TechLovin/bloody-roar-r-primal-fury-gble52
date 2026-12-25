#ifndef AUTO_TEXT_800086DC_H
#define AUTO_TEXT_800086DC_H

#include "common.h"

int dbgTextInit(int arg0, int arg1);
void dbgTextExit(void);
void dbgMoveTo(s32 arg0, s32 arg1);
void dbgSetY(s32 arg0);
void dbgSetPos(s32 arg0, s32 arg1, s32 arg2);
void dbgSetColor(u8 a, u8 b, u8 c, u8 d);
void dbgSetCharSize(f32 a, f32 b);
s32 dbgPrintf(const char *fmt, ...);
s32 dbgPrintfColor(s32 arg0, const char *fmt, ...);
s32 dbgPrintfSize(const char *fmt, f32 x, f32 y, ...);
s32 dbgPrintfColorSize(s32 arg0, const char *fmt, f32 x, f32 y, ...);
void dbgTextDraw(void);
void dbgTextReset(void);
void dbgSetupGX(void);

#endif
