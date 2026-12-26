#ifndef GAME_MAIN_H
#define GAME_MAIN_H

#include "common.h"
#include "game/dbg_menu.h"

void optionsInit(struct Options *options);
void optionsApply(struct Options *options);
void saveDataInitHeader(DbgOptions *options);

#endif
