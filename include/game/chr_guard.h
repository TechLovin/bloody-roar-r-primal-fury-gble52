#ifndef GAME_CHR_GUARD_H
#define GAME_CHR_GUARD_H

#include "common.h"
#include "game/pad_input.h"
#include "game/dbg_menu.h"
#include "game/player.h"
#include "game/chr.h"

void chrUpdateGuardFlags(Chr *chr);
s32 chrChooseAction(Chr *arg0, s32 unused1);

#endif
