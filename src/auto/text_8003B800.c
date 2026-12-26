/* 0x8003B800-0x8003D61C. Original file name unknown; boundaries from constant pools. */
#include "common.h"
#include "auto/text_8000984C.h"
#include "auto/text_8000EBC4.h"
#include "auto/text_80010120.h"
#include "auto/text_8001BE98.h"
#include "auto/text_8001E430.h"
#include "auto/text_80022F58.h"
#include "auto/text_800315DC.h"
#include "auto/text_80036294.h"
#include "auto/text_80036D40.h"
#include "auto/text_800393D8.h"
#include "auto/text_8003A81C.h"
#include "auto/text_8003B800.h"
#include "auto/text_8003DD68.h"
#include "auto/text_800415EC.h"
#include "auto/text_80041CD8.h"
#include "auto/text_8006BEF8.h"
#include "auto/text_8008DFB4.h"
#include "game/d_put.h"
#include "game/gl_shad.h"
#include "stdio.h"
#include "string.h"

static char lbl_8017ED68[252] = {
    102, 108, 97, 103, 37, 120, 32, 105, 100, 37, 100, 32, 115, 116, 101, 112, 37, 100, 32, 109,
    111, 100, 101, 37, 100, 10, 0, 0, 119, 105, 110, 37, 100, 32, 99, 112, 117, 95, 119, 105, 110,
    37, 100, 32, 116, 111, 116, 97, 108, 95, 119, 105, 110, 37, 100, 32, 109, 97, 120, 95, 119,
    105, 110, 37, 100, 10, 0, 0, 112, 101, 114, 102, 101, 99, 116, 37, 100, 32, 116, 111, 116, 97,
    108, 95, 109, 97, 116, 99, 104, 37, 100, 10, 32, 99, 111, 110, 116, 95, 99, 110, 116, 37, 100,
    10, 0, 0, 0, 0, 114, 111, 117, 110, 100, 95, 116, 105, 109, 101, 37, 100, 32, 99, 112, 117, 95,
    116, 105, 109, 101, 37, 100, 10, 0, 0, 0, 0, 32, 32, 32, 32, 80, 82, 69, 83, 83, 32, 83, 84,
    65, 82, 84, 0, 67, 72, 65, 76, 76, 69, 78, 71, 69, 82, 0, 0, 67, 72, 65, 77, 80, 73, 79, 78,
    32, 49, 32, 87, 73, 78, 0, 0, 67, 72, 65, 77, 80, 73, 79, 78, 32, 37, 100, 32, 87, 73, 78, 83,
    0, 0, 0, 0, 83, 80, 69, 67, 73, 65, 76, 32, 83, 84, 65, 71, 69, 0, 0, 0, 70, 73, 78, 65, 76,
    32, 83, 84, 65, 71, 69, 0, 83, 84, 65, 71, 69, 32, 37, 100, 0, 0, 0, 0, 70, 73, 71, 72, 84, 32,
    37, 100, 0, 0, 0, 0,
};
static char lbl_801FE108 = 63;

void playerStartGame(Player *p, int arg1) {
    p->playTime = 0;
    p->stateTime = 0;
    p->creditCount = 1;
    p->unk24 = 0;
    p->unk20 = 0;
    p->unk24 = 0;
    p->fighter = 0;
    p->opponentIndex = 0;
    p->keptDamage = 0;
    p->keptForm = 0;
    p->keptBeast = 0x1E00;
    p->bestStreak = 0;
    p->winStreak = 0;
    p->unk40 = 0;
    p->cpuWins = 0;
    p->wins = 0;
    p->fightCount = 0;
    p->straightWins = 0;
    p->continueCount = 0;
    p->totalTime = 0;
    p->fightTime = 0;
    opponentsInit(p, arg1);
}

