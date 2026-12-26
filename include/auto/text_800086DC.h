#ifndef AUTO_TEXT_800086DC_H
#define AUTO_TEXT_800086DC_H

#include "common.h"

int dbgTextInit(int arg0, int max);
void dbgTextExit(void);
void dbgMoveTo(s32 x, s32 y);
void dbgSetY(s32 y);
void dbgSetPos(s32 x, s32 y, s32 restore);
void dbgSetColor(u8 a, u8 b, u8 c, u8 d);
void dbgSetCharSize(f32 a, f32 b);
s32 dbgPrintf(const char *fmt, ...);
s32 dbgPrintfColor(s32 color, const char *fmt, ...);
s32 dbgPrintfSize(const char *fmt, f32 x, f32 y, ...);
s32 dbgPrintfColorSize(s32 color, const char *fmt, f32 x, f32 y, ...);
void dbgTextDraw(void);
void dbgTextReset(void);
void dbgSetupGX(void);

#endif
