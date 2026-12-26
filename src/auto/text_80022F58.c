/* 0x80022F58-0x80026218. Original file name unknown; boundaries from constant pools. */
#include "common.h"
#include "auto/text_80006680.h"
#include "auto/text_80007778.h"
#include "auto/text_8000984C.h"
#include "auto/text_8000A300.h"
#include "auto/text_8000C85C.h"
#include "auto/text_8000D294.h"
#include "auto/text_80021D60.h"
#include "auto/text_80022F58.h"
#include "auto/text_8002E124.h"
#include "auto/text_80036D40.h"
#include "auto/text_8003A81C.h"
#include "auto/text_8003B800.h"
#include "auto/text_8003CC08.h"
#include "auto/text_8003DD68.h"
#include "auto/text_80051E30.h"
#include "auto/text_8008DFB4.h"
#include "auto/text_800B083C.h"
#include "auto/text_800E7A18.h"

GSt gameWork;

void gameInit(s32 arg0) {
    s32 *h;
    switch (arg0) {
    case 0:
        h = taskCreate(2, gameTask, 8);
        *h = 0;
        taskRun();
        break;
    case 1:
        gameWork.mode = 0;
        break;
    case 2:
        gameSend(0);
        gameWork.mode = 0;
        break;
    }
}

void gameSetLife(Options *options, s32 arg1, s32 arg2) {
    GSt *g = &gameWork;
    switch (options->life) {
    case 0: arg2 = 0x7D; break;
    case 1: arg2 = 0x73; break;
    case 2: arg2 = 0x69; break;
    case 3: arg2 = 0x64; break;
    case 4: arg2 = 0x5F; break;
    case 5: arg2 = 0x5A; break;
    case 6: arg2 = 0x55; break;
    case 7: arg2 = 0x50; break;
    }
    g->cpuLife = arg2;
    g->players[0].life = arg2;
    g->players[1].life = arg2;
    g->players[2].life = arg2;
    g->players[3].life = arg2;
}

extern void gameSetLife();
void gameApplyOptions(Options *options) {
    gameWork.roundTime = options->roundTime;
    gameWork.winsNeeded = options->winsNeeded;
    gameWork.teamSize = options->teamSize;
    gameWork.sound = options->sound;
    gameWork.walls = options->walls;
    gameWork.blood = options->blood;
    gameWork.players[0].chrFlags = options->chrFlags[0];
    gameWork.players[1].chrFlags = options->chrFlags[1];
    gameWork.players[2].chrFlags = options->chrFlags[2];
    gameWork.players[3].chrFlags = options->chrFlags[3];
    gameSetLife(options);
    sndFlagsClear(0x24);
    switch (options->sound) {
    case 0:
        sndFlagsOr(0x24);
        break;
    case 1:
        sndFlagsOr(0x20);
        break;
    case 2:
        sndFlagsOr(4);
        break;
    case 3:
        break;
    }
}

void gameApplyDebugMenu(u8 *arg0) {
    GSt *g = &gameWork;
    g->cpuLevel = *(s16 *)(arg0 + 0x34);
    g->players[0].chrFlags = *(s16 *)(arg0 + 0xC);
    g->players[1].chrFlags = *(s16 *)(arg0 + 0xE);
    g->players[2].chrFlags = *(s16 *)(arg0 + 0x10);
    g->players[3].chrFlags = *(s16 *)(arg0 + 0x12);
    g->players[0].life = *(s16 *)(arg0 + 0x46);
    g->players[1].life = *(s16 *)(arg0 + 0x48);
    g->players[2].life = *(s16 *)(arg0 + 0x4A);
    g->players[3].life = *(s16 *)(arg0 + 0x4C);
}

void gameClear(s32 arg0) {
    GSt *g = &gameWork;
    s32 i;
    s32 pad[4];
    g->flags = 0;
    g->f8 = 0;
    g->phase = 0;
    g->mode = 0;
    g->f14 = 0;
    g->playerCount = 0;
    g->f1C = 0;
    g->f20 = 0;
    g->f24 = 0;
    g->f28 = 0;
    g->cpuControl = 0x10;
    g->cpuChr = 0xB;
    g->cpuColor = 0;
    g->cpuChrFlags = 1;
    g->cpuLife = 0x4B;
    g->opponentCount = 9;
    g->f4C = 0;
    g->stage = 0;
    g->fightNo = 0;
    g->cpuLevel = 0;
    g->playerMax = 4;
    g->f9C = 0;
    g->opponent = 0;
    g->round = 0;
    for (i = 0; i < 4; i++) {
        playerInit(&g->players[i], i, arg0);
    }
    g->fight = 0;
    gameWork.chrs[0] = 0;
    gameWork.chrs[1] = 0;
    g->chrs[2] = 0;
    g->chrs[3] = 0;
    g->f690 = 0;
    g->loadedStage = -1;
    g->loadedChrs[0] = -1;
    g->loadedColors[0] = -1;
    g->loadedChrs[1] = -1;
    g->loadedColors[1] = -1;
    g->loadedChrs[2] = -1;
    g->loadedColors[2] = -1;
    g->loadedChrs[3] = -1;
    g->loadedColors[3] = -1;
    g->f678 = 0;
    g->f67C = 0;
    g->f680 = 0;
    g->f684 = 0;
    g->f688 = 0;
    g->cheatsOn = 0;
}

