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
#include "auto/text_8003AA6C.h"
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

extern s32 lbl_801FE110;

typedef struct { u8 pad0[0x18]; s32 f18; } T18;
typedef struct { u16 flags; u16 pad; u16 pad2; s16 count; u8 pad3[0x10]; s32 field18; } Unk8003C55C;

typedef struct Game8003B800 { s32 flags; u8 pad4[8]; s32 phase; s32 mode; u8 pad14[0x90]; Player8003B800 players[4]; } Game8003B800;
void playerStartGame(void *arg0, int arg1) {
    char *p = arg0;
    *(s32 *)(p + 0x14) = 0;
    *(s32 *)(p + 0x18) = 0;
    *(s16 *)(p + 0x10) = 1;
    *(s32 *)(p + 0x24) = 0;
    *(s32 *)(p + 0x20) = 0;
    *(s32 *)(p + 0x24) = 0;
    *(s32 *)(p + 0x28) = 0;
    *(s16 *)(p + 0x34) = 0;
    *(s16 *)(p + 0x2E) = 0;
    *(s16 *)(p + 0x30) = 0;
    *(s16 *)(p + 0x32) = 0x1E00;
    *(s32 *)(p + 0x38) = 0;
    *(s32 *)(p + 0x3C) = 0;
    *(s32 *)(p + 0x40) = 0;
    *(s32 *)(p + 0x44) = 0;
    *(s32 *)(p + 0x48) = 0;
    *(s32 *)(p + 0x4C) = 0;
    *(s32 *)(p + 0x50) = 0;
    *(s32 *)(p + 0x54) = 0;
    *(s32 *)(p + 0x58) = 0;
    *(s32 *)(p + 0x5C) = 0;
    opponentsInit(arg0, arg1);
}

