#ifndef AUTO_TEXT_80036294_H
#define AUTO_TEXT_80036294_H

#include "common.h"
#include "auto/text_8003B800.h"
#include "auto/text_8003CC08.h"

void gaugeAdd(Chr *arg0, s32 arg1);
s32 lifeUpdate(Chr *arg0, s32 arg1);
void gaugeAddMiss(Chr *arg0, s32 unused1);
void gaugeSetMax(Chr *arg0, int arg1);
void lifeRecover(Chr *arg0, s32 arg1);
void lifePrint(Chr *arg0, s32 unused);

#endif
