/* 0x8002FD08-0x800315DC. Original file name unknown; boundaries from constant pools. */
#include "common.h"
#include "auto/text_80007778.h"
#include "auto/text_8000984C.h"
#include "auto/text_8000A300.h"
#include "auto/text_80021D60.h"
#include "auto/text_80022F58.h"
#include "auto/text_80026218.h"
#include "auto/text_8002FD08.h"
#include "auto/text_8003B800.h"
#include "auto/text_8003CC08.h"
#include "auto/text_8003DD68.h"
#include "auto/text_8008DFB4.h"
#include "auto/text_800B083C.h"
#include "sysdolphin/baselib/random.h"

s32 fightCheckRound(FightWork *fight, s32 unused1) {
    s32 r = -1;
    switch (fight->step) {
    case 0:
    case 1:
    case 2:
        break;
    case 3:
    case 4:
        r = fightCheckRoundEnd(fight, 0);
        if (r >= 0) {
            return r;
        }
        break;
    case 5:
        fightKoReplay(fight, 0);
        break;
    case 6:
        fightCheckRoundEnd(fight, 1);
        break;
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
        break;
    }
    return r;
}

s32 fn_8002FD90(FightWork *fight, Chr *chr) {
    fn_8003FFA8(0);
    if (fight->flags & 0x1800) {
        fn_8003FFA8(-1);
        return;
    }
    if (fn_8003FFD4(0) != 0) {
        fn_8003FFA8(-1);
        return;
    }
    if (chr->stateFlags & 8) {
        if (chr->enemy->actionFlags & 0x04000000) {
            fn_8003FFA8(1);
        }
        if ((chr->stateFlags & 0x40) && !(chr->effectFlags & 0x02000000) && chr->bufferedStep < 0) {
            if (chr->form & 0xF0) {
                fn_8003FFA8(0x101);
            } else {
                fn_8003FFA8(1);
            }
        }
        if (chr->attackFlags & 0x2000) {
            if (chr->form & 0xF0) {
                fn_8003FFA8(0x201);
            } else {
                fn_8003FFA8(1);
            }
            if ((chr->stateFlags & 0x40) && !(chr->effectFlags & 0x02000000) && chr->bufferedStep < 0) {
                if (chr->form & 0xF0) {
                    fn_8003FFA8(0x301);
                } else {
                    fn_8003FFA8(1);
                }
            }
        }
    }
    fn_8003FFA8(-1);
}

