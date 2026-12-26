/* 0x8003B800-0x8003CC08. Original file name unknown; boundaries from constant pools. */
#include "common.h"
#include "auto/text_8000984C.h"
#include "auto/text_8000A300.h"
#include "auto/text_8000EBC4.h"
#include "auto/text_80010120.h"
#include "auto/text_8001BE98.h"
#include "auto/text_8001E430.h"
#include "auto/text_80021D60.h"
#include "auto/text_800225B0.h"
#include "auto/text_80022DCC.h"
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

void playerStartGame(Player *p, int unused1) {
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
    opponentsInit(p, unused1);
}

/* not in the game, but its strings are; GUESS: name and code */
void playerDebugPrint(Player *p) {
    dbgPrintf("flag%x id%d step%d mode%d\n", p->flags, p->index, p->state, p->stateTime);
    dbgPrintf("win%d cpu_win%d total_win%d max_win%d\n", p->winStreak, p->cpuWins, p->wins, p->bestStreak);
    dbgPrintf("perfect%d total_match%d\n cont_cnt%d\n", p->straightWins, p->fightCount, p->continueCount);
    dbgPrintf("round_time%d cpu_time%d\n", p->fightTime, p->totalTime);
}

static void playerDrawPressStart(Player *p, s32 x, s32 y, s32 unused3) {
    textPutFlagsOr(1);
    textPutColor(0xC0C040FF);
    textPutSize(0xE, 0xE);
    textPutPos(x, y);
    textPutString("    PRESS START");
    textPutFlagsAnd(-2);
}

void playerDrawWins(Player *p, s32 x, s32 y, s32 unused3) {
    char buf[256];
    s32 n;
    s32 t;
    u16 flags = p->flags;
    if (!(flags & 0x20)) {
        if (!(flags & 4)) {
            if (gameWork.mode == 2) {
                textPutFlagsOr(1);
                textPutColor(0xFF8020FF);
                textPutSize(0xE, 0xE);
                textPutPos(x, y);
                textPutString("CHALLENGER");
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
                    sprintf(buf, "CHAMPION 1 WIN");
                } else {
                    sprintf(buf, "CHAMPION %d WINS", n);
                }
                textPutFlagsOr(1);
                textPutColor(0xFF8020FF);
                textPutSize(0xE, 0xE);
                textPutPos(x, y);
                textPutString(buf);
                textPutFlagsAnd(-2);
            }
        }
    }
}

void playerDrawStage(Player *player, s32 x, s32 y, s32 unused3) {
    char buf[256];
    s32 n = gameWork.fightNo + 1;
    FightWork *p = gameWork.fight;
    s32 st;
    if (p == NULL) {
        return;
    }
    st = p->step;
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
            sprintf(buf, "SPECIAL STAGE");
            textPutFlagsOr(1);
            textPutColor(0x40FF40FF);
            textPutSize(0xE, 0xE);
            textPutPos(x, y);
            textPutString(buf);
            textPutFlagsAnd(-2);
            return;
        }
        if (opponentIsFinal()) {
            sprintf(buf, "FINAL STAGE");
            textPutFlagsOr(1);
            textPutColor(0x40FF40FF);
            textPutSize(0xC, 0xE);
            textPutPos(x, y);
            textPutString(buf);
            textPutFlagsAnd(-2);
            return;
        }
        sprintf(buf, "STAGE %d", n);
        break;
    case 3:
    case 7:
    case 8:
        sprintf(buf, "FIGHT %d", n);
        break;
    case 5:
        sprintf(buf, "STAGE %d", n);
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
    textPutPos(x, y);
    textPutString(buf);
    textPutFlagsAnd(-2);
}

static inline void playerDrawTotal(Player *p, s32 x, s32 y, s32 unused3) {
    char buf[256];
    s32 n = p->wins - p->cpuWins;

    if (n < 0) {
        n = 0;
    }
    if (n > 9999) {
        n = 9999;
    }
    if (n > 0) {
        if (n == 1) {
            sprintf(buf, "TOTAL 1 WIN");
        } else {
            sprintf(buf, "TOTAL %u WINS", n);
        }
        textPutFlagsOr(1);
        textPutColor(0xC0C040FF);
        textPutSize(0xE, 0xE);
        textPutPos(x, y);
        textPutString(buf);
        textPutFlagsAnd(-2);
    }
}

/* not in the game, but its strings are; GUESS: name and code */
void playerDrawScore(Player *p, s32 x, s32 y, s32 unused3) {
    char buf[256];
    s32 wins = p->wins;
    s32 loses = p->cpuWins;

    if (wins == 1) {
        sprintf(buf, "TOTAL 1 WIN");
    } else {
        sprintf(buf, "TOTAL %u WINS", wins);
    }
    if (wins < 2 && loses < 2) {
        sprintf(buf, "%u WIN  %u LOSE", wins, loses);
    } else if (wins < 2) {
        sprintf(buf, "%u WIN  %u LOSES", wins, loses);
    } else if (loses < 2) {
        sprintf(buf, "%u WINS  %u LOSE", wins, loses);
    } else {
        sprintf(buf, "%u WINS  %u LOSES", wins, loses);
    }
    textPutPos(x, y);
    textPutString(buf);
}

void playerDrawTime(Player *p, s32 x, s32 y, s32 unused3) {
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
    playerDrawStage(p, x, y, 0);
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
    st = fight->step;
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
            sprintf(buf, "             %2d\"%02d", secs, hund);
        } else {
            if (total > 99) {
                hund = 99;
                mins = 99;
                secs = 59;
            }
            sprintf(buf, "          %2d'%02d\"%02d", mins, secs, hund);
        }
        textPutColor(-1);
        textPutSize(0xE, 0xE);
        textPutPos(x, y);
        textPutString(buf);
    }
}