void gameStart(s32 arg0) {
    GSt *g = &gameWork;
    s32 pad[4];
    s32 *q;
    s32 i;
    pad[0] = 0;
    if (sysWork.sysMode == 9) {
        u8 *a = (u8 *)dbgOptions;
        g->cpuLevel = *(s16 *)(a + 0x34);
        g->players[0].chrFlags = *(s16 *)(a + 0xC);
        g->players[1].chrFlags = *(s16 *)(a + 0xE);
        g->players[2].chrFlags = *(s16 *)(a + 0x10);
        g->players[3].chrFlags = *(s16 *)(a + 0x12);
        g->players[0].life = *(s16 *)(a + 0x46);
        g->players[1].life = *(s16 *)(a + 0x48);
        g->players[2].life = *(s16 *)(a + 0x4A);
        g->players[3].life = *(s16 *)(a + 0x4C);
    }
    if (g->mode == 6) g->winsNeeded = 2;
    if (g->mode == 5) g->winsNeeded = 1;
    if (g->mode == 8) g->winsNeeded = g->teamSize;
    if (g->mode == 9) g->winsNeeded = g->teamSize;
    g->f4C = 0;
    i = 0;
    g->stage = 0;
    g->fightNo = 0;
    g->cpuLevel = 0;
    g->f9C = 0;
    g->opponent = 0;
    g->round = 0;
    g->fight = 0;
    for (; i < g->playerMax; i++) {
        playerInitSelection(&g->players[i], 0);
    }
    gameWork.chrs[0] = 0;
    gameWork.chrs[1] = 0;
    g->chrs[2] = 0;
    g->chrs[3] = 0;
    gameSetLife(&optionData);
    g->round = 0;
    g->players[0].loseCount = 0;
    g->players[0].keptDamage = 0;
    g->players[0].keptForm = 0;
    g->players[0].keptBeast = 0x1E00;
    g->players[1].loseCount = 0;
    g->players[1].keptDamage = 0;
    g->players[1].keptForm = 0;
    g->players[1].keptBeast = 0x1E00;
    g->players[2].loseCount = 0;
    g->players[2].keptDamage = 0;
    g->players[2].keptForm = 0;
    g->players[2].keptBeast = 0x1E00;
    g->players[3].loseCount = 0;
    g->players[3].keptDamage = 0;
    g->players[3].keptForm = 0;
    g->players[3].keptBeast = 0x1E00;
    opponentsSetCurrent(arg0);
    cpuInitLevel(0);
    g->f678 = 0;
    q = &g->cheatsOn;
    g->f67C = 0;
    g->f680 = 0;
    g->f684 = 0;
    g->f688 = 0;
    g->cpuChrFlags &= 0xF;
    if (*q != 0 && (optionData.cheats & 1)) {
        g->cpuChrFlags |= 0x10;
    }
    if (*q != 0 && (optionData.cheats & 2)) {
        g->cpuChrFlags |= 0x20;
    }
    if (*q != 0 && (optionData.cheats & 4)) {
        g->cpuChrFlags |= 0x40;
    }
}

void gamePreload(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5) {
    char buf[0x100];
    GSt *g = &gameWork;
    if (a0 > 0 && g->loadedStage != a0) {
        g->loadedStage = a0;
        aramFileFreeByFlags(0x10000, 0);
    }
    if (a1 > 0) {
        if (g->loadedChrs[0] != a1) {
            g->loadedChrs[0] = a1;
            g->loadedColors[0] = a2;
            aramFileFreeByFlags(0x440000, 0);
        } else if (g->loadedColors[0] != a2) {
            g->loadedColors[0] = a2;
            aramFileFreeByFlags(0x400000, 0);
        }
    }
    if (a3 > 0) {
        if (g->loadedChrs[1] != a3) {
            g->loadedChrs[1] = a3;
            g->loadedColors[1] = a4;
            aramFileFreeByFlags(0x880000, 0);
        } else if (g->loadedColors[1] != a4) {
            g->loadedColors[1] = a4;
            aramFileFreeByFlags(0x800000, 0);
        }
    }
    aramFileCompact(0);
    switch (a5) {
    case 0:
        if (a0 > 0) {
            packMakePath(buf, 4, 0, 0, 0, 0);
            aramFileLoad((s32)buf, 0x2000);
            packMakePath(buf, 2, a0, 0, 0, 0);
            aramFileLoad((s32)buf, 0x10000);
        }
        if (a1 > 0) {
            packMakePath(buf, 1, 0, 0, 0, 0);
            aramFileLoad((s32)buf, 0x2000);
            packMakePath(buf, 1, a1, 0xA, 0, 0);
            aramFileLoad((s32)buf, 0x40000);
            packMakePath(buf, 1, a1, 0x1E, 0, 0);
            aramFileLoad((s32)buf, 0x40000);
            packMakePath(buf, 1, a1, a2, 0, 0);
            aramFileLoad((s32)buf, 0x400000);
        }
        if (a3 > 0) {
            packMakePath(buf, 1, 0, 0, 0, 0);
            aramFileLoad((s32)buf, 0x2000);
            packMakePath(buf, 1, a3, 0xA, 0, 0);
            aramFileLoad((s32)buf, 0x80000);
            packMakePath(buf, 1, a3, 0x1E, 0, 0);
            aramFileLoad((s32)buf, 0x80000);
            packMakePath(buf, 1, a3, a4, 0, 0);
            aramFileLoad((s32)buf, 0x800000);
        }
        break;
    case 1:
    case 2:
        if (a0 > 0) {
            packMakePath(buf, 4, 0, 0, 0, 0);
            fileReqLoadAram((s32)buf, 0x2000);
            packMakePath(buf, 2, a0, 0, 0, 0);
            fileReqLoadAram((s32)buf, 0x10000);
        }
        if (a1 > 0) {
            packMakePath(buf, 1, 0, 0, 0, 0);
            fileReqLoadAram((s32)buf, 0x2000);
            packMakePath(buf, 1, a1, 0xA, 0, 0);
            fileReqLoadAram((s32)buf, 0x40000);
            packMakePath(buf, 1, a1, 0x1E, 0, 0);
            if (a5 == 2) {
                fileReqLoadAram((s32)buf, 0x40000);
            }
            packMakePath(buf, 1, a1, a2, 0, 0);
            fileReqLoadAram((s32)buf, 0x400000);
        }
        if (a3 > 0) {
            packMakePath(buf, 1, 0, 0, 0, 0);
            fileReqLoadAram((s32)buf, 0x2000);
            packMakePath(buf, 1, a3, 0xA, 0, 0);
            fileReqLoadAram((s32)buf, 0x80000);
            packMakePath(buf, 1, a3, 0x1E, 0, 0);
            if (a5 == 2) {
                fileReqLoadAram((s32)buf, 0x80000);
            }
            packMakePath(buf, 1, a3, a4, 0, 0);
            fileReqLoadAram((s32)buf, 0x800000);
        }
        break;
    }
}

