#ifndef GAME_SP_ATTACK_H
#define GAME_SP_ATTACK_H

#include "common.h"
#include "game/player.h"
#include "game/chr.h"

typedef struct CmdEntry {
    /* 0x00 */ u32 flags;
    /* 0x04 */ s16 priority;
    /* 0x06 */ s16 time;
    /* 0x08 */ s16 limit;
    /* 0x0C */ f32 dist;
    /* 0x10 */ s32 steps;
} CmdEntry;
void spAtkUpdate(Chr *p, int unused1);
void chrPrintSpAtk(Chr *chr, s32 unused1);
void chrPrintJpAtk(Chr *chr, s32 unused1);
void chrPrintThrow(Chr *chr, s32 unused1);

#endif
