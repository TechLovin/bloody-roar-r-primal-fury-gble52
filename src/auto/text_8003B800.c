/* 0x8003B800-0x8003D61C. Original file name unknown; boundaries from constant pools. */
#include "common.h"

typedef struct { u8 pad0[0x18]; s32 f18; } T18;
extern void textPutPos(s16, s16);
extern void textPutColor(u32);
void chrSetForm(void *, s32);
extern void opponentsInit();
typedef struct { u16 flags; u16 pad; u16 pad2; s16 count; u8 pad3[0x10]; s32 field18; } Unk8003C55C;
void playerLeave();
s32 sndRequest(s32, s32, s32, s32);
typedef struct GSt { s32 pad0[4]; s32 mode; u8 pad14[0x40]; s32 playerMax; } GSt;
extern GSt gameWork;
void *scrCreate(s32 arg0, s32 arg1, s32 arg2);
extern u8 sysWork[];
extern s16 optionData[];
extern s16 pauseState[];
typedef struct EVt { u8 pad[0x40]; void *f40; } EVt;
typedef struct EObj { EVt *vt; u8 pad4[0x10]; u32 f14; void *f18; u8 pad1C[0x68]; void *f84; } EObj;
typedef struct ESlot { u32 flags; u8 pad4[0xA4]; EObj *obj; void *link; } ESlot;
typedef struct EOwner { u32 flags; u8 pad4[0x2C]; void *f30; s32 count; ESlot *slots; } EOwner;
extern s16 dbgOptions[];
void *memset(void *, int, unsigned long);
s32 assetSetDefaultFlags(s32 arg0);

struct EOwner;
void modelUpdate(EOwner *p);
void chrClearState(int *p);
void chrUpdateInputTimers(void *arg0, int unused);
s32 chrCheckGround(void *arg0);
s32 chrCheckRingOut(void *arg0, s32 arg1);
void chrUpdateEnemyFlags(void *arg0, s32 arg1);
void chrDecideAction(void *arg0);
void chrUpdateTimers(u8 *p);
void chrPlayDamageVoice(void *arg0, s32 arg1, s32 arg2);
void chrUpdateLookTarget(void *arg0);
void chrSetForm(void *arg0, s32 arg1);
void chrEndBeast(u8 *p, s32 a, s32 b);
void fn_80021D74(void *unused, s32 unused2);
void recordEndGame(void *arg0, s32 arg1);
void recordAddUse(void *arg, s32 b);
extern s16 optionData[];
extern s16 dbgOptions[];
void cmdSetScript(void *arg0, s32 arg1);
void cmdUpdate(void *arg0, int arg1);
void *cpuCreate(s32 *arg0);
s32 chrGetPadHeld(void *arg0, s32 arg1);
void gameApplyOptions(u8 *arg0);
extern s32 rankingFind(void *, s32);
extern void rankingInsert();
extern void gameEnd(s32);
extern void *chrCreateForPlayer(s16 *, s32);
extern void *chrCreate(s32, s32, s32, s32, s32, s32, s32);
s32 gameCountPlayers(s32);
void gameGotoSelect(s32 a, s32 b);
void gameGotoGameOver(s32 arg0);
void gameEnd(s32 unused);
s32 opponentIsFinal(void);
s32 opponentIsSpecial(void);
s32 opponentsAreFinished(void);
s32 gameCountPlayers(s32 arg0);
s32 gameCountContinue(s32 unused);
typedef struct PadInput8003B800 { u8 pad0[0x28]; u32 pressed; u8 pad2C[0x14]; } PadInput8003B800;
extern PadInput8003B800 padStates[];
typedef struct Player8003B800 { u16 flags; s16 f2; s16 index; s16 state; s32 f8; s32 color; s32 f10; s32 playTime; s32 stateTime; u8 pad1C[0x154]; } Player8003B800;
typedef struct Game8003B800 { s32 flags; u8 pad4[8]; s32 phase; s32 mode; u8 pad14[0x90]; Player8003B800 players[4]; } Game8003B800;
s32 gameCountJoined(s32 arg0);
void gameSetWinner(u16 *arg0, s32 arg1);
void playerDraw(void *arg0, int arg1);
extern void playerUpdate();
extern void *memset(void *, int, u32);
extern void textPutPos(s16, s16);
extern void textPutColor(u32);
s32 sprintf(char *s, const char *fmt, ...);
extern void playerLose(s32, s32);
void chrInitHit(void *arg0);
s32 hitUpdate(void *arg0_, s32 arg1);
void chrEnableCollision(u8 *arg0, s32 arg1);
void bodyPushApart(void *a_, s32 arg1);
void wallUpdate(void *a_, s32 arg1);
void lifeInit(void *arg0);
s32 lifeUpdate(void *arg0, s32 arg1);
void gaugeAddMiss(char *arg0);
void assetMakePath(char *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, char *arg5);
void moveInit(u8 *arg0);
typedef struct F3A254Sub { char pad[0x2C4]; char *unk2C4; } F3A254Sub;
typedef struct F3A254Obj {
    char pad0[0x38]; F3A254Sub *unk38; char pad3C[0x6C]; f32 a8; char padAC[0xC]; f32 b8; char padBC[0xC]; f32 c8;
} F3A254Obj;
typedef struct F3A254Peer { char pad[0x108]; F3A254Obj *unk108; } F3A254Peer;
typedef struct F3A254 {
    char pad0[0x38]; F3A254Peer *unk38; char pad3C[0xCC]; F3A254Obj *unk108; char pad10C[0x28]; s32 unk134;
} F3A254;
void moveApply(s32 arg0);
void moveStoreDelta(void *arg0);
void moveUpdatePos(char *arg0, s32 arg1);
void moveUpdateTarget(void *self, int unused);
void moveUpdateTurn(void *arg0, s32 arg1);
void moveUpdateJump(void *arg0);
void moveCheckLanding(u8 *arg0, s32 arg1);
void moveUpdateSpeed(void *arg0);
void moveSnapToEnemy(F3A254 *arg0);
void inputInit(u8 *arg0);
void inputUpdateTimers(void *arg0, int arg1);
void inputUpdateHistory(void *p, int unused);
void inputUpdate(void *arg0, int arg1);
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
void textPutFlagsOr(u32);
void textPutColor(u32);
void textPutSize(u8, u8);
void textPutPos(s16, s16);
void textPutString(const char *);
void textPutFlagsAnd(u32);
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

