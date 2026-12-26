#ifndef GAME_GAUGE_H
#define GAME_GAUGE_H

#include "common.h"
#include "game/player.h"
#include "game/chr.h"

void gaugeAdd(Chr *chr, s32 amount);
s32 lifeUpdate(Chr *chr, s32 unused1);
void gaugeAddMiss(Chr *chr, s32 unused1);
void gaugeSetMax(Chr *chr, int unused1);
void lifeRecover(Chr *chr, s32 amount);
void lifePrint(Chr *chr, s32 unused);

#endif
