#ifndef AUTO_TEXT_80164C90_H
#define AUTO_TEXT_80164C90_H

#include "common.h"
#include "auto/text_80164754.h"

void perfUpdateMax(void);
void perfSetGraph(s32 frames, s32 showText, s32 showPeak);
StatNode *perfGetGraph(void);

#endif
