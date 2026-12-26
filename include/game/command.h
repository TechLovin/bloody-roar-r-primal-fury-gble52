#ifndef GAME_COMMAND_H
#define GAME_COMMAND_H

#include "common.h"
#include "game/pad_input.h"
#include "game/dbg_menu.h"
#include "game/player.h"
#include "game/chr.h"

void cmdClearStates(ComboState *p);
void cmdClear(Chr *base);
void cmdSetScript(Chr *chr, s32 script);
void cmdUpdate(Chr *chr, int unused1);
void cmdDebugPrint(Chr *chr, s32 unused);

#endif
