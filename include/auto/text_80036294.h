#ifndef AUTO_TEXT_80036294_H
#define AUTO_TEXT_80036294_H

#include "common.h"
#include "auto/text_8003B800.h"
#include "auto/text_8003CC08.h"

void gaugeAdd(Chr *chr, s32 amount);
s32 lifeUpdate(Chr *chr, s32 unused1);
void gaugeAddMiss(Chr *chr, s32 unused1);
void gaugeSetMax(Chr *chr, int unused1);
void lifeRecover(Chr *chr, s32 amount);
void lifePrint(Chr *chr, s32 unused);

#endif
