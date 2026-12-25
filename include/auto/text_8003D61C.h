#ifndef AUTO_TEXT_8003D61C_H
#define AUTO_TEXT_8003D61C_H

#include "common.h"

void chrDebugPrint(); /* no parameter list: callers pass different arguments */
s32 chrFindOther(s32 a0, s32 arg1);
s32 chrFindAttacker(u32 arg0, s32 arg1);
void chrSetEnemy(void *arg0, void *arg1);
s32 chrCount(s32 unused);

#endif