static void playerDrawContinue(Player *p, s32 x, s32 y, s32 unused3) {
    char buf[256];
    s32 n = p->stateTime;

    if (n >= 0) {
        sprintf(buf, "CONTINUE? %d", n / 114);
        textPutFlagsOr(1);
        textPutColor(0xFF8020FF);
        textPutSize(0xE, 0xE);
        textPutPos(x, y);
        textPutString(buf);
        textPutFlagsAnd(-2);
    }
}

static void playerDrawPleaseWait(Player *p, s32 x, s32 y, s32 unused3) {
    textPutFlagsOr(1);
    textPutColor(0xFF8020FF);
    textPutSize(0xE, 0xE);
    textPutPos(x, y);
    textPutString("PLEASE WAIT");
    textPutFlagsAnd(-2);
}

static void playerDrawGameOver(Player *p, s32 x, s32 y, s32 unused3) {
    textPutFlagsOr(1);
    textPutColor(0xFF4040FF);
    textPutSize(0xE, 0xE);
    textPutPos(x, y);
    textPutString("GAME OVER");
    textPutFlagsAnd(-2);
}

static void playerDrawAwaiting(Player *p, s32 x, s32 y, s32 unused3) {
    textPutFlagsOr(1);
    textPutColor(0xFF8020FF);
    textPutSize(0xE, 0xE);
    textPutPos(x, y);
    textPutString("AWAITING CHALLENGER");
    textPutFlagsAnd(-2);
}

void playerDrawStatus(Player *p, int noJoin, int unused2) {
    GSt *g = &gameWork;
    s32 x, y;
    s32 t;
    s32 late;
    s32 mode;
    if (g->f14 != 0 && pauseState.active != 0xF) {
    if (p->index == 0) { x = 0x18; y = 0x1c; } else { x = 0x178; y = 0x1c; }
    mode = p->state;
    if (noJoin != 0) {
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
    t = p->stateTime;
    late = t % 60 > 30;
    if (t % 60 <= 30) {
        switch (g->f14) {
        case 0: case 1: case 2: case 3: case 5: case 6:
            break;
        case 4:
            switch (mode) {
            case 1:
                if (g->mode == 2) {
                    playerDrawPleaseWait(p, x, y, 0);
                }
                break;
            case 2:
                if (gameCountPlayers(0) == 1) {
                    playerDrawTime(p, x, y, 0);
                } else {
                    playerDrawTotal(p, x, y, 0);
                }
                break;
            case 0:
                if (g->mode == 2) {
                    playerDrawPressStart(p, x, y, 0);
                }
                break;
            case 3:
                if (t >= 0) {
                    playerDrawPressStart(p, x, y, 0);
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
                        playerDrawGameOver(p, x, y, 0);
                    } else {
                        playerDrawAwaiting(p, x, y, 0);
                    }
                }
                break;
            case 1:
                if (g->mode == 2) {
                    playerDrawPleaseWait(p, x, y, 0);
                }
                break;
            case 2:
                if (gameCountPlayers(0) == 1) playerDrawTime(p, x, y, 0);
                else playerDrawWins(p, x, y, 0);
                break;
            case 3:
                playerDrawContinue(p, x, y, 0);
                break;
            }
            break;
        }
    }
    }
}

void playerJoin(Player *p, int quiet) {
    GSt *g = &gameWork;
    if (p->state != 2) {
        fn_80021D74(p, 0);
        p->flags |= 2;
        p->flags &= ~0x40;
        if (quiet == 0) {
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
        playerStartGame(p, quiet);
        gameGotoSelect(p->index, 0);
    }
}

void playerContinue(Player *p, s32 unused1) {
    GSt *g = &gameWork;
    if (p->state != 2) {
        s32 t;
        fn_80021D74(p, 1);
        recordAddUse(p, unused1);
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

void playerLose(Player *p, s32 noContinue) {
    s32 r;
    s16 st = p->state;
    GSt *g = &gameWork;
    if (st != 0 && st != 3) {
        switch (g->mode) {
        case 2:
            r = rankingFind(p, 1);
            if (optionData.initials[0] == 0) {
                if (r >= 0) {
                    rankingInsert(r, p, (u8 *) "???", 1);
                }
            } else if (r >= 0) {
                rankingInsert(r, p, (u8 *)optionData.initials, 1);
            }
            /* fallthrough */
        case 6:
        case 9:
            switch (noContinue) {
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

void playerLeave(Player *player, s32 gameOver) {
    Player *p = player;
    if (p->state != 0) {
        recordAddUse(player, gameOver);
        recordEndGame(player, gameOver);
        p->flags &= 1;
        p->state = 0;
        p->stateTime = 0;
        if (gameOver != 0) {
            p->flags |= 0x10;
            if (gameCountJoined(0) == 0) {
                gameGotoGameOver(1);
            }
        }
    }
}

/* GUESS: an inline of its own, for the frame its result takes. */
static inline s32 playerGetState(Player *p) {
    return p->state;
}

void playerDraw(Player *p, int unused1) {
    GSt *g = &gameWork;
    if (p->flags & 1) {
        if ((g->flags & 1) || ((playerGetState(p) != 3) && (gameCountContinue(0) == 1)) || (opponentIsSpecial() != 0) || (opponentsAreFinished() != 0)) {
            playerDrawStatus(p, 1, unused1);
            return;
        }
        playerDrawStatus(p, 0, unused1);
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
        if (pauseState.active != 0) {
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
        if (pauseState.active != 0) {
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
