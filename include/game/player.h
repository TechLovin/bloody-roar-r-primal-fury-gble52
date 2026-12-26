#ifndef GAME_PLAYER_H
#define GAME_PLAYER_H

#include "common.h"
#include "game/model.h"

 /* 0x82C */


void playerLose(struct Player *p, s32 noContinue);
void playerLeave(struct Player *player, s32 gameOver);
void playerDraw(struct Player *p, int unused1);
void playerUpdate(struct Player *p, s32 unused1);

#endif