void playerDrawWins(Player *p, s32 arg1, s32 arg2, s32 arg3) {
    char buf[256];
    char *str = lbl_8017ED68;
    s32 n;
    s32 t;
    u16 flags = p->flags;
    if (!(flags & 0x20)) {
        if (!(flags & 4)) {
            if (gameWork.mode == 2) {
                textPutFlagsOr(1);
                textPutColor(0xFF8020FF);
                textPutSize(0xE, 0xE);
                textPutPos(arg1, arg2);
                textPutString(str + 0x98);
                textPutFlagsAnd(-2);
            }
        } else {
            t = p->winStreak;
            n = t;
            if (t != 0) {
                if (n > 999) {
                    n = 999;
                }
                if (n == 1) {
                    sprintf(buf, str + 0xA4);
                } else {
                    sprintf(buf, str + 0xB4, n);
                }
                textPutFlagsOr(1);
                textPutColor(0xFF8020FF);
                textPutSize(0xE, 0xE);
                textPutPos(arg1, arg2);
                textPutString(buf);
                textPutFlagsAnd(-2);
            }
        }
    }
}

void playerDrawStage(Player *player, s32 arg1, s32 arg2, s32 arg3) {
    char buf[256];
    char *str = lbl_8017ED68;
    s32 n = gameWork.fightNo + 1;
    FightWork *p = gameWork.fight;
    s32 st;
    if (p == NULL) {
        return;
    }
    st = p->state;
    if (player->flags & 0x20) {
        return;
    }
    switch (st) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        break;
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
        return;
    }
    switch (gameWork.mode) {
    case 2:
    case 6:
    case 9:
        if (opponentIsSpecial()) {
            sprintf(buf, str + 0xC8);
            textPutFlagsOr(1);
            textPutColor(0x40FF40FF);
            textPutSize(0xE, 0xE);
            textPutPos(arg1, arg2);
            textPutString(buf);
            textPutFlagsAnd(-2);
            return;
        }
        if (opponentIsFinal()) {
            sprintf(buf, str + 0xD8);
            textPutFlagsOr(1);
            textPutColor(0x40FF40FF);
            textPutSize(0xC, 0xE);
            textPutPos(arg1, arg2);
            textPutString(buf);
            textPutFlagsAnd(-2);
            return;
        }
        sprintf(buf, str + 0xE4, n);
        break;
    case 3:
    case 7:
    case 8:
        sprintf(buf, str + 0xF0, n);
        break;
    case 5:
        sprintf(buf, str + 0xE4, n);
        break;
    case 0:
    case 1:
    case 4:
    case 10:
    case 11:
    case 12:
    case 13:
        return;
    }
    textPutFlagsOr(1);
    textPutColor(0x40FF40FF);
    textPutSize(0xE, 0xE);
    textPutPos(arg1, arg2);
    textPutString(buf);
    textPutFlagsAnd(-2);
}

static char lbl_8017EF04[22] = "             %2d\"%02d";
static char lbl_8017EF1C[84] = {
    32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 37, 50, 100, 39, 37, 48, 50, 100, 34, 37, 48, 50, 100,
    0, 67, 79, 78, 84, 73, 78, 85, 69, 63, 32, 37, 100, 0, 0, 0, 0, 80, 76, 69, 65, 83, 69, 32, 87,
    65, 73, 84, 0, 71, 65, 77, 69, 32, 79, 86, 69, 82, 0, 0, 0, 65, 87, 65, 73, 84, 73, 78, 71, 32,
    67, 72, 65, 76, 76, 69, 78, 71, 69, 82, 0,
};

void playerDrawTime(Player *p, s32 arg1, s32 arg2, s32 arg3) {
    char buf[256];
    s32 t;
    s32 total;
    s32 hund;
    s32 secs;
    s32 mins;
    s32 st;
    FightWork *fight;

    if (p->flags & 0x20) {
        return;
    }
    if (gameWork.phase == 6) {
        return;
    }
    playerDrawStage(p, arg1, arg2, 0);
    if (opponentIsSpecial()) {
        return;
    }
    if (gameWork.mode == 2) {
        return;
    }
    if (gameWork.mode == 5) {
        return;
    }
    if (gameWork.mode == 9) {
        return;
    }
    fight = gameWork.fight;
    if (fight == NULL) {
        return;
    }
    st = fight->state;
    switch (st) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        break;
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
        return;
    }
    t = p->totalTime;
    if ((u32)t != 0) {
        hund = t % 60 * 100 / 60;
        total = t / 60;
        secs = total % 60;
        total = total / 60;
        mins = total;
        if (total == 0) {
            sprintf(buf, lbl_8017EF04, secs, hund);
        } else {
            if (total > 99) {
                hund = 99;
                mins = 99;
                secs = 59;
            }
            sprintf(buf, lbl_8017EF1C, mins, secs, hund);
        }
        textPutColor(-1);
        textPutSize(0xE, 0xE);
        textPutPos(arg1, arg2);
        textPutString(buf);
    }
}