void fightKoReplay(FightWork *fight, s32 unused1) {
    ReplayCtrl *s;
    Chr *p1;
    Chr *p2;
    p1 = gameWork.chrs[0];
    p2 = gameWork.chrs[1];
    s = replayGetWork();
    switch ((u8)s->koStep) {
    case 1:
        fadeFromTo(0, 255.0f, 0.0f, 5.0f);
        fadeFromTo(1, 255.0f, 255.0f, 0.0f);
        fadeSetHold(0);
        fadeStart(0, 4);
        s->koPos = s->pos;
        s->koTime = 0;
        replayPause(0);
        s->koStep = s->koStep + 1;
        break;
    case 2:
        s->koTime = s->koTime + 1;
        if (s->koTime >= 10) {
            s32 t;
            fadeSetFlags(1);
            s->koTime = 0;
            t = s->koStep;
            s->koStep = t + 1;
            fxSendClear(0, t);
            sysWork.msgArgs[0] = 0x1A;
            taskSendAll(0x1000);
        }
        break;
    case 3:
        if (!(p1->chrState & 0x18) && !(p2->chrState & 0x18) && !(p1->formFlags & 8) && !(p2->formFlags & 8)) {
            if (fight->timeLeft != 0) {
                fight->timeLeft = fight->timeLeft - 1;
                if (fight->timeLeft < -1) {
                    fight->timeLeft = -1;
                }
            }
        }
        if (s->koTime == 0) {
            fight->msg = 0x12;
            fight->msgArg = -1;
            taskSendAll(0x100);
            sysWork.msgArgs[0] = 0;
            sysWork.msgArgs[1] = 3;
            taskSendAll(0x400);
            sysWork.msgArgs[0] = 10;
            sysWork.msgArgs[1] = 0x800;
            taskSendAll(0x400);
            sysWork.msgArgs[0] = 4;
            sysWork.msgArgs[1] = 0x600;
            taskSendAll(0x400);
            if (fight->flags & 0x200) {
                sysWork.msgArgs[1] = 0x8490;
            } else {
                sysWork.msgArgs[1] = 0x8290;
            }
            sysWork.msgArgs[0] = 3;
            taskSendAll(0x400);
            sysWork.msgArgs[0] = 8;
            sysWork.msgFloats[0] = 1.0f;
            taskSendAll(0x400);
            fight->msg = 0x13;
            fight->msgArg = -1;
            taskSendAll(0x100);
            replayStart(1, 0);
        }
        if (s->koTime == 1) {
            fadeSetFlags(1);
        }
        if (s->koPos == s->pos) {
            fadeFromTo(0, 255.0f, 0.0f, 5.0f);
            fadeFromTo(1, 255.0f, 255.0f, 0.0f);
            fadeSetHold(0);
            fadeStart(0, 4);
            sndRequest(0x300, 0x127, 0x7F00, 0);
        }
        {
            s->koTime++;
            if (replayState(-1) == 4 || s->koTime > 0x2D) {
                s32 u;
                fadeSetFlags(1);
                s->koTime = 0;
                u = s->koStep;
                s->koStep = u + 1;
                fxSendClear(0, u);
            }
        }
        break;
    case 4:
        if (!(p1->chrState & 0x18) && !(p2->chrState & 0x18) && !(p1->formFlags & 8) && !(p2->formFlags & 8)) {
            if (fight->timeLeft != 0) {
                fight->timeLeft = fight->timeLeft - 1;
                if (fight->timeLeft < -1) {
                    fight->timeLeft = -1;
                }
            }
        }
        if (s->koTime == 0) {
            sysWork.msgArgs[0] = 10;
            sysWork.msgArgs[1] = 0x800;
            taskSendAll(0x400);
            sysWork.msgArgs[0] = 4;
            sysWork.msgArgs[1] = 0x600;
            taskSendAll(0x400);
            if (fight->flags & 0x200) {
                sysWork.msgArgs[1] = 0x8290;
            } else {
                sysWork.msgArgs[1] = 0x8490;
            }
            sysWork.msgArgs[0] = 3;
            taskSendAll(0x400);
            sysWork.msgArgs[0] = 8;
            sysWork.msgFloats[0] = 0.85f;
            taskSendAll(0x400);
            fight->msg = 0x13;
            fight->msgArg = -1;
            taskSendAll(0x100);
            replayRestart(1, 0);
        }
        s->koTime = s->koTime + 1;
        if (s->koTime <= 0x2D) {
            if (s->koPos == s->pos) {
                switch (s->koStep >> 8) {
                case 0:
                    fadeFromTo(0, 255.0f, 0.0f, 5.0f);
                    fadeFromTo(1, 255.0f, 255.0f, 0.0f);
                    fadeSetHold(0);
                    fadeStart(0, 4);
                    break;
                case 1:
                    fadeFromTo(2, 0.0f, 0.0f, 0.0f);
                    fadeFromTo(3, 1.05f, 1.05f, 0.0f);
                    fadeFromTo(0, 128.0f, 128.0f, 0.0f);
                    fadeFromTo(1, 255.0f, 255.0f, 0.0f);
                    fadeStart(0, 0x38);
                    break;
                case 2:
                    fadeFromTo(1, 0.0f, 0.0f, 0.0f);
                    fadeStart(0, 0x200);
                    break;
                case 3:
                    fadeFromTo(2, 0.0f, 5.0f, 10.0f);
                    fadeFromTo(3, 1.02f, 1.02f, 0.0f);
                    fadeFromTo(0, 160.0f, 160.0f, 0.0f);
                    fadeFromTo(1, 255.0f, 255.0f, 0.0f);
                    fadeStart(0, 0x38);
                    break;
                case 4:
                    fadeFromTo(0, 255.0f, 0.0f, 5.0f);
                    fadeFromTo(1, 255.0f, 255.0f, 0.0f);
                    fadeSetHold(0);
                    fadeStart(0, 4);
                    break;
                }
                s->koTime = 0;
                s->koStep = s->koStep + 1;
                sndRequest(0x300, 0x128, 0x7F00, 0);
                pauseHold(0x1E);
            }
        } else {
            goto end;
        }
        break;
    case 5:
        if (s->koTime < 5) {
            pauseHold(4);
        } else {
            pauseHold(2);
        }
        {
            s->koTime++;
            if (replayState(-1) == 4 || s->koTime > 0x2D) {
end:
                sysWork.msgArgs[0] = 0x1A;
                taskSendAll(0x1000);
                fadeSetFlags(1);
                replayEnd(0);
                replayPause(0);
                s->koStep = 0;
                pauseHold(0);
                sysWork.msgArgs[0] = 4;
                sysWork.msgArgs[1] = 0x610;
                taskSendAll(0x400);
                sysWork.msgArgs[0] = 8;
                sysWork.msgFloats[0] = 1.0f;
                taskSendAll(0x400);
            }
        }
        break;
    }
}