void gameFixOpponent(s32 unused0) {
    GSt *g = &gameWork;
    Player *p;
    s32 a = -1;
    s32 b = -1;
    s32 cur, flag, i, found;
    s32 pad;
    if (g->players[0].state == 2) {
        a = g->players[0].chr;
        p = &g->players[0];
        b = g->players[0].color;
    }
    if (g->players[1].state == 2) {
        a = g->players[1].chr;
        p = &g->players[1];
        b = g->players[1].color;
    }
    cur = g->cpuChr;
    flag = g->cpuColor;
    if (g->mode == 2 && fn_80024928() == 0 && a != 9 && a == cur) {
        s32 t = p->spareChr;
        p->spareChr = cur;
        cur = t;
        g->opponent->chr = t;
        g->cpuChr = t;
    }
    if (g->mode != 4) {
        if (g->players[0].state != 2) {
            flag = 1;
        }
        if (g->players[1].state != 2) {
            flag = 0;
        }
    }
    if (g->mode == 9) {
        found = 0;
        for (i = 0; i < g->teamSize; i++) {
            if (p->members[i] == cur) {
                found = 1;
                break;
            }
        }
        if (found != 0 && p->memberColors[i] == flag) {
            if (flag == 0) {
                flag++;
            } else {
                flag = 0;
            }
        }
    } else if (a == cur && b == flag) {
        if (flag == 0) {
            flag++;
        } else {
            flag = 0;
        }
    }
    g->cpuColor = flag;
}

void gamePreloadFight(s32 arg0) {
    GSt *g = &gameWork;
    s32 a = -1;
    s32 b = -1;
    s32 c = -1;
    s32 d = -1;
    if (g->mode == 8 || g->mode == 9) {
        if (g->players[0].state == 2) {
            g->players[0].chr = g->players[0].members[g->players[0].loseCount];
            g->players[0].color = g->players[0].memberColors[g->players[0].loseCount];
        }
        if (g->players[1].state == 2) {
            g->players[1].chr = g->players[1].members[g->players[1].loseCount];
            g->players[1].color = g->players[1].memberColors[g->players[1].loseCount];
        }
        if (g->players[0].state != 2) {
            g->cpuChr = g->cpuMembers[g->players[0].loseCount];
        }
        if (g->players[1].state != 2) {
            g->cpuChr = g->cpuMembers[g->players[1].loseCount];
        }
    }
    if (g->players[0].state == 2) {
        a = g->players[0].chr;
        b = g->players[0].color;
    }
    if (g->players[1].state == 2) {
        c = g->players[1].chr;
        d = g->players[1].color;
    }
    if (g->players[0].state != 2) {
        gameFixOpponent(arg0);
        a = g->cpuChr;
        b = g->cpuColor;
    }
    if (g->players[1].state != 2) {
        gameFixOpponent(arg0);
        c = g->cpuChr;
        d = g->cpuColor;
    }
    if (g->mode == 7) {
        a = g->players[0].chr;
        b = g->players[0].color;
        c = g->players[1].chr;
        d = g->players[1].color;
    }
    gamePreload(g->stage, a, b, c, d, 2);
}