extern char lbl_8017ED68[];
extern char lbl_8017EF04[];
extern char lbl_8017EF1C[];
void playerDrawWins(u16 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    char buf[256];
    char *str = lbl_8017ED68;
    s32 n;
    s32 t;
    u16 flags = arg0[0];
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
            t = *(s32 *)((char *)arg0 + 0x3C);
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

void playerDrawStage(u16 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    char buf[256];
    char *str = lbl_8017ED68;
    s32 n = ((s32 *)&gameWork)[0x12] + 1;
    u8 *p = *(u8 **)((u8 *)&gameWork + 0x664);
    s32 st;
    if (p == NULL) {
        return;
    }
    st = *(s32 *)(p + 8);
    if (*arg0 & 0x20) {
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

void playerDrawTime(u16 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    char buf[256];
    s32 t;
    s32 total;
    s32 hund;
    s32 secs;
    s32 mins;
    s32 st;
    u8 *p;

    if (*arg0 & 0x20) {
        return;
    }
    if (((s32 *)&gameWork)[3] == 6) {
        return;
    }
    playerDrawStage(arg0, arg1, arg2, 0);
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
    p = *(u8 **)((u8 *)&gameWork + 0x664);
    if (p == NULL) {
        return;
    }
    st = *(s32 *)(p + 8);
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
    t = *(s32 *)((u8 *)arg0 + 0x58);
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
void playerDrawStatus(void *arg0, int arg1, int arg2) {
    char *f = lbl_8017ED68;
    s32 *g = (s32 *)&gameWork;
    char buf2[0x100];
    char buf[0x100];
    s32 x, y;
    s32 t;
    s32 n;
    s32 late;
    s32 mode;
    if (g[5] != 0 && pauseState[0] != 0xF) {
    if (*(s16 *)((char *)arg0 + 4) == 0) { x = 0x18; y = 0x1c; } else { x = 0x178; y = 0x1c; }
    mode = *(s16 *)((char *)arg0 + 6);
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
    n = ((T18 *)arg0)->f18;
    t = n % 60;
    late = t > 30;
    if (t <= 30) {
        switch (g[5]) {
        case 0: case 1: case 2: case 3: case 5: case 6:
            break;
        case 4:
            switch (mode) {
            case 1:
                if (g[4] == 2) {
                    textPutFlagsOr(1); textPutColor(0xFF8020FF); textPutSize(14, 14); textPutPos(x, y);
                    textPutString(f + 0x1DC); textPutFlagsAnd(-2);
                }
                break;
            case 2:
                if (gameCountPlayers(0) == 1) {
                    playerDrawTime(arg0, x, y, 0);
                } else {
                    n = *(s32 *)((char *)arg0 + 0x48) - *(s32 *)((char *)arg0 + 0x44);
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
                if (g[4] == 2) {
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
        switch (g[5]) {
        case 0: case 1: case 2: case 3: case 5: case 6:
            break;
        case 4:
            switch (mode) {
            case 0:
                if (g[4] == 2) {
                    if (*(u16 *)arg0 & 0x10) {
                        textPutFlagsOr(1); textPutColor(0xFF4040FF); textPutSize(14, 14); textPutPos(x, y);
                        textPutString(f + 0x1E8); textPutFlagsAnd(-2);
                    } else {
                        textPutFlagsOr(1); textPutColor(0xFF8020FF); textPutSize(14, 14); textPutPos(x, y);
                        textPutString(f + 0x1F4); textPutFlagsAnd(-2);
                    }
                }
                break;
            case 1:
                if (g[4] == 2) {
                    textPutFlagsOr(1); textPutColor(0xFF8020FF); textPutSize(14, 14); textPutPos(x, y);
                    textPutString(f + 0x1DC); textPutFlagsAnd(-2);
                }
                break;
            case 2:
                if (gameCountPlayers(0) == 1) playerDrawTime(arg0, x, y, 0);
                else playerDrawWins(arg0, x, y, 0);
                break;
            case 3:
                n = ((T18 *)arg0)->f18;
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

void playerJoin(void *arg0, int arg1) {
    char *p = arg0;
    s32 *g = (s32 *)&gameWork;
    if (*(s16 *)(p + 6) != 2) {
        fn_80021D74(arg0, 0);
        *(u16 *)p |= 2;
        *(u16 *)p &= ~0x40;
        if (arg1 == 0) {
            sndRequest(0x300, 6, 0x7F00, 0);
        }
        if (g[3] == 0) {
            gameSetWinner(arg0, 0);
        }
        if (g[0x12] != 0) {
            *(u16 *)p |= 8;
        }
        *(s16 *)(p + 6) = 1;
        if (!(g[0] & 2)) {
            *(s16 *)(p + 6) = 2;
        }
        playerStartGame(arg0, arg1);
        gameGotoSelect(*(s16 *)(p + 4), 0);
    }
}

void playerContinue(void *arg0, s32 arg1) {
    char *p = arg0;
    s32 *g = (s32 *)&gameWork;
    if (*(s16 *)(p + 6) != 2) {
        s32 t;
        fn_80021D74(arg0, 1);
        recordAddUse(arg0, arg1);
        sndRequest(0x300, 6, 0x7F00, 0);
        *(s16 *)(p + 6) = 1;
        if (!(g[0] & 2)) {
            *(s16 *)(p + 6) = 2;
        }
        t = *(s32 *)(p + 0x58);
        *(s32 *)(p + 0x18) = 0;
        *(s32 *)(p + 0x38) = 0;
        *(s32 *)(p + 0x3C) = 0;
        *(s32 *)(p + 0x40) = 0;
        *(s32 *)(p + 0x44) = 0;
        *(s32 *)(p + 0x48) = 0;
        *(s32 *)(p + 0x4C) = 0;
        *(s32 *)(p + 0x50) = 0;
        *(s32 *)(p + 0x54) = *(s32 *)(p + 0x54) + 1;
        *(s32 *)(p + 0x58) = 0;
        *(s32 *)(p + 0x5C) = 0;
        *(s16 *)(p + 0x10) = *(s16 *)(p + 0x10) + 1;
        *(s32 *)(p + 0x58) = t;
        gameGotoSelect(*(s16 *)(p + 4), 0);
        if (gameCountPlayers(1) < 2) {
            cpuAddLevel(-0x14, 1);
        }
    }
}

extern char lbl_801FE108;
void playerLose(s32 arg0, s32 arg1) {
    s32 r;
    s16 st = *(s16 *)(arg0 + 6);
    GSt *g = &gameWork;
    if (st != 0 && st != 3) {
        switch (g->mode) {
        case 2:
            r = rankingFind((void *)arg0, 1);
            if (*(s8 *)optionData == 0) {
                if (r >= 0) {
                    rankingInsert(r, (u8 *) arg0, (u8 *) &lbl_801FE108, 1);
                }
            } else if (r >= 0) {
                rankingInsert(r, (u8 *) arg0, (u8 *) optionData, 1);
            }
            /* fallthrough */
        case 6:
        case 9:
            switch (arg1) {
            case 0:
                *(s16 *)(arg0 + 6) = 3;
                *(s32 *)(arg0 + 0x18) = -1;
                if (gameCountPlayers(0) != 0) {
                    *(s32 *)(arg0 + 0x18) = 0x474;
                }
                break;
            case 1:
                playerLeave((void *)arg0, 1);
                break;
            }
            break;
        case 5:
            *(s16 *)(arg0 + 6) = 2;
            *(s32 *)(arg0 + 0x18) = 0;
            gameGotoGameOver(1);
            break;
        case 0: case 1: case 3: case 4: case 7: case 8:
        case 10: case 11: case 12: case 13:
            break;
        }
    }
}

static inline void clearEntry8003B800(Player8003B800 *p) {
    p->flags &= 1;
    p->state = 0;
    p->stateTime = 0;
}

static inline void resetEntry8003B800(void *arg0, s32 flag) {
    Player8003B800 *p = arg0;
    if (p->state != 0) {
        recordAddUse(p, flag);
        recordEndGame(p, flag);
        clearEntry8003B800(p);
        if (flag != 0) {
            p->flags |= 0x10;
            if (gameCountJoined(0) == 0) {
                gameGotoGameOver(1);
            }
        }
    }
}

void playerLeave(void *arg0, s32 arg1) {
    s32 flag = arg1;
    Unk8003C55C *p = arg0;
    s32 pad[2];
    if (p->count != 0) {
        recordAddUse(p, flag);
        recordEndGame(p, flag);
        p->flags &= 1;
        p->count = 0;
        p->field18 = 0;
        if (flag != 0) {
            p->flags |= 0x10;
            if (gameCountJoined(0) == 0) {
                gameGotoGameOver(1);
            }
        }
    }
}

void playerDraw(void *arg0, int arg1) {
    s32 *g = (s32 *)&gameWork;
    s32 pad[2];
    if (*(u16 *)arg0 & 1) {
        if ((g[0] & 1) || ((*(s16 *)((char *)arg0 + 6) != 3) && (gameCountContinue(0) == 1)) || (opponentIsSpecial() != 0) || (opponentsAreFinished() != 0)) {
            playerDrawStatus(arg0, 1, arg1);
            return;
        }
        playerDrawStatus(arg0, 0, arg1);
    }
}

void playerUpdate(Player8003B800 *p) {
    Game8003B800 *g = (Game8003B800 *)&gameWork;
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
            gameApplyOptions((u8 *)optionData);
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
            sysWork.unk44 = 5;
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
            resetEntry8003B800(p, 1);
            break;
        }
        if (opponentsAreFinished() != 0) {
            resetEntry8003B800(p, 1);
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
            resetEntry8003B800(p, 1);
        }
        break;
    case 4:
        p->stateTime--;
        if (p->stateTime == 0) {
            resetEntry8003B800(p, 0);
        }
        break;
    }
}

void chrInitWork(Chr *p, s16 *q, u8 *script, s32 unused3) {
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
    if (q != NULL) {
        p->index = q[2];
        p->mode = q[4];
        p->control = q[7];
        p->playerId = q[2];
        p->type = q[5];
        p->body = q[6];
        p->chrFlags = *(s32 *)((char *)q + 0x1C);
        p->unk28 = q[0x16];
        p->player = (GStPlayer *) q;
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

void *chrCreateForPlayer(s16 *arg0, s32 arg1) {
    u8 sp10[0x100];
    Chr *r31;
    u8 *r30;
    assetMakePath((char *) sp10, 1, arg0[5], 0, 0, (char *) &lbl_801FE110);
    if (arg0[5] == 0) {
        return NULL;
    }
    switch (arg0[2]) {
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
    r31 = *(Chr **)(*(u8 **)(r30 + 0x18) + 0x50);
    memset(r31, 0, sizeof(Chr));
    gameWork.chrs[arg0[2]] = r31;
    *(Chr **)((u8 *)arg0 + 0x28) = r31;
    chrInitWork(r31, arg0, r30, arg1);
    return r30;
}

void *chrCreate(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    u8 sp24[0x100];
    Chr *r24;
    u8 *r23;
    assetMakePath((char *) sp24, 1, arg2, 0, 0, (char *) &lbl_801FE110);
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
    r24 = *(Chr **)(*(u8 **)(r23 + 0x18) + 0x50);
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
            p->loseCount = ((s32 *)((u8 *)&gameWork + 0x104))[p->index * 0x5C];
        }
    }
    moveInit(p, arg1);
    if (p->form / 16 == 3) {
        chrEndBeast(p, 0x33, 0);
    } else {
        chrSetForm(p, -1);
    }
    if (p->loseCount + 1 >= *(s32 *)((u8 *)&gameWork + 0x58)) {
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