s32 fightCheckRoundEnd(FightWork *p, s32 roundOver) {
    s32 result;
    Chr *g, *h;
    Player *r27, *r26;
    s32 t;
    u32 t2;
    s32 st;
    result = -1;
    g = gameWork.chrs[0];
    h = gameWork.chrs[1];
    r27 = g->player;
    r26 = h->player;
    if (!(g->chrState & 0x18) && !(h->chrState & 0x18) && !(g->formFlags & 8) && !(h->formFlags & 8)) {
        t = p->timeLeft;
        if (t != 0) {
            p->timeLeft = t - 1;
            if (p->timeLeft < -1) {
                p->timeLeft = -1;
            }
        }
    }
    if (dbgOptions.debug != 0) {
        if ((padAll.held & 0x10) && (padAll.pressed & 0x400000)) {
            fadeFromTo(2, 0.0f, 0.0f, 0.0f);
            fadeFromTo(3, 1.05f, 1.05f, 0.0f);
            fadeFromTo(0, 128.0f, 128.0f, 0.0f);
            fadeFromTo(1, 255.0f, 255.0f, 0.0f);
            fadeStart(0, 0x38);
        }
        if ((padAll.held & 0x10) && (padAll.pressed & 0x800000)) {
            fadeFromTo(2, 0.0f, 5.0f, 10.0f);
            fadeFromTo(3, 1.02f, 1.02f, 0.0f);
            fadeFromTo(0, 160.0f, 160.0f, 0.0f);
            fadeFromTo(1, 255.0f, 255.0f, 0.0f);
            fadeStart(0, 0x38);
        }
        if ((padAll.held & 0x10) && (padAll.pressed & 0x100000)) {
            fadeFromTo(1, 0.0f, 0.0f, 0.0f);
            fadeStart(0, 0x200);
        }
        if ((padAll.held & 0x10) && (padAll.pressed & 0x200000)) {
            fadeSetFlags(1);
        }
    }
    if (roundOver != 0) {
        if (p->timeLeft == 0) {
            t = g->chrState;
            if (t & 1) {
                g->chrState = t | 8;
            }
            if (g->chrState & 1) {
                h->chrState = h->chrState | 8;
            }
        }
        return -1;
    }
    if (dbgOptions.debug > 2) {
        if (padStates[1].pressed & 0x20) {
            replayStart(2, 0);
            replayState(5);
        }
        if (padStates[1].pressed & 0x40) {
            replayStart(-1, 0);
            replayState(5);
        }
    }
    st = gameWork.mode;
    if (st == 2 || (u32)(st - 5) <= 1U || st == 9) {
        t = p->flags;
        if ((t & 0x20) && !(t & 0x40)) {
            r27->fightTime = r27->fightTime + 1;
            r27->totalTime = r27->totalTime + 1;
        }
        t = p->flags;
        if ((t & 0x40) && !(t & 0x20)) {
            r26->fightTime = r26->fightTime + 1;
            r26->totalTime = r26->totalTime + 1;
        }
    }
    if ((g->attackFlags & 1) || (h->attackFlags & 1)) {
        g->attackFlags &= ~1;
        h->attackFlags &= ~1;
        replayState(6);
    }
    if (p->timeLeft == 0) {
        t = g->chrState;
        if (t & 1) {
            g->chrState = t | 8;
        }
        t = h->chrState;
        if (t & 1) {
            h->chrState = t | 8;
        }
        {
            f32 f2, f0;
            f2 = (f32)(g->maxLife - g->damage) / (f32)g->maxLife;
            f0 = (f32)(h->maxLife - h->damage) / (f32)h->maxLife;
            p->flags |= 0x800;
            if (f2 == f0) {
                p->flags |= 0x80;
            } else if (f2 > f0) {
                p->flags |= 0x200;
            } else {
                p->flags |= 0x400;
            }
        }
        result = 5;
    }
    t2 = g->chrState & 0x10;
    if (t2 != 0 && (h->chrState & 0x10)) {
        result = 5;
        p->flags &= ~0x800;
        p->flags |= 0x100;
    } else if (h->chrState & 0x10) {
        result = 5;
        p->flags &= ~0x800;
        p->flags |= 0x200;
    } else if (t2 != 0) {
        result = 5;
        p->flags &= ~0x800;
        p->flags |= 0x400;
    }
    return result;
}