#pragma push
#pragma opt_common_subs off
void playerDrawStatus(Player *p, int arg1, int arg2) {
    char *f = lbl_8017ED68;
    GSt *g = &gameWork;
    char buf2[0x100];
    char buf[0x100];
    s32 x, y;
    s32 t;
    s32 n;
    s32 late;
    s32 mode;
    if (g->f14 != 0 && pauseState[0] != 0xF) {
    if (p->index == 0) { x = 0x18; y = 0x1c; } else { x = 0x178; y = 0x1c; }
    mode = p->state;
    if (arg1 != 0) {
        switch (mode) {
        case 2:
            if (gameCountPlayers(0) != 1) mode = 1;
            break;
        case 0:
        case 1:
        case 3:
            mode = 1;
            break;
        }
    }
    n = p->stateTime;
    t = n % 60;
    late = t > 30;
    if (t <= 30) {
        switch (g->f14) {
        case 0: case 1: case 2: case 3: case 5: case 6:
            break;
        case 4:
            switch (mode) {
            case 1:
                if (g->mode == 2) {
                    textPutFlagsOr(1); textPutColor(0xFF8020FF); textPutSize(14, 14); textPutPos(x, y);
                    textPutString(f + 0x1DC); textPutFlagsAnd(-2);
                }
                break;
            case 2:
                if (gameCountPlayers(0) == 1) {
                    playerDrawTime(p, x, y, 0);
                } else {
                    n = p->wins - p->cpuWins;
                    if (n < 0) n = 0;
                    if (n > 9999) n = 9999;
                    if (n > 0) {
                        if (n == 1) sprintf(buf2, f + 0x134);
                        else sprintf(buf2, f + 0x140, n);
                        textPutFlagsOr(1); textPutColor(0xC0C040FF); textPutSize(14, 14); textPutPos(x, y);
                        textPutString(buf2); textPutFlagsAnd(-2);
                    }
                }
                break;
            case 0:
                if (g->mode == 2) {
                    textPutFlagsOr(1); textPutColor(0xC0C040FF); textPutSize(14, 14); textPutPos(x, y);
                    textPutString(f + 0x88); textPutFlagsAnd(-2);
                }
                break;
            case 3:
                if (n >= 0) {
                    textPutFlagsOr(1); textPutColor(0xC0C040FF); textPutSize(14, 14); textPutPos(x, y);
                    textPutString(f + 0x88); textPutFlagsAnd(-2);
                }
                break;
            }
            break;
        }
    }
    if (late != 0) {
        switch (g->f14) {
        case 0: case 1: case 2: case 3: case 5: case 6:
            break;
        case 4:
            switch (mode) {
            case 0:
                if (g->mode == 2) {
                    if (p->flags & 0x10) {
                        textPutFlagsOr(1); textPutColor(0xFF4040FF); textPutSize(14, 14); textPutPos(x, y);
                        textPutString(f + 0x1E8); textPutFlagsAnd(-2);
                    } else {
                        textPutFlagsOr(1); textPutColor(0xFF8020FF); textPutSize(14, 14); textPutPos(x, y);
                        textPutString(f + 0x1F4); textPutFlagsAnd(-2);
                    }
                }
                break;
            case 1:
                if (g->mode == 2) {
                    textPutFlagsOr(1); textPutColor(0xFF8020FF); textPutSize(14, 14); textPutPos(x, y);
                    textPutString(f + 0x1DC); textPutFlagsAnd(-2);
                }
                break;
            case 2:
                if (gameCountPlayers(0) == 1) playerDrawTime(p, x, y, 0);
                else playerDrawWins(p, x, y, 0);
                break;
            case 3:
                n = p->stateTime;
                if (n >= 0) {
                    sprintf(buf, f + 0x1CC, n / 114);
                    textPutFlagsOr(1); textPutColor(0xFF8020FF); textPutSize(14, 14); textPutPos(x, y);
                    textPutString(buf); textPutFlagsAnd(-2);
                }
                break;
            }
            break;
        }
    }
    }
}
#pragma pop