void gameCreateFighters(s32 arg0) {
    GSt *g = &gameWork;
    s32 v = g->cpuControl;
    s32 t;
    if (g->mode == 4) {
        v = 0x11;
    }
    fightCreate(0);
    if (g->mode == 7) {
        chrCreate(0, 0x10, g->players[0].chr, g->players[0].color, g->players[0].chrFlags, g->players[0].life, 0);
        chrCreate(1, 0x10, g->players[1].chr, g->players[1].color, g->players[1].chrFlags, g->players[1].life, 0);
        return;
    }
    if (g->players[0].state == 2) {
        t = g->players[0].chr;
        if (t == 0) {
            g->players[0].chr = t + 1;
        }
        chrCreateForPlayer(&g->players[0], arg0);
        playerStartFight(&g->players[0], 0);
    }
    if (g->players[1].state == 2) {
        t = g->players[1].chr;
        if (t == 0) {
            g->players[1].chr = t + 1;
        }
        chrCreateForPlayer(&g->players[1], arg0);
        playerStartFight(&g->players[1], 0);
    }
    if (g->players[0].state != 2) {
        chrCreate(0, v, g->cpuChr, g->cpuColor, g->cpuChrFlags, g->cpuLife, 0);
    }
    if (g->players[1].state != 2) {
        chrCreate(1, v, g->cpuChr, g->cpuColor, g->cpuChrFlags, g->cpuLife, 0);
    }
    switch (g->mode) {
    case 4:
        gameWork.chrs[0]->chrFlags |= 2;
        gameWork.chrs[1]->chrFlags |= 2;
        break;
    case 0: case 1: case 2: case 3:
        break;
    case 5:
        break;
    default:
        break;
    }
}

Chr *gameGetChr(s32 arg0) {
    return gameWork.chrs[arg0];
}

s32 gameStartNameEntry(s32 arg0) {
    GSt *g = &gameWork;
    Player *sel;
    s32 r;
    s32 r2;
    if (g->players[0].state != 0) {
        sel = &g->players[0];
    } else if (g->players[1].state != 0) {
        sel = &g->players[1];
    }
    r = rankingFind(sel, arg0);
    if (r >= 0) {
        nameEntryCreate(sel, arg0);
    } else if (arg0 == 0) {
        r2 = rankingFind(sel, 1);
        if (optionData.initials[0] == 0) {
            if (r2 >= 0) {
                rankingInsert(r2, sel, (u8 *) "???", 1);
            }
        } else if (r2 >= 0) {
            rankingInsert(r2, sel, (u8 *)optionData.initials, 1);
        }
    }
    return r;
}

s32 gameSaveRanking(Player *player, u8 *name) {
    s32 r;
    s32 pad[2];
    optionData.initials[0] = name[0];
    optionData.initials[1] = name[1];
    optionData.initials[2] = name[2];
    switch (gameWork.mode) {
    case 2:
        r = rankingFind(player, 0);
        if (r >= 0) {
            rankingInsert(r, player, (u8 *)optionData.initials, 0);
        }
        r = rankingFind(player, 1);
        if (r >= 0) {
            rankingInsert(r, player, (u8 *)optionData.initials, 1);
        }
        break;
    case 5:
        r = rankingFind(player, 2);
        if (r >= 0) {
            rankingInsert(r, player, (u8 *)optionData.initials, 2);
        }
        break;
    case 6:
        r = rankingFind(player, 3);
        if (r >= 0) {
            rankingInsert(r, player, (u8 *)optionData.initials, 3);
        }
        break;
    case 0: case 1:
    case 7: case 8: case 9: case 10: case 11: case 12: case 13:
        break;
    }
    return 0;
}

s32 fn_800240B4(s32 unused0) {
    return 0;
}

s32 fn_800240BC(s32 unused) {
    GSt *g = &gameWork;
    Player *p;
    s32 flag = 0;
    s32 a, b, c, d;
    if (g->players[0].state != 0) {
        p = &g->players[0];
        flag = 1;
    } else if (g->players[1].state != 0) {
        p = &g->players[1];
        flag = 0;
    }
    g->f14 = 5;
    g->f684 = 3;
    g->cpuLevel = 0xFF;
    a = g->loadedChrs[0];
    b = g->loadedChrs[1];
    c = g->loadedColors[0];
    d = g->loadedColors[1];
    g->stage = g->loadedStage;
    fightCreate(0);
    chrCreateForPlayer(p, 0);
    if (flag == 0) {
        chrCreate(0, 0x10, a, c, 0, 0x4B, 0);
    } else {
        chrCreate(1, 0x10, b, d, 0, 0x4B, 0);
    }
    gameWork.chrs[0]->chrFlags |= 2;
    gameWork.chrs[1]->chrFlags |= 2;
    return 0;
}

s32 gameStartOpeningMovie(s32 unused) {
    GSt *g = &gameWork;
    Player *sel;
    s32 v;
    if (g->players[0].state == 2) {
        sel = &g->players[0];
    } else if (g->players[1].state == 2) {
        sel = &g->players[1];
    }
    if ((u32) g->f684 != 0) {
        return 0;
    }
    g->f684 = 1;
    if (g->mode != 2) {
        return 0;
    }
    if (g->fightNo != 0) {
        return 0;
    }
    if (gameCountPlayers(0) == 2) {
        return 0;
    }
    if (sel->creditCount > 1) {
        return 0;
    }
    gameSetMoviePhase();
    fadeSetFlags(1);
    if (sel->index == 0) {
        v = 0x10;
    } else {
        v = 0x11;
    }
    switch (sel->chr) {
    case 1: case 2: case 3: case 4: case 6: case 7: case 8:
    case 10: case 11: case 12: case 13: case 14: case 16: case 17:
        movieStart(0x14, v | 0x100);
        break;
    default:
        return 0;
    }
    return 1;
}