s32 fightJudge(FightWork *fight, s32 unused1) {
    GSt *g = &gameWork;
    Chr *p1 = g->chrs[0];
    Chr *p2 = g->chrs[1];
    Player *a = p1->player;
    Player *b = p2->player;
    if (fight->round < 0) {
        s32 f = fight->flags;
        if (f & 0x80000) {
            if (HSD_Rand() & 0x100) {
                p1->loseCount++;
            } else {
                p2->loseCount++;
            }
        } else if (f & 0x40000) {
            if (a->winStreak != 0) {
                p2->loseCount++;
            } else if (b->winStreak != 0) {
                p1->loseCount++;
            } else if (a->flags & 4) {
                p2->loseCount++;
            } else {
                p1->loseCount++;
            }
        } else if (f & 0x20000) {
            p2->loseCount++;
        } else {
            p1->loseCount++;
        }
    } else {
        p1->loseCount++;
        p2->loseCount++;
    }
    return 0;
}

void cpuAdjustLevel(FightWork *fight, s32 unused1) {
    s32 flags;
    s32 playerWon;

    flags = fight->flags;
    if (flags & 0x30000) {
        playerWon = 0;
        if ((flags & 0x10000) && (flags & 0x200)) {
            playerWon = 1;
        }
        if ((flags & 0x20000) && (flags & 0x400)) {
            playerWon = 1;
        }
        if (flags & 0x800) {
            if (playerWon != 0) {
                cpuAddLevel(0xA, 0);
                return;
            }
            cpuAddLevel(-0xA, 0);
            return;
        }
        if (flags & 0x1000) {
            if (playerWon != 0) {
                cpuAddLevel(0xA, 0);
                return;
            }
            cpuAddLevel(-0xA, 0);
            return;
        }
        if (flags & 0x2000) {
            if (playerWon != 0) {
                cpuAddLevel(0xF, 0);
                return;
            }
            cpuAddLevel(-0xA, 0);
            return;
        }
        if (playerWon != 0) {
            cpuAddLevel(0xA, 0);
            return;
        }
        cpuAddLevel(-0xA, 0);
    }
}

