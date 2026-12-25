#ifndef AUTO_TEXT_8003D61C_H
#define AUTO_TEXT_8003D61C_H

#include "common.h"
#include "auto/text_8003B800.h"


void chrDebugPrint(); /* no parameter list: callers pass different arguments */
void chrFree(Chr *obj);
s32 chrFindOther(Chr *a0, s32 arg1);
s32 chrFindAttacker(Chr *arg0, s32 arg1);
void chrSetEnemy(Chr *arg0, Chr *arg1);
s32 chrCount(s32 unused);

#endif