s32 gameStartEndingMovie(s32 arg0) {
    GSt *g = &gameWork;
    Player *sel;
    s32 v;
    if (g->players[0].state != 0) {
        sel = &g->players[0];
    } else if (g->players[1].state != 0) {
        sel = &g->players[1];
    }
    gameSetMoviePhase();
    fadeSetFlags(1);
    g->f684 = 2;
    v = 1;
    if (optionData.moviesSeen != 0) {
        if (sel->index == 0) {
            v = 0x10;
        } else {
            v = 0x11;
        }
    }
    switch (sel->chr) {
    case 1: case 2: case 3: case 4: case 6: case 7: case 8:
    case 10: case 11: case 12: case 13: case 14: case 16: case 17:
        movieStart(0x15, v | 0x100);
        break;
    default:
        movieStart(0x16, v | 0x100);
        break;
    }
    return 1;
}

s32 gameStartChrMovie(s32 unused) {
    GSt *g = &gameWork;
    Player *sel;
    s32 v;
    if (g->players[0].state != 0) {
        sel = &g->players[0];
    } else if (g->players[1].state != 0) {
        sel = &g->players[1];
    }
    if (g->mode != 2) {
        gameEnd(0);
        return 0;
    }
    gameSetMoviePhase();
    fadeSetFlags(1);
    if ((optionData.moviesSeen & (1 << sel->chr)) == 0) {
        v = 1;
    } else if (sel->index == 0) {
        v = 0x10;
    } else {
        v = 0x11;
    }
    switch (sel->chr) {
    case 1: case 2: case 3: case 4: case 6: case 7: case 8:
    case 10: case 11: case 12: case 13: case 14: case 16: case 17:
        movieStart(sel->chr, v | 0x100);
        break;
    default:
        gameStartEndingMovie(v);
        return 0;
    }
    return 1;
}

s32 gameSetMoviePhase(void) {
    gameWork.f14 = 7;
    return 0;
}

void gameGotoSelect(s32 a, s32 b) {
    GSt *g = &gameWork;
    switch (g->phase) {
    case 0:
        gameStart(0);
        g->flags = b;
        g->phase = 6;
        g->f20 = 0;
        break;
    case 1:
        fightSend(3);
        g->flags = b;
        g->f20 = 0;
        break;
    case 6:
        if (g->flags & 0xC) {
            fightSend(2);
            g->f20 = 0;
        }
        break;
    case 3:
        if (g->flags & 0xC) {
            fightSend(2);
            g->flags = 2;
            g->phase = 4;
            g->f20 = 0;
        }
        break;
    case 2:
    case 4:
    case 5:
    case 7:
        break;
    }
}

void gameStartSelect(s32 a, s32 b) {
    GSt *g = &gameWork;
    s32 *state = &g->phase;
    switch (*state) {
    case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7:
        g->flags = a | 1;
        g->phase = 6;
        g->f20 = 0;
        g->f684 = 0;
        selectCreate(b);
        break;
    }
}

void gameStartFight(s32 a) {
    GSt *g = &gameWork;
    s32 *state = &g->phase;
    switch (*state) {
    case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7:
        g->flags = a | 1;
        g->phase = 3;
        g->f20 = 0;
        gamePreloadFight(0);
        gameCreateFighters(0);
        break;
    }
}

void gameGotoGameOver(s32 arg0) {
    GSt *g = &gameWork;
    switch (g->phase) {
    case 2:
    case 7:
        break;
    case 0:
    case 1:
    case 3:
    case 4:
    case 5:
    case 6:
        switch (g->mode) {
        case 0: case 1: case 3: case 4: case 7: case 8:
        case 10: case 11: case 12: case 13:
            break;
        case 2:
        case 6:
        case 9:
            fightSend(0);
            g->flags = arg0;
            g->phase = 2;
            g->f20 = 0;
            break;
        case 5:
            g->flags = 1;
            g->phase = 7;
            g->f20 = 0;
            g->f684 = 3;
            fightSend(6);
            break;
        }
        break;
    }
}

void gameEnd(s32 unused) {
    GSt *g = &gameWork;
    s32 *state = &g->phase;
    switch (*state) {
    case 0: case 1: case 2: case 3: case 4: case 5: case 6:
        gameRemovePlayers(0); break;
    case 7: gameRemovePlayers(2); break;
    }
    sysWork.result = -1;
    sysWork.sysMode = 3;
    g->flags = 0;
    g->phase = 0;
    g->f20 = 0;
    g->mode = 0;
}

void gameRemovePlayers(s32 arg0) {
    s32 i;
    for (i = 0; i < gameWork.playerMax; i++) {
        if (gameWork.players[i].flags & 1) {
            playerLeave(&gameWork.players[i], arg0);
        }
    }
}