void playerJoin(Player *p, int arg1) {
    GSt *g = &gameWork;
    if (p->state != 2) {
        fn_80021D74(p, 0);
        p->flags |= 2;
        p->flags &= ~0x40;
        if (arg1 == 0) {
            sndRequest(0x300, 6, 0x7F00, 0);
        }
        if (g->phase == 0) {
            gameSetWinner(p, 0);
        }
        if (g->fightNo != 0) {
            p->flags |= 8;
        }
        p->state = 1;
        if (!(g->flags & 2)) {
            p->state = 2;
        }
        playerStartGame(p, arg1);
        gameGotoSelect(p->index, 0);
    }
}

void playerContinue(Player *p, s32 arg1) {
    GSt *g = &gameWork;
    if (p->state != 2) {
        s32 t;
        fn_80021D74(p, 1);
        recordAddUse(p, arg1);
        sndRequest(0x300, 6, 0x7F00, 0);
        p->state = 1;
        if (!(g->flags & 2)) {
            p->state = 2;
        }
        t = p->totalTime;
        p->stateTime = 0;
        p->bestStreak = 0;
        p->winStreak = 0;
        p->unk40 = 0;
        p->cpuWins = 0;
        p->wins = 0;
        p->fightCount = 0;
        p->straightWins = 0;
        p->continueCount = p->continueCount + 1;
        p->totalTime = 0;
        p->fightTime = 0;
        p->creditCount = p->creditCount + 1;
        p->totalTime = t;
        gameGotoSelect(p->index, 0);
        if (gameCountPlayers(1) < 2) {
            cpuAddLevel(-0x14, 1);
        }
    }
}

void playerLose(Player *p, s32 arg1) {
    s32 r;
    s16 st = p->state;
    GSt *g = &gameWork;
    if (st != 0 && st != 3) {
        switch (g->mode) {
        case 2:
            r = rankingFind(p, 1);
            if (optionData.initials[0] == 0) {
                if (r >= 0) {
                    rankingInsert(r, p, (u8 *) &lbl_801FE108, 1);
                }
            } else if (r >= 0) {
                rankingInsert(r, p, (u8 *)optionData.initials, 1);
            }
            /* fallthrough */
        case 6:
        case 9:
            switch (arg1) {
            case 0:
                p->state = 3;
                p->stateTime = -1;
                if (gameCountPlayers(0) != 0) {
                    p->stateTime = 0x474;
                }
                break;
            case 1:
                playerLeave(p, 1);
                break;
            }
            break;
        case 5:
            p->state = 2;
            p->stateTime = 0;
            gameGotoGameOver(1);
            break;
        case 0: case 1: case 3: case 4: case 7: case 8:
        case 10: case 11: case 12: case 13:
            break;
        }
    }
}

void playerLeave(Player *player, s32 arg1) {
    Player *p = player;
    if (p->state != 0) {
        recordAddUse(player, arg1);
        recordEndGame(player, arg1);
        p->flags &= 1;
        p->state = 0;
        p->stateTime = 0;
        if (arg1 != 0) {
            p->flags |= 0x10;
            if (gameCountJoined(0) == 0) {
                gameGotoGameOver(1);
            }
        }
    }
}

void playerDraw(Player *p, int arg1) {
    GSt *g = &gameWork;
    s32 pad[2];
    if (p->flags & 1) {
        if ((g->flags & 1) || ((p->state != 3) && (gameCountContinue(0) == 1)) || (opponentIsSpecial() != 0) || (opponentsAreFinished() != 0)) {
            playerDrawStatus(p, 1, arg1);
            return;
        }
        playerDrawStatus(p, 0, arg1);
    }
}

