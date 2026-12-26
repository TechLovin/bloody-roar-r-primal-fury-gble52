#ifndef AUTO_TEXT_80164754_H
#define AUTO_TEXT_80164754_H

#include "common.h"

void perfGraphAddSorted(u32 func, s32 order);
void perfGraphAdd(u32 func);
void perfGraphRemove(u32 func);
void perfGraphDraw(void);

#endif
