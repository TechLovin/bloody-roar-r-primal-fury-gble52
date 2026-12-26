/* 0x80022DCC-0x80022F58. GUESS: file name from the content, the original is unknown; boundaries from constant pools. */
#include "common.h"
#include "game/dbg_text.h"
#include "game/pad_input.h"
#include "game/dbg_menu.h"
#include "game/model.h"
#include "game/motion.h"
#include "game/col_set.h"
#include "game/chr_action.h"
#include "game/cpu_create.h"
#include "game/game.h"
#include "game/edit.h"
#include "game/hit_effect.h"
#include "game/hit.h"
#include "game/dbg_game_menu.h"
#include "game/player_input.h"
#include "game/chr.h"
#include "game/replay_ranking.h"
#include "game/stage.h"
#include "game/main.h"
#include "game/script.h"
#include "game/sound.h"
#include "sysdolphin/baselib/random.h"
#include "string.h"

void *cpuCreate(Chr *chr, s32 unused1) {
    char path[0x100];
    ScrTask *p;

    if (chr->mode != 0) {
        return NULL;
    }
    if (!(chr->chrState & 4)) {
        chr->cpu = NULL;
        assetMakePath(path, 1, chr->type, 0, 0xA, "");
        p = scrCreate(path, 0xB, 0);
        if (p == NULL) {
            return p;
        }
        p->script.threads[1].regs[0] = (s32)chr;
        chr->cpu = (Cpu *) SCR_MAIN(&p->script)->script.globals;
        chr->cpu->seed = HSD_Rand() >> 8;
    }
    if (chr->control != 0) {
        chr->chrState |= 2;
    }
    return chr->cpu;
}

s32 chrGetPadHeld(Chr *chr, s32 unused1) {
    Cpu *cpu = chr->cpu;
    if (cpu == NULL) {
        return padStates[chr->playerId].held;
    }
    if (chr->control == 0) {
        return cpu->keys;
    }
    if (chr->chrState & 0x200000) {
        return 0;
    }
    return cpu->keys;
}

void fn_80022EEC(Chr *chr, s32 unused) {

}

s32 lcgNext(Cpu *cpu) {
    cpu->seed = cpu->seed * 0x41C64E6D + 0x3039;
    return (cpu->seed / 65536) & 0x7FFF;
}

s32 cpuRandRange(Cpu *cpu, s32 min, s32 max) {
    cpu->seed = cpu->seed * 0x41C64E6D + 0x3039;
    return min + ((u32)(((cpu->seed / 65536) & 0x7FFF) * (max - min)) >> 15);
}
