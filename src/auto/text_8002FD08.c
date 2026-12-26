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

s32 fightCheckRound(FightWork *arg0, s32 unused1) {
    s32 r = -1;
    switch (arg0->step) {
    case 0:
    case 1:
    case 2:
        break;
    case 3:
    case 4:
        r = fightCheckRoundEnd(arg0, 0);
        if (r >= 0) {
            return r;
        }
        break;
    case 5:
        fightKoReplay(arg0, 0);
        break;
    case 6:
        fightCheckRoundEnd(arg0, 1);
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

s32 fn_8002FD90(FightWork *arg0, Chr *arg1) {
    fn_8003FFA8(0);
    if (arg0->flags & 0x1800) {
        fn_8003FFA8(-1);
        return;
    }
    if (fn_8003FFD4(0) != 0) {
        fn_8003FFA8(-1);
        return;
    }
    if (arg1->stateFlags & 8) {
        if (arg1->enemy->actionFlags & 0x04000000) {
            fn_8003FFA8(1);
        }
        if ((arg1->stateFlags & 0x40) && !(arg1->effectFlags & 0x02000000) && arg1->bufferedStep < 0) {
            if (arg1->form & 0xF0) {
                fn_8003FFA8(0x101);
            } else {
                fn_8003FFA8(1);
            }
        }
        if (arg1->attackFlags & 0x2000) {
            if (arg1->form & 0xF0) {
                fn_8003FFA8(0x201);
            } else {
                fn_8003FFA8(1);
            }
            if ((arg1->stateFlags & 0x40) && !(arg1->effectFlags & 0x02000000) && arg1->bufferedStep < 0) {
                if (arg1->form & 0xF0) {
                    fn_8003FFA8(0x301);
                } else {
                    fn_8003FFA8(1);
                }
            }
        }
    }
    fn_8003FFA8(-1);
}

void fightKoReplay(FightWork *arg0, s32 unused1) {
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
            if (arg0->timeLeft != 0) {
                arg0->timeLeft = arg0->timeLeft - 1;
                if (arg0->timeLeft < -1) {
                    arg0->timeLeft = -1;
                }
            }
        }
        if (s->koTime == 0) {
            arg0->msg = 0x12;
            arg0->msgArg = -1;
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
            if (arg0->flags & 0x200) {
                sysWork.msgArgs[1] = 0x8490;
            } else {
                sysWork.msgArgs[1] = 0x8290;
            }
            sysWork.msgArgs[0] = 3;
            taskSendAll(0x400);
            sysWork.msgArgs[0] = 8;
            sysWork.msgFloats[0] = 1.0f;
            taskSendAll(0x400);
            arg0->msg = 0x13;
            arg0->msgArg = -1;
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
            s32 t = s->koTime;
            s->koTime = t + 1;
            if (replayState(-1, t) == 4 || s->koTime > 0x2D) {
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
            if (arg0->timeLeft != 0) {
                arg0->timeLeft = arg0->timeLeft - 1;
                if (arg0->timeLeft < -1) {
                    arg0->timeLeft = -1;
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
            if (arg0->flags & 0x200) {
                sysWork.msgArgs[1] = 0x8290;
            } else {
                sysWork.msgArgs[1] = 0x8490;
            }
            sysWork.msgArgs[0] = 3;
            taskSendAll(0x400);
            sysWork.msgArgs[0] = 8;
            sysWork.msgFloats[0] = 0.85f;
            taskSendAll(0x400);
            arg0->msg = 0x13;
            arg0->msgArg = -1;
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
            s32 t = s->koTime;
            s->koTime = t + 1;
            if (replayState(-1, t) == 4 || s->koTime > 0x2D) {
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

s32 fightCheckRoundEnd(FightWork *p, s32 arg1) {
    s32 var_r29;
    Chr *g, *h;
    Player *r27, *r26;
    s32 t;
    u32 t2;
    s32 st;
    var_r29 = -1;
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
    if (arg1 != 0) {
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
        var_r29 = 5;
    }
    t2 = g->chrState & 0x10;
    if (t2 != 0 && (h->chrState & 0x10)) {
        var_r29 = 5;
        p->flags &= ~0x800;
        p->flags |= 0x100;
    } else if (h->chrState & 0x10) {
        var_r29 = 5;
        p->flags &= ~0x800;
        p->flags |= 0x200;
    } else if (t2 != 0) {
        var_r29 = 5;
        p->flags &= ~0x800;
        p->flags |= 0x400;
    }
    return var_r29;
}

s32 fightJudge(FightWork *arg0, s32 unused1) {
    s32 pad[2];
    Chr *p1 = gameWork.chrs[0];
    Chr *p2 = gameWork.chrs[1];
    Player *a = p1->player;
    Player *b = p2->player;
    if (arg0->round < 0) {
        s32 f = arg0->flags;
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

void cpuAdjustLevel(FightWork *arg0, s32 unused1) {
    s32 temp_r3;
    s32 var_r4;

    temp_r3 = arg0->flags;
    if (temp_r3 & 0x30000) {
        var_r4 = 0;
        if ((temp_r3 & 0x10000) && (temp_r3 & 0x200)) {
            var_r4 = 1;
        }
        if ((temp_r3 & 0x20000) && (temp_r3 & 0x400)) {
            var_r4 = 1;
        }
        if (temp_r3 & 0x800) {
            if (var_r4 != 0) {
                cpuAddLevel(0xA, 0);
                return;
            }
            cpuAddLevel(-0xA, 0);
            return;
        }
        if (temp_r3 & 0x1000) {
            if (var_r4 != 0) {
                cpuAddLevel(0xA, 0);
                return;
            }
            cpuAddLevel(-0xA, 0);
            return;
        }
        if (temp_r3 & 0x2000) {
            if (var_r4 != 0) {
                cpuAddLevel(0xF, 0);
                return;
            }
            cpuAddLevel(-0xA, 0);
            return;
        }
        if (var_r4 != 0) {
            cpuAddLevel(0xA, 0);
            return;
        }
        cpuAddLevel(-0xA, 0);
    }
}

void fightKeepState(FightWork *arg0, Chr *arg1, s32 unused2) {
    GSt *g = &gameWork;
    s32 n;
    Player *p;
    s16 v;
    p = &g->players[arg1->index];
    n = arg0->timeLeft;
    if (gameWork.mode != 5 && gameWork.mode != 8 && gameWork.mode != 9) {
        return;
    }
    if (n < 0) {
        n = 0;
    }
    p->keptDamage = arg1->damage;
    v = p->keptDamage;
    if (v >= arg1->maxLife || v < 0) {
        p->keptDamage = arg1->maxLife - 1;
    }
    if (n > 0xE10 || n < 0) {
        n = 0xE10;
    }
    p->keptDamage = p->keptDamage - arg1->maxLife * n / 3600 / 2;
    if (p->keptDamage < 0) {
        p->keptDamage = 0;
    }
    if (arg1->form / 16 == 3 || (arg1->effectFlags & 0x8000)) {
        p->keptForm = 0;
        p->keptBeast = 0;
        return;
    }
    p->keptForm = arg1->form;
    p->keptBeast = arg1->beast;
}

s32 fightScoreRound(FightWork *arg0, s32 arg1) {
    Chr *a;
    Chr *b;
    a = gameWork.chrs[0];
    b = gameWork.chrs[1];
    if (arg0->flags & 0x200) {
        b->loseCount += 1;
        if (a->damage == 0) {
            arg0->flags |= 0x2000;
        }
        if (b->chrState & 0x20) {
            arg0->flags |= 0x1000;
        }
    }
    if (arg0->flags & 0x400) {
        a->loseCount += 1;
        if (b->damage == 0) {
            arg0->flags |= 0x2000;
        }
        if (a->chrState & 0x20) {
            arg0->flags |= 0x1000;
        }
    }
    cpuAdjustLevel(arg0, arg1);
    return 0;
}

s32 fightCancelTime(FightWork *arg0, s32 unused1) {
    Chr *a = gameWork.chrs[0];
    Chr *b = gameWork.chrs[1];
    if (arg0->flags & 0x20) {
        Player *p = a->player;
        p->totalTime = p->totalTime - p->fightTime;
        p->fightTime = 0;
    }
    if (arg0->flags & 0x40) {
        Player *p = b->player;
        p->totalTime = p->totalTime - p->fightTime;
        p->fightTime = 0;
    }
    gameCheckContinue(0);
    return 0;
}

s32 fightNextRound(FightWork *arg0, s32 unused1) {
    Chr *a = gameWork.chrs[0];
    Chr *b = gameWork.chrs[1];
    if (arg0->round >= 0) {
        arg0->round = arg0->round + 1;
    }
    gameWork.round = arg0->round;
    if (gameWork.mode == 8 || gameWork.mode == 9) {
        Player *x = &gameWork.players[0];
        Player *y = &gameWork.players[1];
        if (arg0->round >= 0) {
            x->loseCount = a->loseCount;
            y->loseCount = b->loseCount;
        }
    }
    if (arg0->round < 0) {
        arg0->setup = 3;
    } else {
        arg0->setup = 2;
    }
    arg0->step = 1;
    return 0;
}

void fightRecordWin(FightWork *arg0, Player *arg1, Chr *arg2, Chr *arg3, s32 arg4) {
    s32 temp_r3;

    if (gameWork.mode != 7) {
        if (opponentIsSpecial() != 0) {
            arg1->totalTime = arg1->totalTime - arg1->fightTime;
        }
        arg1->fightTime = 0;
        if (arg4 == 0) {
            arg1->winStreak = arg1->winStreak + 1;
            temp_r3 = arg1->winStreak;
            if (temp_r3 > arg1->bestStreak) {
                arg1->bestStreak = temp_r3;
            }
        } else {
            if (arg2->loseCount == 0) {
                arg1->straightWins = arg1->straightWins + 1;
            }
            arg1->cpuWins = arg1->cpuWins + 1;
            if (gameWork.mode == 2 && arg3->type == 7) {
                gameWork.f688 |= 2;
            }
            if ((gameWork.mode == 2 || (u32)(gameWork.mode - 5) <= 1U) && arg3->type == 4) {
                gameWork.f688 |= 4;
            }
            if (gameWork.mode == 2 && arg3->type == 9) {
                gameWork.f688 |= 8;
            }
            if (gameWork.mode == 5 && arg3->type == 0xF) {
                gameWork.f688 |= 0x10;
            }
        }
        {
            s32 temp_r5 = arg1->wins;
            arg1->wins = temp_r5 + 1;
        }
        recordAddWin(arg1, arg4);
        gameSetWinner(arg1, 1);
        if (!(arg0->flags & 0x40000)) {
            opponentsNext(0);
            return;
        }
        opponentsSetCurrent(0);
    }
}

void fightRecordLoss(FightWork *a, Player *arg1, Chr *b, s32 arg3) {
    s32 *st = &gameWork.mode;
    if (*st != 7) {
        if (opponentIsSpecial() != 0) {
            arg1->totalTime = arg1->totalTime - arg1->fightTime;
        }
        arg1->fightTime = 0;
        if (arg3 == 0) {
            if (*st == 2) {
                playerLose(arg1, 0);
            }
            arg1->winStreak = 0;
        } else if (*st == 2 || *st == 6 || *st == 9) {
            if (opponentIsSpecial() != 0) {
                opponentsNext(0);
            } else {
                playerLose(arg1, 0);
            }
        }
        recordAddLoss(arg1, arg3);
    }
}

s32 fightEnd(FightWork *arg0) {
    s32 sp8[2];
    s32 flag;
    Chr *a = gameWork.chrs[0];
    Chr *b = gameWork.chrs[1];
    Player *ea = a->player;
    Player *eb = b->player;
    s32 av, bv, t;

    if (arg0->flags & 0x200) {
        fightKeepState(arg0, a, 0);
    }
    if (arg0->flags & 0x400) {
        fightKeepState(arg0, b, 0);
    }
    if (arg0->flags & 0x40000) {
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
                arg0->round = -1;
                goto end;
            }
            goto second;
        }
        goto first;
    }
    if (b->loseCount >= t) {
first:
        arg0->flags |= 0x4000;
        if (arg0->flags & 0x20) {
            fightRecordWin(arg0, ea, a, b, flag);
        }
        if (arg0->flags & 0x40) {
            fightRecordLoss(arg0, eb, b, flag);
        }
        arg0->step = 9;
        return 1;
    }
    if (av >= t) {
second:
        arg0->flags |= 0x8000;
        if (arg0->flags & 0x40) {
            fightRecordWin(arg0, eb, b, a, flag);
        }
        if (arg0->flags & 0x20) {
            fightRecordLoss(arg0, ea, a, flag);
        }
        arg0->step = 9;
        return 1;
    }
end:
    arg0->step = 8;
    return 0;
}

s32 fightLoserLeaves(FightWork *arg0, s32 arg1) {
    s32 pad[2];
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
    if (!(arg0->flags & 0x40000)) {
        switch (arg1) {
        case 0:
            if (arg0->flags & 0x40) {
                if (gameWork.mode != 2 && gameWork.mode != 6 && gameWork.mode != 9) {
                    playerLose(b, 0);
                }
                r = 1;
            }
            break;
        case 1:
            if (arg0->flags & 0x20) {
                if (gameWork.mode != 2 && gameWork.mode != 6 && gameWork.mode != 9) {
                    playerLose(a, 0);
                }
                r = 1;
            }
            break;
        }
    }
    if (arg0->flags & 0x30000) {
        return r;
    }
    return 0;
}