s32 opponentIsFinal(void) {
    GSt *g = &gameWork;
    if (g->phase == 0) {
        return 0;
    }
    if (g->mode == 5 && g->fightNo >= 0x3E8) {
        return 1;
    }
    if (g->opponent->flags & 4) {
        return 1;
    }
    return 0;
}

s32 opponentIsSpecial(void) {
    GSt *g = &gameWork;
    if (g->phase == 0) {
        return 0;
    }
    if (g->opponent->flags & 0x40) {
        return 1;
    }
    return 0;
}

s32 opponentsAreFinished(void) {
    GSt *g = &gameWork;
    if (g->phase == 0) {
        return 0;
    }
    if (g->f9C & 4) {
        return 1;
    }
    return 0;
}

s32 fn_80024928(void) {
    GSt *g = &gameWork;
    if (g->opponent->flags & 2) {
        return 1;
    }
    return 0;
}

s32 gameCountPlayers(s32 arg0) {
    GSt *g = &gameWork;
    Player *p = &g->players[0];
    s32 n = 0;
    s32 i;
    for (i = 0; i < g->playerMax; i++) {
        s16 v = p->state;
        if (v == 2) {
            n++;
        }
        if (arg0 != 0 && v == 3) {
            n++;
        }
        p++;
    }
    g->playerCount = n;
    return n;
}

static inline s32 CountActive(GSt *g) {
    Player *e = g->players;
    s32 cnt = g->playerMax;
    s32 n = 0;
    s32 i;
    for (i = 0; i < cnt; i++) {
        if ((g->players[0].flags & 1) && e[i].state == 0) {
            n++;
        }
        g = (GSt *)((Player *)g + 1);
    }
    return n;
}

s32 gameCountActive(s32 unused) {
    return CountActive(&gameWork);
}

s32 gameCountContinue(s32 unused) {
    GSt *g = &gameWork;
    Player *p = &g->players[0];
    s32 n = 0;
    s32 i;
    for (i = 0; i < g->playerMax; i++) {
        if (p->state == 3) {
            n++;
        }
        p++;
    }
    return n;
}

s32 gameGetContinueCount(s32 unused0) {
    GSt *g = &gameWork;
    Player *b;
    Player *p;
    s32 i;
    p = b = g->players;
    for (i = 0; i < g->playerMax; i++) {
        if (p->state == 3) {
            b += i;
            return b->stateTime / 114;
        }
        p++;
    }
    return -1;
}

void gameCheckContinue(void) {
    GSt *g = &gameWork;
    Player *e;
    Player *e2;
    s32 i;
    s32 n;
    s32 tmp[4];
    e = e2 = &g->players[0];
    switch (gameWork.mode) {
    case 0: case 1: case 3: case 4: case 5: case 7: case 8:
    case 10: case 11: case 12: case 13:
        break;
    case 2:
    case 6:
    case 9:
        for (i = 0; i < g->playerMax; i++) {
            if (e->state == 3 && e->stateTime < 0) {
                e->stateTime = 0x474;
            }
            e++;
        }
        n = 0;
        for (i = 0; i < g->playerMax; i++) {
            if (e2->state == 2) {
                n++;
            }
            e2++;
        }
        g->playerCount = n;
        if (n == 0) {
            switch (g->phase) {
            case 1:
                break;
            case 0: case 2: case 3: case 4: case 5: case 6: case 7:
                fightSend(1);
                g->flags = 0;
                g->phase = 1;
                g->f20 = 0;
                break;
            }
        }
        break;
    }
}

s32 gameCountJoined(s32 arg0) {
    GSt *g = &gameWork;
    Player *p = &g->players[0];
    s32 n = 0;
    s32 i;
    for (i = 0; i < g->playerMax; i++) {
        s16 v = p->state;
        if (v == 1) {
            n++;
        }
        if (v == 2) {
            n++;
        }
        p++;
    }
    return n;
}

void gameSetWinner(Player *player, s32 arg1) {
    s32 n = 0;
    s32 i;
    switch (arg1) {
    case 0:
        for (i = 0; i < gameWork.playerMax; i++) {
            if (gameWork.players[i].flags & 4) {
                n++;
            }
        }
        if (n == 0) {
            player->flags |= 4;
        }
        break;
    case 1:
        for (i = 0; i < gameWork.playerMax; i++) {
            gameWork.players[i].flags &= ~4;
        }
        player->flags |= 4;
        break;
    }
}

s32 gameSkipPressed(s32 arg0) {
    GSt *g = &gameWork;
    PadInput *q = padStates;
    Player *e = &g->players[0];
    s32 i;
    for (i = 0; i < g->playerMax; i++) {
        s32 f = 0;
        s16 t = e[i].state;
        if (t == 2 && e[i].stateTime > 10) {
            f = 1;
        }
        if (t == 3 && e[i].stateTime < 0) {
            f = 1;
        }
        if (f) {
            if (arg0 == 0) {
                if (q[i].pressed & 0x1000) {
                    return 1;
                }
            } else {
                if (q[i].pressed & 0x100) {
                    return 1;
                }
                if (q[i].pressed & 0x1000) {
                    return 1;
                }
            }
        }
        if (g->mode == 10 && (q[i].pressed & 0x1000)) {
            return 1;
        }
    }
    return 0;
}

