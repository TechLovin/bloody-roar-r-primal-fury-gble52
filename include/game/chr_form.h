#ifndef GAME_CHR_FORM_H
#define GAME_CHR_FORM_H

#include "common.h"
#include "game/pad_input.h"
#include "game/dbg_menu.h"
#include "game/player.h"
#include "game/chr.h"

extern s32 chrAutoGuardCount;

void chrSetForm(Chr *self, s32 formId);
void chrEndBeast(Chr *p, s32 a, s32 b);
s32 chrCanAutoGuard(Chr *chr);

#endif