void cpuAddLevel(s32, s32);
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
void gameGotoGameOver(s32);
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
                    rankingInsert(r, arg0, &lbl_801FE108, 1);
                }
            } else if (r >= 0) {
                rankingInsert(r, arg0, optionData, 1);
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
            *(s32 *)(sysWork + 0x44) = 5;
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

void chrInitWork(s32 *p, s16 *q, s32 arg2) {
    p[0] = 1;
    p[2] = 0;
    p[3] = 0;
    p[8] = 0;
    p[10] = 0x64;
    p[11] = 0;
    p[12] = arg2;
    p[13] = 0;
    p[14] = 0;
    p[15] = 0;
    if (q != NULL) {
        p[1] = q[2];
        p[3] = q[4];
        p[4] = q[7];
        p[5] = q[2];
        p[6] = q[5];
        p[7] = q[6];
        p[0x47] = *(s32 *)((char *)q + 0x1C);
        p[10] = q[0x16];
        p[11] = (s32)q;
    }
    p[0x12] = 0;
    p[0x15] = 0;
    p[0x16] = 0;
    p[0x17] = 0;
    p[0x13] = 0;
    p[0x14] = 0;
    p[0x1E] = 0;
    p[0x21] = 0;
    p[0x22] = 0;
    p[0x23] = 0;
    p[0x1F] = 0;
    p[0x20] = 0;
    p[0x2A] = 0;
    p[0x2D] = 0;
    p[0x2E] = 0;
    p[0x2F] = 0;
    p[0x2B] = 0;
    p[0x2C] = 0;
    p[0x36] = 0;
    p[0x39] = 0;
    p[0x3A] = 0;
    p[0x3B] = 0;
    p[0x37] = 0;
    p[0x38] = 0;
    p[0x206] = 0;
    p[0x41] = 0;
    p[0x42] = 0;
    p[0x43] = 0;
}

void *chrCreateForPlayer(s16 *arg0, s32 arg1) {
    extern void assetSetDefaultFlags(s32);
    extern void assetMakePath(void *, s32, s32, s32, s32, void *);
    extern void chrInitWork(void *, void *, void *, s32);
    extern void *scrCreate(void *, s32, s32);
    extern void *memset(void *, int, u32);
    extern s32 lbl_801FE110;
    u8 sp10[0x100];
    u8 *r31;
    u8 *r30;
    assetMakePath(sp10, 1, arg0[5], 0, 0, &lbl_801FE110);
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
    r30 = scrCreate(sp10, 0xD, 0);
    assetSetDefaultFlags(0);
    if (r30 == NULL) {
        return r30;
    }
    r31 = *(u8 **)(*(u8 **)(r30 + 0x18) + 0x50);
    memset(r31, 0, 0x82C);
    ((u8 **)((u8 *)&gameWork + 0x668))[arg0[2]] = r31;
    *(u8 **)((u8 *)arg0 + 0x28) = r31;
    chrInitWork(r31, arg0, r30, arg1);
    return r30;
}

void *chrCreate(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    extern void assetMakePath(void *, s32, s32, s32, s32, void *);
    extern void *scrCreate(void *, s32, s32);
    extern void chrInitWork(void *, s32, void *, s32);
    extern s32 lbl_801FE110;
    extern void *memset(void *, int, u32);
    u8 sp24[0x100];
    u8 *r24;
    u8 *r23;
    assetMakePath(sp24, 1, arg2, 0, 0, &lbl_801FE110);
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
    r23 = scrCreate(sp24, 0xD, 0);
    assetSetDefaultFlags(0);
    if (r23 == NULL) {
        return r23;
    }
    r24 = *(u8 **)(*(u8 **)(r23 + 0x18) + 0x50);
    memset(r24, 0, 0x82C);
    ((u8 **)((u8 *)&gameWork + 0x668))[arg0] = r24;
    chrInitWork(r24, 0, r23, 0);
    *(s32 *)(r24 + 4) = arg0;
    *(s32 *)(r24 + 0xC) = arg6;
    *(s32 *)(r24 + 0x10) = arg1;
    *(s32 *)(r24 + 0x14) = arg0;
    *(s32 *)(r24 + 0x18) = arg2;
    *(s32 *)(r24 + 0x1C) = arg3;
    *(s32 *)(r24 + 0x11C) = arg4;
    *(s32 *)(r24 + 0x28) = arg5;
    return r23;
}

void chrInitRound(u8 *p, s32 arg1) {
    void inputInit(u8 *, s32);
    void chrClearState(u8 *, s32);
    void lifeInit(u8 *, s32);
    void chrInitHit(u8 *, s32);
    void cpuCreate(u8 *, s32);
    void cmdSetScript(u8 *, s32);
    void cmdSetList(u8 *, s32);
    void moveInit(u8 *, s32);
    void chrSetForm(u8 *, s32);
    if (arg1 == 0) {
        *(s32 *)(p + 0x20) = 0;
    } else if (*(u32 *)(p + 0x134) & 0x8000) {
        if (*(s32 *)(p + 0x20) / 16 == 3) {
            chrEndBeast(p, 0x33, 0);
        } else {
            *(s32 *)(p + 0x264) = 0;
            *(s32 *)(p + 0x260) = 0;
            *(s32 *)(p + 0x20) = 0;
        }
    }
    *(u32 *)p &= 0x206007;
    inputInit(p, arg1);
    chrClearState(p, arg1);
    lifeInit(p, arg1);
    chrInitHit(p, arg1);
    cpuCreate(p, arg1);
    if (!(*(u32 *)p & 4)) {
        cmdSetScript(p, 0);
        cmdSetList(p, 0);
        *(s32 *)(p + 0x24) = 0;
        if (gameWork.mode == 8 || gameWork.mode == 9) {
            *(s32 *)(p + 0x24) = ((s32 *)((u8 *)&gameWork + 0x104))[*(s32 *)(p + 4) * 0x5C];
        }
    }
    moveInit(p, arg1);
    if (*(s32 *)(p + 0x20) / 16 == 3) {
        chrEndBeast(p, 0x33, 0);
    } else {
        chrSetForm(p, -1);
    }
    if (*(s32 *)(p + 0x24) + 1 >= *(s32 *)((u8 *)&gameWork + 0x58)) {
        *(u32 *)p |= 0x4000;
    }
    *(f32 *)(p + 0x110) = 0.0f;
    *(f32 *)(p + 0x114) = 0.0f;
    *(f32 *)(p + 0x118) = 0.0f;
    *(s32 *)(p + 0x7F4) = -1;
    *(s32 *)(p + 0x7F8) = -1;
    *(s32 *)(p + 0x7FC) = -1;
    *(s32 *)(p + 0x800) = -1;
    *(s32 *)(p + 0x804) = -1;
    *(s32 *)(p + 0x808) = -1;
    *(s32 *)(p + 0x80C) = -1;
    *(s32 *)(p + 0x810) = -1;
    *(s32 *)(p + 0x814) = 0;
    *(u32 *)p |= 4;
}

extern void moveUpdateTarget(void *, int);
extern void inputUpdate(void *, int);
extern void inputUpdateTimers(void *, int);
extern void inputUpdateHistory(void *, int);
extern void chrUpdateInputTimers(void *, int);
extern void cmdUpdate(void *, int);
extern void spAtkUpdate(void *, int);
extern s32 chrCheckGround();
void chrUpdateInput(u8 *arg0) {
    u32 *p;
    int i;
    for (i = 0; i < 4; i++) {
        p = *(u32 **)(arg0 + i * 0x30 + 0x48);
        if (p != NULL) {
            *p |= 1;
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
    *(u32 *)arg0 &= ~0x200;
}

extern void chrPlayDamageVoice(void *, s32, s32);
extern s32 lifeUpdate(void *, s32);
extern void moveUpdateTurn(void *, s32);
extern void throwUpdate(void *, s32);
void chrUpdateAction(void *arg0) {
    M2C_UNK chrDecideAction(void *, M2C_UNK);
    M2C_UNK chrPlayDamageVoice(void *, s32, s32);
    s32 lifeUpdate(void *, M2C_UNK);
    M2C_UNK moveUpdateTurn(void *, M2C_UNK);
    M2C_UNK throwUpdate(void *, M2C_UNK);
    s32 temp_r31;
    s32 temp_r30;

    temp_r30 = M2C_FIELD(arg0, s32 *, 0x124);
    chrCheckRingOut(arg0, 0);
    throwUpdate(arg0, 0);
    temp_r31 = lifeUpdate(arg0, 0);
    moveUpdateTurn(arg0, 0);
    chrUpdateEnemyFlags(arg0, 0);
    chrDecideAction(arg0, 0);
    chrPlayDamageVoice(arg0, temp_r30, temp_r31);
}

void chrUpdateMotion(u32 *arg0) {
    extern void chrUpdateTimers(u32 *, s32);
    extern void gaugeAddMiss(u32 *, s32);
    extern void moveApply(u32 *, s32);
    extern void moveUpdateJump(u32 *, s32);
    extern void moveUpdateSpeed(u32 *, s32);
    chrUpdateTimers(arg0, 0);
    gaugeAddMiss(arg0, 0);
    moveUpdateSpeed(arg0, 0);
    moveUpdateJump(arg0, 0);
    moveApply(arg0, 0);
    *arg0 &= ~0x400;
}

void chrUpdateModel(void *p, s32 arg1) {
    typedef struct F3D3A4 {
        char pad0[4]; s32 index; char pad8[0x100]; u32 *model; char pad10C[0x1C]; u32 moveSetFlags; char pad12C[8]; u32 effectFlags;
    } F3D3A4;
    extern void moveStoreDelta();
    F3D3A4 *arg0 = p;
    s16 var_r4;
    if (arg1 == 0) {
        modelUpdate((void *)arg0->model);
        moveStoreDelta(p, 0);
        chrEnableCollision(p, 0);
    } else {
        *arg0->model &= ~1;
        var_r4 = 0;
        switch (arg0->index) {
        case 0: var_r4 = dbgOptions[0x14 / 2]; break;
        case 1: var_r4 = dbgOptions[0x16 / 2]; break;
        case 2: var_r4 = dbgOptions[0x18 / 2]; break;
        case 3: var_r4 = dbgOptions[0x1A / 2]; break;
        }
        if (!(var_r4 & 1)) {
            *arg0->model |= 1;
        }
        if (arg0->moveSetFlags & 2) {
            *arg0->model |= 1;
        }
        if (arg0->effectFlags & 0x400) {
            *arg0->model |= 1;
        }
    }
}

extern s32 hitUpdate(void *, s32);
extern void bodyPushApart(void *, s32);
extern void wallUpdate(void *, s32);
void chrUpdateContact(u8 *a) {
    extern void moveSnapToEnemy();
    u8 *b = *(u8 **)(a + 0x38);
    if (b != 0 && *(u32 *)(b + 0x108) != 0) {
        if (!(*(u32 *)a & 0x400) && !(*(u32 *)b & 0x400)) {
            *(u32 *)a |= 0x400;
            *(u32 *)*(u8 **)(a + 0x38) |= 0x400;
            moveCheckLanding(a, 0);
            moveCheckLanding(*(u8 **)(a + 0x38), 0);
            moveSnapToEnemy(a, 0);
            moveSnapToEnemy(*(u8 **)(a + 0x38), 0);
            hitUpdate(a, 0);
            bodyPushApart(a, 0);
            wallUpdate(a, 0);
            if (*(u32 *)(a + 0x120) & 0x100) {
                if (!(*(u32 *)(a + 0x130) & 0x80000000)) {
                    *(u32 *)(a + 0x130) |= 0x80000000;
                }
            } else if (*(u32 *)(a + 0x130) & 0x80000000) {
                *(u32 *)(a + 0x130) &= 0x7FFFFFFF;
            }
            if (*(u32 *)(*(u8 **)(a + 0x38) + 0x120) & 0x100) {
                if (!(*(u32 *)(*(u8 **)(a + 0x38) + 0x130) & 0x80000000)) {
                    *(u32 *)(*(u8 **)(a + 0x38) + 0x130) |= 0x80000000;
                }
            } else if (*(u32 *)(*(u8 **)(a + 0x38) + 0x130) & 0x80000000) {
                *(u32 *)(*(u8 **)(a + 0x38) + 0x130) &= 0x7FFFFFFF;
            }
        }
    }
    moveUpdatePos((char *)a, 0);
    chrUpdateLookTarget(a);
}

void fn_8003D618(void) {

}