void fightKeepState(FightWork *fight, Chr *chr, s32 unused2) {
    GSt *g = &gameWork;
    s32 n;
    Player *p;
    s16 v;
    p = &g->players[chr->index];
    n = fight->timeLeft;
    if (gameWork.mode != 5 && gameWork.mode != 8 && gameWork.mode != 9) {
        return;
    }
    if (n < 0) {
        n = 0;
    }
    p->keptDamage = chr->damage;
    v = p->keptDamage;
    if (v >= chr->maxLife || v < 0) {
        p->keptDamage = chr->maxLife - 1;
    }
    if (n > 0xE10 || n < 0) {
        n = 0xE10;
    }
    p->keptDamage = p->keptDamage - chr->maxLife * n / 3600 / 2;
    if (p->keptDamage < 0) {
        p->keptDamage = 0;
    }
    if (chr->form / 16 == 3 || (chr->effectFlags & 0x8000)) {
        p->keptForm = 0;
        p->keptBeast = 0;
        return;
    }
    p->keptForm = chr->form;
    p->keptBeast = chr->beast;
}

s32 fightScoreRound(FightWork *fight, s32 unused1) {
    Chr *a;
    Chr *b;
    a = gameWork.chrs[0];
    b = gameWork.chrs[1];
    if (fight->flags & 0x200) {
        b->loseCount += 1;
        if (a->damage == 0) {
            fight->flags |= 0x2000;
        }
        if (b->chrState & 0x20) {
            fight->flags |= 0x1000;
        }
    }
    if (fight->flags & 0x400) {
        a->loseCount += 1;
        if (b->damage == 0) {
            fight->flags |= 0x2000;
        }
        if (a->chrState & 0x20) {
            fight->flags |= 0x1000;
        }
    }
    cpuAdjustLevel(fight, unused1);
    return 0;
}

s32 fightCancelTime(FightWork *fight, s32 unused1) {
    Chr *a = gameWork.chrs[0];
    Chr *b = gameWork.chrs[1];
    if (fight->flags & 0x20) {
        Player *p = a->player;
        p->totalTime = p->totalTime - p->fightTime;
        p->fightTime = 0;
    }
    if (fight->flags & 0x40) {
        Player *p = b->player;
        p->totalTime = p->totalTime - p->fightTime;
        p->fightTime = 0;
    }
    gameCheckContinue(0);
    return 0;
}

s32 fightNextRound(FightWork *fight, s32 unused1) {
    Chr *a = gameWork.chrs[0];
    Chr *b = gameWork.chrs[1];
    if (fight->round >= 0) {
        fight->round = fight->round + 1;
    }
    gameWork.round = fight->round;
    if (gameWork.mode == 8 || gameWork.mode == 9) {
        Player *x = &gameWork.players[0];
        Player *y = &gameWork.players[1];
        if (fight->round >= 0) {
            x->loseCount = a->loseCount;
            y->loseCount = b->loseCount;
        }
    }
    if (fight->round < 0) {
        fight->setup = 3;
    } else {
        fight->setup = 2;
    }
    fight->step = 1;
    return 0;
}

void fightRecordWin(FightWork *fight, Player *player, Chr *chr, Chr *loser, s32 vsCpu) {
    s32 streak;

    if (gameWork.mode != 7) {
        if (opponentIsSpecial() != 0) {
            player->totalTime = player->totalTime - player->fightTime;
        }
        player->fightTime = 0;
        if (vsCpu == 0) {
            player->winStreak = player->winStreak + 1;
            streak = player->winStreak;
            if (streak > player->bestStreak) {
                player->bestStreak = streak;
            }
        } else {
            if (chr->loseCount == 0) {
                player->straightWins = player->straightWins + 1;
            }
            player->cpuWins = player->cpuWins + 1;
            if (gameWork.mode == 2 && loser->type == 7) {
                gameWork.f688 |= 2;
            }
            if ((gameWork.mode == 2 || (u32)(gameWork.mode - 5) <= 1U) && loser->type == 4) {
                gameWork.f688 |= 4;
            }
            if (gameWork.mode == 2 && loser->type == 9) {
                gameWork.f688 |= 8;
            }
            if (gameWork.mode == 5 && loser->type == 0xF) {
                gameWork.f688 |= 0x10;
            }
        }
        {
            s32 wins = player->wins;
            player->wins = wins + 1;
        }
        recordAddWin(player, vsCpu);
        gameSetWinner(player, 1);
        if (!(fight->flags & 0x40000)) {
            opponentsNext(0);
            return;
        }
        opponentsSetCurrent(0);
    }
}