void playerUpdate(Player *p, s32 unused1) {
    GSt *g = &gameWork;
    s32 idx = p->index;
    u16 fl;

    if (!(p->flags & 1)) {
        return;
    }
    if (g->flags & 0x40) {
        return;
    }
    switch (p->state) {
    case 0:
        p->stateTime++;
        if ((p->flags & 0x10) && p->stateTime >= 0xB4) {
            p->flags &= ~0x10;
        }
        if (gameCountContinue(0) == 1) {
            return;
        }
        if (pauseState[0] != 0) {
            return;
        }
        if (g->flags & 1) {
            return;
        }
        if (g->phase == 0) {
            if (!(padStates[idx].pressed & 0x1100)) {
                return;
            }
            gameApplyOptions(&optionData);
        } else {
            if (!(padStates[idx].pressed & 0x1000)) {
                return;
            }
        }
        switch (g->mode) {
        case 2:
            if (opponentIsSpecial() == 0 && opponentsAreFinished() == 0) {
                playerJoin(p, 0);
            }
            break;
        case 3:
            playerJoin(p, 0);
            playerJoin(&g->players[p->index ^ 1], 1);
            break;
        case 4:
            if (g->phase == 0) {
                playerJoin(p, 0);
            }
            break;
        case 5:
            if (g->phase == 0) {
                playerJoin(p, 0);
            }
            break;
        case 6:
            if (g->phase == 0) {
                playerJoin(p, 0);
            }
            break;
        case 7:
            if (g->phase == 0) {
                playerJoin(p, 0);
            }
            break;
        case 8:
            playerJoin(p, 0);
            playerJoin(&g->players[p->index ^ 1], 1);
            break;
        case 9:
            if (g->phase == 0) {
                playerJoin(p, 0);
            }
            break;
        case 13:
            gameEnd(0);
            sysWork.sysMode = 5;
            break;
        case 0:
        case 1:
        case 10:
        case 11:
        case 12:
            break;
        }
        break;
    case 1:
        if (g->flags & 2) {
            p->stateTime++;
            break;
        }
        p->state = 2;
    case 2:
        if (g->phase == 3) {
            p->playTime++;
        }
        p->stateTime++;
        break;
    case 3:
        if (g->mode != 2 && g->mode != 6 && g->mode != 9) {
            playerLeave(p, 1);
            break;
        }
        if (opponentsAreFinished() != 0) {
            playerLeave(p, 1);
            break;
        }
        if (p->stateTime < 0) {
            break;
        }
        if (pauseState[0] != 0) {
            break;
        }
        if (g->flags & 1) {
            break;
        }
        fl = padStates[idx].pressed;
        if (fl & 0x100) {
            p->stateTime = p->stateTime / 0x72 * 0x72;
        }
        if (p->stateTime < 0x460 && (fl & 0x1000)) {
            playerContinue(p, 0);
            break;
        }
        if (p->stateTime != 0) {
            p->stateTime--;
        }
        if (p->stateTime % 0x72 == 0x71) {
            sndRequest(0x300, 4, 0x7F00, 0);
        }
        if (p->stateTime == 0) {
            playerLeave(p, 1);
        }
        break;
    case 4:
        p->stateTime--;
        if (p->stateTime == 0) {
            playerLeave(p, 0);
        }
        break;
    }
}

void chrInitWork(Chr *p, Player *player, ScrTask *script, s32 unused3) {
    p->chrState = 1;
    p->step = 0;
    p->mode = 0;
    p->form = 0;
    p->unk28 = 0x64;
    p->player = NULL;
    p->script = script;
    p->enemyScript = NULL;
    p->enemy = NULL;
    p->cpu = NULL;
    if (player != NULL) {
        p->index = player->index;
        p->mode = player->mode;
        p->control = player->control;
        p->playerId = player->index;
        p->type = player->chr;
        p->body = player->color;
        p->chrFlags = player->chrFlags;
        p->unk28 = player->life;
        p->player = player;
    }
    p->forms[0].model = NULL;
    p->forms[0].hitSetA = NULL;
    p->forms[0].hitSetB = NULL;
    p->forms[0].bodySet = NULL;
    p->forms[0].unk8 = 0;
    p->forms[0].motion = NULL;
    p->forms[1].model = NULL;
    p->forms[1].hitSetA = NULL;
    p->forms[1].hitSetB = NULL;
    p->forms[1].bodySet = NULL;
    p->forms[1].unk8 = 0;
    p->forms[1].motion = NULL;
    p->forms[2].model = NULL;
    p->forms[2].hitSetA = NULL;
    p->forms[2].hitSetB = NULL;
    p->forms[2].bodySet = NULL;
    p->forms[2].unk8 = 0;
    p->forms[2].motion = NULL;
    p->forms[3].model = NULL;
    p->forms[3].hitSetA = NULL;
    p->forms[3].hitSetB = NULL;
    p->forms[3].bodySet = NULL;
    p->forms[3].unk8 = 0;
    p->forms[3].motion = NULL;
    p->formFlags = 0;
    p->curForm = NULL;
    p->model = NULL;
    p->motion = NULL;
}

