#ifndef GAME_CHR_THROW_H
#define GAME_CHR_THROW_H

#include "common.h"
#include "game/player.h"
#include "game/chr.h"

f32 throwGetDistance(Chr *chr, Chr *other);
void throwUpdate(Chr *self, s32 unused);

#endif