void fightRecordLoss(FightWork *a, Player *player, Chr *b, s32 vsCpu) {
    s32 *st = &gameWork.mode;
    if (*st != 7) {
        if (opponentIsSpecial() != 0) {
            player->totalTime = player->totalTime - player->fightTime;
        }
        player->fightTime = 0;
        if (vsCpu == 0) {
            if (*st == 2) {
                playerLose(player, 0);
            }
            player->winStreak = 0;
        } else if (*st == 2 || *st == 6 || *st == 9) {
            if (opponentIsSpecial() != 0) {
                opponentsNext(0);
            } else {
                playerLose(player, 0);
            }
        }
        recordAddLoss(player, vsCpu);
    }
}

s32 fightEnd(FightWork *fight) {
    s32 sp8[2];
    s32 flag;
    Chr *a = gameWork.chrs[0];
    Chr *b = gameWork.chrs[1];
    Player *ea = a->player;
    Player *eb = b->player;
    s32 av, bv, t;

    if (fight->flags & 0x200) {
        fightKeepState(fight, a, 0);
    }
    if (fight->flags & 0x400) {
        fightKeepState(fight, b, 0);
    }
    if (fight->flags & 0x40000) {
        flag = 0;
    } else {
        flag = 1;
    }
    av = a->loseCount;
    t = gameWork.winsNeeded;
    if (av >= t && b->loseCount >= t) {
        bv = b->loseCount;
        if (bv <= av) {
            if (av <= bv) {
                fight->round = -1;
                goto end;
            }
            goto second;
        }
        goto first;
    }
    if (b->loseCount >= t) {
first:
        fight->flags |= 0x4000;
        if (fight->flags & 0x20) {
            fightRecordWin(fight, ea, a, b, flag);
        }
        if (fight->flags & 0x40) {
            fightRecordLoss(fight, eb, b, flag);
        }
        fight->step = 9;
        return 1;
    }
    if (av >= t) {
second:
        fight->flags |= 0x8000;
        if (fight->flags & 0x40) {
            fightRecordWin(fight, eb, b, a, flag);
        }
        if (fight->flags & 0x20) {
            fightRecordLoss(fight, ea, a, flag);
        }
        fight->step = 9;
        return 1;
    }
end:
    fight->step = 8;
    return 0;
}

s32 fightLoserLeaves(FightWork *fight, s32 winner) {
    s32 pad[2]; /* needs 8 more bytes of frame here; cause unknown */
    s32 r;
    Player *a, *b;
    r = 0;
    a = gameWork.chrs[0]->player;
    b = gameWork.chrs[1]->player;
    if (gameWork.mode == 7) {
        return 0;
    }
    if (gameWork.mode == 2 && opponentIsSpecial() != 0) {
        return 0;
    }
    gameCheckContinue(0);
    if (!(fight->flags & 0x40000)) {
        switch (winner) {
        case 0:
            if (fight->flags & 0x40) {
                if (gameWork.mode != 2 && gameWork.mode != 6 && gameWork.mode != 9) {
                    playerLose(b, 0);
                }
                r = 1;
            }
            break;
        case 1:
            if (fight->flags & 0x20) {
                if (gameWork.mode != 2 && gameWork.mode != 6 && gameWork.mode != 9) {
                    playerLose(a, 0);
                }
                r = 1;
            }
            break;
        }
    }
    if (fight->flags & 0x30000) {
        return r;
    }
    return 0;
}
