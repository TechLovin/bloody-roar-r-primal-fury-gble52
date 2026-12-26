#ifndef AUTO_TEXT_8004FA64_H
#define AUTO_TEXT_8004FA64_H

#include "common.h"
#include "auto/text_80051E30.h"

s32 dbgSelectInit(); /* no parameter list: its caller passes a second argument */
s32 fn_8005082C(s32 unused0, s32 unused1);
s32 dbgSelectUpdate(SelectWork *obj, s32 unused1);
s32 dbgSelectDraw(SelectWork *obj, s32 unused1);

extern char *chrNames[18];

#endif