void *chrCreateForPlayer(Player *player, s32 arg1) {
    u8 sp10[0x100];
    Chr *r31;
    ScrTask *r30;
    assetMakePath((char *) sp10, 1, player->chr, 0, 0, "");
    if (player->chr == 0) {
        return NULL;
    }
    switch (player->index) {
    case 0:
        assetSetDefaultFlags(0x04002000);
        break;
    case 1:
        assetSetDefaultFlags(0x08002000);
        break;
    case 2:
        assetSetDefaultFlags(0x10002000);
        break;
    case 3:
        assetSetDefaultFlags(0x20002000);
        break;
    }
    r30 = scrCreate((s32) sp10, 0xD, 0);
    assetSetDefaultFlags(0);
    if (r30 == NULL) {
        return r30;
    }
    r31 = (Chr *)SCR_MAIN(&r30->script)->script.globals;
    memset(r31, 0, sizeof(Chr));
    gameWork.chrs[player->index] = r31;
    player->fighter = r31;
    chrInitWork(r31, player, r30, arg1);
    return r30;
}

void *chrCreate(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    u8 sp24[0x100];
    Chr *r24;
    ScrTask *r23;
    assetMakePath((char *) sp24, 1, arg2, 0, 0, "");
    if (arg2 == 0) {
        return NULL;
    }
    switch (arg0) {
    case 0:
        assetSetDefaultFlags(0x04002000);
        break;
    case 1:
        assetSetDefaultFlags(0x08002000);
        break;
    case 2:
        assetSetDefaultFlags(0x10002000);
        break;
    case 3:
        assetSetDefaultFlags(0x20002000);
        break;
    }
    r23 = scrCreate((s32) sp24, 0xD, 0);
    assetSetDefaultFlags(0);
    if (r23 == NULL) {
        return r23;
    }
    r24 = (Chr *)SCR_MAIN(&r23->script)->script.globals;
    memset(r24, 0, sizeof(Chr));
    gameWork.chrs[arg0] = r24;
    chrInitWork(r24, 0, r23, 0);
    r24->index = arg0;
    r24->mode = arg6;
    r24->control = arg1;
    r24->playerId = arg0;
    r24->type = arg2;
    r24->body = arg3;
    r24->chrFlags = arg4;
    r24->unk28 = arg5;
    return r23;
}

void chrInitRound(Chr *p, s32 arg1) {
    if (arg1 == 0) {
        p->form = 0;
    } else if (p->effectFlags & 0x8000) {
        if (p->form / 16 == 3) {
            chrEndBeast(p, 0x33, 0);
        } else {
            p->pendingBeast = 0;
            p->beast = 0;
            p->form = 0;
        }
    }
    p->chrState &= 0x206007;
    inputInit(p, arg1);
    chrClearState(p, arg1);
    lifeInit(p, arg1);
    chrInitHit(p, arg1);
    cpuCreate(p, arg1);
    if (!(p->chrState & 4)) {
        cmdSetScript(p, 0);
        cmdSetList(p, 0);
        p->loseCount = 0;
        if (gameWork.mode == 8 || gameWork.mode == 9) {
            p->loseCount = gameWork.players[p->index].loseCount;
        }
    }
    moveInit(p, arg1);
    if (p->form / 16 == 3) {
        chrEndBeast(p, 0x33, 0);
    } else {
        chrSetForm(p, -1);
    }
    if (p->loseCount + 1 >= gameWork.winsNeeded) {
        p->chrState |= 0x4000;
    }
    p->rateFrom = 0.0f;
    p->rateTo = 0.0f;
    p->rateScale = 0.0f;
    p->trailKind = -1;
    p->trailStart = -1;
    p->trailEnd = -1;
    p->trailLength = -1;
    p->voice = -1;
    p->voiceTime = -1;
    p->damageVoice = -1;
    p->attackVoice = -1;
    p->attackVoiceTime = 0;
    p->chrState |= 4;
}