void gameSend(s32 arg0) {
    gameWork.f4 = arg0;
    taskSendAll(2);
}

s32 gameTask(s32 *arg0, u32 arg1) {
    GSt *g = &gameWork;
    s32 *mode;
    s32 i;
    s32 n;
    Player *p;

    if (arg1 != 0) {
        if (arg1 & 2) {
            u32 st = g->f4;
            if (st == 0) {
                *arg0 = 0;
                return 1;
            } else if (st == 1) {
                return 1;
            } else if (st == 2) {
                return 1;
            } else if (st == 3) {
                g->flags |= 0x40;
                return 1;
            } else if (st == 4) {
                gameEnd(0);
                return 1;
            }
        }
        return 0;
    }
    switch (*arg0) {
    case 0:
        gameClear(0);
        *arg0 += 1;
    case 1:
        mode = &sysWork.sysMode;
        if (*mode == 7) {
            break;
        }
        gameUpdate(0);
        for (i = 0; i < g->playerMax; i++) {
            playerUpdate(&g->players[i], 0);
        }
        n = 0;
        p = g->players;
        for (i = 0; i < g->playerMax; i++) {
            if (p->state == 2) {
                n++;
            }
            p++;
        }
        g->playerCount = n;
        gameUpdatePlayers(0);
        if (*mode == 9) {
            break;
        }
        gameUpdatePause(0);
        if (g->mode != 0 && g->f14 != 7) {
            for (i = 0; i < g->playerMax; i++) {
                playerDraw(&g->players[i], 0);
            }
        }
        break;
    case 0xF0:
        *arg0 = 0xF1;
        break;
    case 0xF1:
        taskDelete(arg0);
        break;
    }
    return 0;
}

void fn_80025060(s32 unused0, s32 unused1) {

}

s32 fn_80025064(void) {
    return 0;
}

void gameUpdatePlayers(s32 unused0) {
    register s32 i;
    s32 j;
    s32 cnt;
    Player *p;
    Player *e;

    e = p = gameWork.players;
    if (sysWork.sysMode == 9) {
        return;
    }
    switch (gameWork.phase) {
    case 0:
    case 4:
        break;
    case 1:
    case 2:
    case 3:
    case 5:
    case 6:
    case 7:
        cnt = 0;
        for (i = 0; i < gameWork.playerMax; i++) {
            long t = p->state;
            if (t == 2) {
                cnt++;
            }
            if (t == 3) {
                ++cnt;
            }
            p += 1;
        }
        gameWork.playerCount = cnt;
        if (!cnt) {
            break;
        }
        padAll.held = padAll.pressed = padAll.repeat = padAll.released = 0;
        padAll.err = 0;
        for (j = 0; j < gameWork.playerMax; j++) {
            if (e[j].state == 2 && e[j].stateTime > 10) {
                padAll.held |= padStates[j].held;
                padAll.pressed |= padStates[j].pressed;
                padAll.repeat |= padStates[j].repeat;
                padAll.released |= padStates[j].released;
                if (padStates[j].err < 0) {
                    padAll.err = -1 - j;
                }
            }
        }
        break;
    }
}

static inline void ResetRound(void) {
    gameSetLife(&optionData);
    gameWork.round = 0;
    gameWork.players[0].loseCount = 0;
    gameWork.players[0].keptDamage = 0;
    gameWork.players[0].keptForm = 0;
    gameWork.players[0].keptBeast = 0x1E00;
    gameWork.players[1].loseCount = 0;
    gameWork.players[1].keptDamage = 0;
    gameWork.players[1].keptForm = 0;
    gameWork.players[1].keptBeast = 0x1E00;
    gameWork.players[2].loseCount = 0;
    gameWork.players[2].keptDamage = 0;
    gameWork.players[2].keptForm = 0;
    gameWork.players[2].keptBeast = 0x1E00;
    gameWork.players[3].loseCount = 0;
    gameWork.players[3].keptDamage = 0;
    gameWork.players[3].keptForm = 0;
    gameWork.players[3].keptBeast = 0x1E00;
}

static inline void ResetPlayers(void) {
    GSt *g = &gameWork;
    Player *p = g->players;
    s32 i;
    for (i = 0; i < g->playerMax; i++) {
        recordAddUse(&p[i], 0);
        p[i].playTime = 0;
        p[i].flags &= ~0x40;
    }
}

static inline void NextRound(void) {
    GSt *g = &gameWork;
    s32 *state = &g->phase;
    switch (*state) {
    case 0: case 1: case 2:
        break;
    case 3: case 4: case 5: case 6: case 7:
        if (opponentsAreFinished() == 0) {
            opponentsSetCurrent(0);
            gameStartFight(8);
        } else {
            g->flags = 1;
            g->phase = 7;
            g->f20 = 0;
            gameStartChrMovie(0);
        }
        break;
    }
}

void gameUpdatePause(s32 unused0) {
    GSt *g = &gameWork;

    switch (g->phase) {
    case 0:
        break;
    case 1: case 2: case 3: case 5: case 6: case 7:
        if (g->flags & 0x20) {
            if (pauseUpdate(&padAll) < 0) {
                taskSendAll(1);
                gameEnd(0);
            }
        } else {
            fn_8000ABE8(0);
        }
        break;
    case 4:
        fn_8000ABE8(1);
        break;
    }
}

