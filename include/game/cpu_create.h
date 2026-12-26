#ifndef GAME_CPU_CREATE_H
#define GAME_CPU_CREATE_H

#include "common.h"
#include "game/pad_input.h"
#include "game/dbg_menu.h"
#include "game/player.h"
#include "game/chr.h"
#include "game/cpu.h"

void *cpuCreate(Chr *chr, s32 unused1);
s32 chrGetPadHeld(Chr *chr, s32 unused1);
void fn_80022EEC(Chr *chr, s32 unused);
s32 lcgNext(Cpu *cpu);
s32 cpuRandRange(Cpu *cpu, s32 min, s32 max);

#endif