void chrUpdateInput(Chr *arg0) {
    Model *p;
    int i;
    for (i = 0; i < 4; i++) {
        p = arg0->forms[i].model;
        if (p != NULL) {
            p->flags |= 1;
        }
    }
    moveUpdateTarget(arg0, 0);
    inputUpdate(arg0, chrGetPadHeld(arg0, 0));
    inputUpdateTimers(arg0, 0);
    inputUpdateHistory(arg0, 0);
    chrUpdateInputTimers(arg0, 0);
    cmdUpdate(arg0, 0);
    spAtkUpdate(arg0, 0);
    chrCheckGround(arg0, 0);
    arg0->chrState &= ~0x200;
}

void chrUpdateAction(Chr *arg0) {
    s32 temp_r31;
    s32 temp_r30;

    temp_r30 = arg0->stateFlags;
    chrCheckRingOut(arg0, 0);
    throwUpdate(arg0, 0);
    temp_r31 = lifeUpdate(arg0, 0);
    moveUpdateTurn(arg0, 0);
    chrUpdateEnemyFlags(arg0, 0);
    chrDecideAction(arg0, 0);
    chrPlayDamageVoice(arg0, temp_r30, temp_r31);
}

void chrUpdateMotion(Chr *arg0) {
    chrUpdateTimers(arg0, 0);
    gaugeAddMiss(arg0, 0);
    moveUpdateSpeed(arg0, 0);
    moveUpdateJump(arg0, 0);
    moveApply(arg0, 0);
    arg0->chrState &= ~0x400;
}

void chrUpdateModel(Chr *p, s32 arg1) {
    s16 var_r4;
    if (arg1 == 0) {
        modelUpdate(p->model);
        moveStoreDelta(p, 0);
        chrEnableCollision(p, 0);
    } else {
        *(u32 *) p->model &= ~1;
        var_r4 = 0;
        switch (p->index) {
        case 0: var_r4 = dbgOptions[0x14 / 2]; break;
        case 1: var_r4 = dbgOptions[0x16 / 2]; break;
        case 2: var_r4 = dbgOptions[0x18 / 2]; break;
        case 3: var_r4 = dbgOptions[0x1A / 2]; break;
        }
        if (!(var_r4 & 1)) {
            *(u32 *) p->model |= 1;
        }
        if (p->moveSetFlags & 2) {
            *(u32 *) p->model |= 1;
        }
        if (p->effectFlags & 0x400) {
            *(u32 *) p->model |= 1;
        }
    }
}

void chrUpdateContact(Chr *a) {
    extern void moveSnapToEnemy();
    Chr *b = a->enemy;
    if (b != 0 && b->model != NULL) {
        if (!(a->chrState & 0x400) && !(b->chrState & 0x400)) {
            a->chrState |= 0x400;
            a->enemy->chrState |= 0x400;
            moveCheckLanding(a, 0);
            moveCheckLanding(a->enemy, 0);
            moveSnapToEnemy(a, 0);
            moveSnapToEnemy(a->enemy, 0);
            hitUpdate(a, 0);
            bodyPushApart(a, 0);
            wallUpdate(a, 0);
            if (a->actionFlags & 0x100) {
                if (!(a->damageFlags & 0x80000000)) {
                    a->damageFlags |= 0x80000000;
                }
            } else if (a->damageFlags & 0x80000000) {
                a->damageFlags &= 0x7FFFFFFF;
            }
            if (a->enemy->actionFlags & 0x100) {
                if (!(a->enemy->damageFlags & 0x80000000)) {
                    a->enemy->damageFlags |= 0x80000000;
                }
            } else if (a->enemy->damageFlags & 0x80000000) {
                a->enemy->damageFlags &= 0x7FFFFFFF;
            }
        }
    }
    moveUpdatePos(a, 0);
    chrUpdateLookTarget(a);
}

void fn_8003D618(void) {

}
