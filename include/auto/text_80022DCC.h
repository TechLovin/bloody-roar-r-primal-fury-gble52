#ifndef AUTO_TEXT_80022DCC_H
#define AUTO_TEXT_80022DCC_H

#include "common.h"
#include "auto/text_8000984C.h"
#include "auto/text_8000A300.h"
#include "auto/text_8003B800.h"
#include "auto/text_8003CC08.h"
#include "auto/text_800813F0.h"

void *cpuCreate(Chr *arg0, s32 unused1);
s32 chrGetPadHeld(Chr *arg0, s32 arg1);
void fn_80022EEC(Chr *arg0, s32 unused);
s32 lcgNext(Cpu *cpu);
s32 cpuRandRange(Cpu *cpu, s32 arg1, s32 arg2);

#endif