void gameNextState(s32 unused) {
    GSt *g = &gameWork;
    s32 t = taskGetCount();

    heapCountUsed((Heap *) ((s32)mainHeap));
    if (g->mode == 0) {
        gameEnd(0);
    } else if (t <= 3) {
        padRumbleStopAll();
        g->flags &= ~0x40;
        switch (g->phase) {
        case 0:
        case 5:
            break;
        case 2:
            gameEnd(0);
            break;
        case 4: {
            s32 n = 0;
            GSt *p = g;
            s32 i;
            for (i = 0; i < g->playerMax; i++) {
                s16 v = p->players[0].state;
                if ((v == 2 || v == 3) && !(p->players[0].flags & 0x40)) {
                    n++;
                }
                p = (GSt *)((Player *)p + 1);
            }
            if (n == 0) {
                g->f14 = 4;
                g->stage = g->startStage;
                gameStartFight(8);
            } else {
                gameStartSelect(8, 0);
            }
            break;
        }
        case 7:
            switch (g->mode) {
            case 2:
                switch (g->f684) {
                case 0:
                case 1:
                    gameStartEndingMovie(0);
                    break;
                case 2:
                    fn_800240BC(0);
                    break;
                case 3:
                    gameEnd(0);
                    break;
                }
                break;
            default:
                gameEnd(0);
                break;
            }
            break;
        case 3:
            switch (g->mode) {
            case 0: case 1: case 10: case 11: case 12: case 13:
                break;
            case 2:
                ResetRound();
                NextRound();
                break;
            case 5:
            case 6:
                NextRound();
                break;
            case 9:
                if (g->flags & 0x100) {
                    g->f14 = 4;
                    gameStartFight(8);
                } else {
                    ResetRound();
                    NextRound();
                }
                break;
            case 3:
            case 7:
            case 8:
                if (g->flags & 0x100) {
                    g->f14 = 4;
                    gameStartFight(8);
                } else {
                    g->fightNo++;
                    ResetRound();
                    ResetPlayers();
                    gameStartSelect(8, 0);
                }
                break;
            case 4:
                ResetPlayers();
                gameStartSelect(8, 0);
                break;
            }
            break;
        case 1:
            switch (g->mode) {
            case 2:
            case 6:
                g->f14 = 4;
                ResetRound();
                gameStartFight(8);
                break;
            case 9:
                g->f14 = 4;
                ResetRound();
                gameStartFight(8);
                break;
            case 0: case 1: case 3: case 4: case 5: case 7: case 8:
            case 10: case 11: case 12: case 13:
                gameStartSelect(8, 0);
                break;
            }
            break;
        case 6:
            if (gameStartOpeningMovie(0) == 0) {
                g->f14 = 4;
                gameStartFight(8);
                g->startStage = g->stage;
            }
            break;
        }
    }
}
void gameUpdate(s32 unused0) {
    GSt *g = &gameWork;
    s32 v;
    if (g->flags & 0x40) {
        gameNextState(0);
    }
    recordAddTime(g->phase);
    g->f20 = g->f20 + 1;
    v = g->phase;
    switch (v) {
    case 0: case 1: case 2: case 3:
    case 4: case 5: case 6: case 7:
        g->f1C = g->f1C + 1;
        break;
    }
}

void editClear(void *unused0) {
    St80026 *s = &editWork;
    int i;
    s->f0 = 0;
    s->f4 = 0;
    s->chrIndex = -1;
    s->flags = 0;
    s->attack = -1;
    s->action = -1;
    s->keyCount = 0;
    s->f1C = 0;
    for (i = 0; i < 256; i++) {
        s->w[0][i] = 0;
        s->b[0][i] = 0;
    }
    s->wait = 0;
    s->f524 = NULL;
}

void editOpen(u8 *arg0, s32 arg1) {
    St80026 *s = &editWork;
    int i;
    s->f0 = 0;
    s->f4 = 0;
    s->chrIndex = arg1;
    s->flags = 0;
    s->attack = -1;
    s->action = -1;
    s->keyCount = 0;
    s->f1C = 0;
    for (i = 0; i < 256; i++) {
        s->w[0][i] = 0;
        s->b[0][i] = 0;
    }
    s->wait = 0;
    s->f524 = arg0;
    if (s->f524 != NULL) {
        *s->f524 = 0;
    }
}

void editSelect(s32 arg0) {
    St80026 *s = &editWork;
    int i;
    if (!(s->flags & 8) && (s->flags & 1) && s->attack >= 0) {
        s->flags |= 8;
        return;
    }
    s->flags = 1;
    s->attack = arg0;
    s->action = -1;
    s->keyCount = 0;
    s->f1C = 0;
    for (i = 0; i < 256; i++) {
        s->w[0][i] = 0;
        s->b[0][i] = 0;
    }
    s->wait = 0;
    if (s->f524 != NULL) {
        *s->f524 = 0;
    }
}

void editClearFlags(s32 arg0) {
    editWork.flags &= ~arg0;
}

void editToggleFlags(s32 arg0) {
    editWork.flags ^= arg0;
}
