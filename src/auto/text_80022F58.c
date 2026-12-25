/* 0x80022F58-0x80026218. Original file name unknown; boundaries from constant pools. */
#include "common.h"

void playerLeave(void *arg0, s32 arg1);
typedef struct St80026 { s32 f0; s32 f4; s32 f8; s32 fC; s32 f10; s32 f14; s32 f18; s32 f1C; s32 w[16][16]; u8 b[16][16]; s32 f520; u8 *f524; } St80026;
s32 taskSendAll(s32 n);
typedef struct GSt {
    s32 f0; s32 f4; s32 f8; s32 fC; s32 f10; s32 f14; s32 f18; s32 f1C; s32 f20;
    u8 pad24[0x44 - 0x24]; s32 f44; s32 f48; u8 pad4C[0x54 - 0x4C]; s32 f54;
    u8 pad58[0x98 - 0x58]; s32 f98; s32 f9C; u8 padA0[0x684 - 0xA0]; s32 f684;
      u8 pad688[0x6B8 - 0x688];
} GSt;
GSt lbl_801AAFF8;
void opponentsSetCurrent();
typedef struct { u8 pad0[0x64]; s32 x[9]; s32 y[9]; u8 pad1[0x16C - 0xAC]; s32 z; } P800239;
extern void gameFixOpponent();
typedef struct SelE { s16 pad0; s16 f2; s16 f4; s16 f6; s16 f8; s16 fA; } SelE;
typedef struct PadState { u8 pad0[0x20]; u32 f20; u32 f24; u32 f28; u32 f2C; u8 pad30[8]; s32 f38; u8 pad3C[4]; } PadState;
extern PadState lbl_801A8C34[];
s32 *taskCreate(s32, void *, s32);
extern u8 lbl_801A8D78[];
extern s16 lbl_801AA12C[];
extern s16 lbl_801AA188[];
s32 *taskCreate(s32 arg0, void *arg1, s32 arg2);
void taskRun(void *arg0);
s32 taskSendAll(s32 arg0);
void taskDelete();
s16 fn_8000ABE8(s32 a);
s32 pauseUpdate(void *arg);
s32 aramFileFreeByFlags(u32 arg0, u32 arg1);
s32 aramFileLoad(s32 arg0, s32 arg1);
void aramFileCompact(void);
s32 fileReqLoadAram(s32 arg0, s32 arg1);
void recordAddTime(s32 arg0);
extern s16 lbl_801AA12C[];
extern s16 lbl_801AA188[];
void gameInit(s32 arg0) {
    s32 *taskCreate(s32, void *, s32);
    void taskRun(void);
    void gameSend(s32);
    extern u8 gameTask[];
    s32 *h;
    switch (arg0) {
    case 0:
        h = taskCreate(2, gameTask, 8);
        *h = 0;
        taskRun();
        break;
    case 1:
        lbl_801AAFF8.f10 = 0;
        break;
    case 2:
        gameSend(0);
        lbl_801AAFF8.f10 = 0;
        break;
    }
}

void gameSetLife(s16 *arg0, s32 arg1, s32 arg2) {
    s32 *g = (s32 *)&lbl_801AAFF8;
    switch (arg0[0x30 / 2]) {
    case 0: arg2 = 0x7D; break;
    case 1: arg2 = 0x73; break;
    case 2: arg2 = 0x69; break;
    case 3: arg2 = 0x64; break;
    case 4: arg2 = 0x5F; break;
    case 5: arg2 = 0x5A; break;
    case 6: arg2 = 0x55; break;
    case 7: arg2 = 0x50; break;
    }
    g[0x3C / 4] = arg2;
    *(s16 *)((u8 *)g + 0xD0) = arg2;
    *(s16 *)((u8 *)g + 0x240) = arg2;
    *(s16 *)((u8 *)g + 0x3B0) = arg2;
    *(s16 *)((u8 *)g + 0x520) = arg2;
}

extern void gameSetLife();
s32 sndFlagsOr(s32 arg0);
s32 sndFlagsClear(s32 arg0);
void gameApplyOptions(u8 *arg0) {
    *(s32 *)((u8 *)&lbl_801AAFF8 + 0x60) = *(s16 *)(arg0 + 0x36);
    *(s32 *)((u8 *)&lbl_801AAFF8 + 0x58) = *(s16 *)(arg0 + 0x32);
    *(s32 *)((u8 *)&lbl_801AAFF8 + 0x5C) = *(s16 *)(arg0 + 0x34);
    *(s32 *)((u8 *)&lbl_801AAFF8 + 0x64) = *(s16 *)(arg0 + 0x38);
    *(s32 *)((u8 *)&lbl_801AAFF8 + 0x68) = *(s16 *)(arg0 + 0x3A);
    *(s32 *)((u8 *)&lbl_801AAFF8 + 0x6C) = *(s16 *)(arg0 + 0x3C);
    *(s32 *)((u8 *)&lbl_801AAFF8 + 0xC0) = *(s16 *)(arg0 + 0x3E);
    *(s32 *)((u8 *)&lbl_801AAFF8 + 0x230) = *(s16 *)(arg0 + 0x40);
    *(s32 *)((u8 *)&lbl_801AAFF8 + 0x3A0) = *(s16 *)(arg0 + 0x42);
    *(s32 *)((u8 *)&lbl_801AAFF8 + 0x510) = *(s16 *)(arg0 + 0x44);
    gameSetLife(arg0);
    sndFlagsClear(0x24);
    switch (*(s16 *)(arg0 + 0x38)) {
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
    u8 *g = (u8 *)&lbl_801AAFF8;
    *(s32 *)(g + 0x50) = *(s16 *)(arg0 + 0x34);
    *(s32 *)(g + 0xC0) = *(s16 *)(arg0 + 0xC);
    *(s32 *)(g + 0x230) = *(s16 *)(arg0 + 0xE);
    *(s32 *)(g + 0x3A0) = *(s16 *)(arg0 + 0x10);
    *(s32 *)(g + 0x510) = *(s16 *)(arg0 + 0x12);
    *(s16 *)(g + 0xD0) = *(s16 *)(arg0 + 0x46);
    *(s16 *)(g + 0x240) = *(s16 *)(arg0 + 0x48);
    *(s16 *)(g + 0x3B0) = *(s16 *)(arg0 + 0x4A);
    *(s16 *)(g + 0x520) = *(s16 *)(arg0 + 0x4C);
}

void gameClear(s32 arg0) {
    extern void playerInit(void *, s32, s32);
    u8 *g = (u8 *)&lbl_801AAFF8;
    s32 i;
    s32 pad[4];
    *(s32 *)(g + 0x0) = 0;
    *(s32 *)(g + 0x8) = 0;
    *(s32 *)(g + 0xC) = 0;
    *(s32 *)(g + 0x10) = 0;
    *(s32 *)(g + 0x14) = 0;
    *(s32 *)(g + 0x18) = 0;
    *(s32 *)(g + 0x1C) = 0;
    *(s32 *)(g + 0x20) = 0;
    *(s32 *)(g + 0x24) = 0;
    *(s32 *)(g + 0x28) = 0;
    *(s32 *)(g + 0x2C) = 0x10;
    *(s32 *)(g + 0x30) = 0xB;
    *(s32 *)(g + 0x34) = 0;
    *(s32 *)(g + 0x38) = 1;
    *(s32 *)(g + 0x3C) = 0x4B;
    *(s32 *)(g + 0x40) = 9;
    *(s32 *)(g + 0x4C) = 0;
    *(s32 *)(g + 0x44) = 0;
    *(s32 *)(g + 0x48) = 0;
    *(s32 *)(g + 0x50) = 0;
    *(s32 *)(g + 0x54) = 4;
    *(s32 *)(g + 0x9C) = 0;
    *(s32 *)(g + 0xA0) = 0;
    *(s32 *)(g + 0x70) = 0;
    for (i = 0; i < 4; i++) {
        playerInit(g + i * 0x170 + 0xA4, i, arg0);
    }
    *(s32 *)(g + 0x664) = 0;
    *(s32 *)(g + 0x668) = 0;
    *(s32 *)(g + 0x66C) = 0;
    *(s32 *)(g + 0x670) = 0;
    *(s32 *)(g + 0x674) = 0;
    *(s32 *)(g + 0x690) = 0;
    *(s32 *)(g + 0x694) = -1;
    *(s32 *)(g + 0x698) = -1;
    *(s32 *)(g + 0x6A8) = -1;
    *(s32 *)(g + 0x69C) = -1;
    *(s32 *)(g + 0x6AC) = -1;
    *(s32 *)(g + 0x6A0) = -1;
    *(s32 *)(g + 0x6B0) = -1;
    *(s32 *)(g + 0x6A4) = -1;
    *(s32 *)(g + 0x6B4) = -1;
    *(s32 *)(g + 0x678) = 0;
    *(s32 *)(g + 0x67C) = 0;
    *(s32 *)(g + 0x680) = 0;
    *(s32 *)(g + 0x684) = 0;
    *(s32 *)(g + 0x688) = 0;
    *(s32 *)(g + 0x68C) = 0;
}

extern void playerInitSelection();
extern void cpuInitLevel();
void gameStart(s32 arg0) {
    extern s16 lbl_801AA188[];
    u8 *g = (u8 *)&lbl_801AAFF8;
    s32 pad[4];
    s32 *q;
    s32 i;
    pad[0] = 0;
    if (*(s32 *)(lbl_801A8D78 + 0x44) == 9) {
        u8 *a = (u8 *)lbl_801AA188;
        *(s32 *)(g + 0x50) = *(s16 *)(a + 0x34);
        *(s32 *)(g + 0xC0) = *(s16 *)(a + 0xC);
        *(s32 *)(g + 0x230) = *(s16 *)(a + 0xE);
        *(s32 *)(g + 0x3A0) = *(s16 *)(a + 0x10);
        *(s32 *)(g + 0x510) = *(s16 *)(a + 0x12);
        *(s16 *)(g + 0xD0) = *(s16 *)(a + 0x46);
        *(s16 *)(g + 0x240) = *(s16 *)(a + 0x48);
        *(s16 *)(g + 0x3B0) = *(s16 *)(a + 0x4A);
        *(s16 *)(g + 0x520) = *(s16 *)(a + 0x4C);
    }
    if (*(s32 *)(g + 0x10) == 6) *(s32 *)(g + 0x58) = 2;
    if (*(s32 *)(g + 0x10) == 5) *(s32 *)(g + 0x58) = 1;
    if (*(s32 *)(g + 0x10) == 8) *(s32 *)(g + 0x58) = *(s32 *)(g + 0x5C);
    if (*(s32 *)(g + 0x10) == 9) *(s32 *)(g + 0x58) = *(s32 *)(g + 0x5C);
    *(s32 *)(g + 0x4C) = 0;
    i = 0;
    *(s32 *)(g + 0x44) = 0;
    *(s32 *)(g + 0x48) = 0;
    *(s32 *)(g + 0x50) = 0;
    *(s32 *)(g + 0x9C) = 0;
    *(s32 *)(g + 0xA0) = 0;
    *(s32 *)(g + 0x70) = 0;
    *(s32 *)(g + 0x664) = 0;
    for (; i < *(s32 *)(g + 0x54); i++) {
        playerInitSelection(g + i * 0x170 + 0xA4, 0);
    }
    *(s32 *)(g + 0x668) = 0;
    *(s32 *)(g + 0x66C) = 0;
    *(s32 *)(g + 0x670) = 0;
    *(s32 *)(g + 0x674) = 0;
    gameSetLife(lbl_801AA12C);
    *(s32 *)(g + 0x70) = 0;
    *(s32 *)(g + 0x104) = 0;
    *(s16 *)(g + 0xD2) = 0;
    *(s16 *)(g + 0xD4) = 0;
    *(s16 *)(g + 0xD6) = 0x1E00;
    *(s32 *)(g + 0x274) = 0;
    *(s16 *)(g + 0x242) = 0;
    *(s16 *)(g + 0x244) = 0;
    *(s16 *)(g + 0x246) = 0x1E00;
    *(s32 *)(g + 0x3E4) = 0;
    *(s16 *)(g + 0x3B2) = 0;
    *(s16 *)(g + 0x3B4) = 0;
    *(s16 *)(g + 0x3B6) = 0x1E00;
    *(s32 *)(g + 0x554) = 0;
    *(s16 *)(g + 0x522) = 0;
    *(s16 *)(g + 0x524) = 0;
    *(s16 *)(g + 0x526) = 0x1E00;
    opponentsSetCurrent(arg0);
    cpuInitLevel(0);
    *(s32 *)(g + 0x678) = 0;
    q = (s32 *)(g + 0x68C);
    *(s32 *)(g + 0x67C) = 0;
    *(s32 *)(g + 0x680) = 0;
    *(s32 *)(g + 0x684) = 0;
    *(s32 *)(g + 0x688) = 0;
    *(u32 *)(g + 0x38) &= 0xF;
    if (*q != 0 && (*(u32 *)((u8 *)lbl_801AA12C + 0x54) & 1)) {
        *(u32 *)(g + 0x38) |= 0x10;
    }
    if (*q != 0 && (*(u32 *)((u8 *)lbl_801AA12C + 0x54) & 2)) {
        *(u32 *)(g + 0x38) |= 0x20;
    }
    if (*q != 0 && (*(u32 *)((u8 *)lbl_801AA12C + 0x54) & 4)) {
        *(u32 *)(g + 0x38) |= 0x40;
    }
}

void packMakePath(char *, int, int, int, int, char *);
void gamePreload(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5) {
    void aramFileCompact();
    char buf[0x100];
    u8 *g = (u8 *)&lbl_801AAFF8;
    if (a0 > 0 && *(s32 *)(g + 0x694) != a0) {
        *(s32 *)(g + 0x694) = a0;
        aramFileFreeByFlags(0x10000, 0);
    }
    if (a1 > 0) {
        if (*(s32 *)(g + 0x698) != a1) {
            *(s32 *)(g + 0x698) = a1;
            *(s32 *)(g + 0x6A8) = a2;
            aramFileFreeByFlags(0x440000, 0);
        } else if (*(s32 *)(g + 0x6A8) != a2) {
            *(s32 *)(g + 0x6A8) = a2;
            aramFileFreeByFlags(0x400000, 0);
        }
    }
    if (a3 > 0) {
        if (*(s32 *)(g + 0x69C) != a3) {
            *(s32 *)(g + 0x69C) = a3;
            *(s32 *)(g + 0x6AC) = a4;
            aramFileFreeByFlags(0x880000, 0);
        } else if (*(s32 *)(g + 0x6AC) != a4) {
            *(s32 *)(g + 0x6AC) = a4;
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

extern s32 fn_80024928();
void gameFixOpponent() {
    u8 *g = (u8 *)&lbl_801AAFF8;
    P800239 *p;
    s32 a = -1;
    s32 b = -1;
    s32 cur, flag, i, found;
    s32 pad[2];
    if (*(s16 *)(g + 0xAA) == 2) {
        a = *(s16 *)(g + 0xAE);
        p = (P800239 *)(g + 0xA4);
        b = *(s16 *)(g + 0xB0);
    }
    if (*(s16 *)(g + 0x21A) == 2) {
        a = *(s16 *)(g + 0x21E);
        p = (P800239 *)(g + 0x214);
        b = *(s16 *)(g + 0x220);
    }
    cur = *(s32 *)(g + 0x30);
    flag = *(s32 *)(g + 0x34);
    if (*(s32 *)(g + 0x10) == 2 && fn_80024928() == 0 && a != 9 && a == cur) {
        s32 t = p->z;
        p->z = cur;
        cur = t;
        *(s16 *)(*(u8 **)(g + 0xA0) + 6) = t;
        *(s32 *)(g + 0x30) = t;
    }
    if (*(s32 *)(g + 0x10) != 4) {
        if (*(s16 *)(g + 0xAA) != 2) {
            flag = 1;
        }
        if (*(s16 *)(g + 0x21A) != 2) {
            flag = 0;
        }
    }
    if (*(s32 *)(g + 0x10) == 9) {
        found = 0;
        for (i = 0; i < *(s32 *)(g + 0x5C); i++) {
            if (p->x[i] == cur) {
                found = 1;
                break;
            }
        }
        if (found != 0 && p->y[i] == flag) {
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
    *(s32 *)(g + 0x34) = flag;
}

void gamePreloadFight(s32 arg0) {
    void gameFixOpponent(s32);
    void gamePreload(s32, s32, s32, s32, s32, s32);
    u8 *g = (u8 *)&lbl_801AAFF8;
    s32 a = -1;
    s32 b = -1;
    s32 c = -1;
    s32 d = -1;
    if (*(s32 *)(g + 0x10) == 8 || *(s32 *)(g + 0x10) == 9) {
        if (*(s16 *)(g + 0xAA) == 2) {
            *(s16 *)(g + 0xAE) = ((s32 *)(g + 0x108))[*(s32 *)(g + 0x104)];
            *(s16 *)(g + 0xB0) = ((s32 *)(g + 0x12C))[*(s32 *)(g + 0x104)];
        }
        if (*(s16 *)(g + 0x21A) == 2) {
            *(s16 *)(g + 0x21E) = ((s32 *)(g + 0x278))[*(s32 *)(g + 0x274)];
            *(s16 *)(g + 0x220) = ((s32 *)(g + 0x29C))[*(s32 *)(g + 0x274)];
        }
        if (*(s16 *)(g + 0xAA) != 2) {
            *(s32 *)(g + 0x30) = ((s32 *)(g + 0x74))[*(s32 *)(g + 0x104)];
        }
        if (*(s16 *)(g + 0x21A) != 2) {
            *(s32 *)(g + 0x30) = ((s32 *)(g + 0x74))[*(s32 *)(g + 0x274)];
        }
    }
    if (*(s16 *)(g + 0xAA) == 2) {
        a = *(s16 *)(g + 0xAE);
        b = *(s16 *)(g + 0xB0);
    }
    if (*(s16 *)(g + 0x21A) == 2) {
        c = *(s16 *)(g + 0x21E);
        d = *(s16 *)(g + 0x220);
    }
    if (*(s16 *)(g + 0xAA) != 2) {
        gameFixOpponent(arg0);
        a = *(s32 *)(g + 0x30);
        b = *(s32 *)(g + 0x34);
    }
    if (*(s16 *)(g + 0x21A) != 2) {
        gameFixOpponent(arg0);
        c = *(s32 *)(g + 0x30);
        d = *(s32 *)(g + 0x34);
    }
    if (*(s32 *)(g + 0x10) == 7) {
        a = *(s16 *)(g + 0xAE);
        b = *(s16 *)(g + 0xB0);
        c = *(s16 *)(g + 0x21E);
        d = *(s16 *)(g + 0x220);
    }
    gamePreload(*(s32 *)(g + 0x44), a, b, c, d, 2);
}

void gameCreateFighters(s32 arg0) {
    extern void fightCreate();
    extern void playerStartFight(void *, s32);
    extern void *chrCreateForPlayer(void *, s32);
    extern void *chrCreate(s32, s32, s32, s32, s32, s32, s32);
    u8 *g = (u8 *)&lbl_801AAFF8;
    s32 v = *(s32 *)(g + 0x2C);
    s32 t;
    if (*(s32 *)(g + 0x10) == 4) {
        v = 0x11;
    }
    fightCreate(0);
    if (*(s32 *)(g + 0x10) == 7) {
        chrCreate(0, 0x10, *(s16 *)(g + 0xAE), *(s16 *)(g + 0xB0), *(s32 *)(g + 0xC0), *(s16 *)(g + 0xD0), 0);
        chrCreate(1, 0x10, *(s16 *)(g + 0x21E), *(s16 *)(g + 0x220), *(s32 *)(g + 0x230), *(s16 *)(g + 0x240), 0);
        return;
    }
    if (*(s16 *)(g + 0xAA) == 2) {
        t = *(s16 *)(g + 0xAE);
        if (t == 0) {
            *(s16 *)(g + 0xAE) = t + 1;
        }
        chrCreateForPlayer(g + 0xA4, arg0);
        playerStartFight(g + 0xA4, 0);
    }
    if (*(s16 *)(g + 0x21A) == 2) {
        t = *(s16 *)(g + 0x21E);
        if (t == 0) {
            *(s16 *)(g + 0x21E) = t + 1;
        }
        chrCreateForPlayer(g + 0x214, arg0);
        playerStartFight(g + 0x214, 0);
    }
    if (*(s16 *)(g + 0xAA) != 2) {
        chrCreate(0, v, *(s32 *)(g + 0x30), *(s32 *)(g + 0x34), *(s32 *)(g + 0x38), *(s32 *)(g + 0x3C), 0);
    }
    if (*(s16 *)(g + 0x21A) != 2) {
        chrCreate(1, v, *(s32 *)(g + 0x30), *(s32 *)(g + 0x34), *(s32 *)(g + 0x38), *(s32 *)(g + 0x3C), 0);
    }
    switch (*(s32 *)(g + 0x10)) {
    case 4:
        *(u32 *)(*(u8 **)(g + 0x668) + 0x11C) |= 2;
        *(u32 *)(*(u8 **)(g + 0x66C) + 0x11C) |= 2;
        break;
    case 0: case 1: case 2: case 3:
        break;
    case 5:
        break;
    default:
        break;
    }
}

extern s32 rankingFind(void *, s32);
extern void nameEntryCreate(void *, s32);
extern void rankingInsert();
extern s32 gameSetMoviePhase(void);
extern void fadeSetFlags(s16);
extern void *movieStart(s32, s32);
extern void gameEnd(s32);
extern char lbl_801FDE90;
s32 gameStartEndingMovie();
s32 gameGetChr(s32 arg0) {
    return ((s32 *)((u8 *)&lbl_801AAFF8 + 0x668))[arg0];
}

s32 gameStartNameEntry(s32 arg0) {
    u8 *g = (u8 *)&lbl_801AAFF8;
    u8 *sel;
    s32 r;
    s32 r2;
    if (*(s16 *)(g + 0xAA) != 0) {
        sel = g + 0xA4;
    } else if (*(s16 *)(g + 0x21A) != 0) {
        sel = g + 0x214;
    }
    r = rankingFind(sel, arg0);
    if (r >= 0) {
        nameEntryCreate(sel, arg0);
    } else if (arg0 == 0) {
        r2 = rankingFind(sel, 1);
        if (*(s8 *)lbl_801AA12C == 0) {
            if (r2 >= 0) {
                rankingInsert(r2, sel, &lbl_801FDE90, 1);
            }
        } else if (r2 >= 0) {
            rankingInsert(r2, sel, lbl_801AA12C, 1);
        }
    }
    return r;
}

s32 gameSaveRanking(s32 arg0, u8 *arg1) {
    s32 r;
    s32 pad[2];
    ((u8 *)lbl_801AA12C)[0] = arg1[0];
    ((u8 *)lbl_801AA12C)[1] = arg1[1];
    ((u8 *)lbl_801AA12C)[2] = arg1[2];
    switch (lbl_801AAFF8.f10) {
    case 2:
        r = rankingFind((void *)arg0, 0);
        if (r >= 0) {
            rankingInsert(r, arg0, lbl_801AA12C, 0);
        }
        r = rankingFind((void *)arg0, 1);
        if (r >= 0) {
            rankingInsert(r, arg0, lbl_801AA12C, 1);
        }
        break;
    case 5:
        r = rankingFind((void *)arg0, 2);
        if (r >= 0) {
            rankingInsert(r, arg0, lbl_801AA12C, 2);
        }
        break;
    case 6:
        r = rankingFind((void *)arg0, 3);
        if (r >= 0) {
            rankingInsert(r, arg0, lbl_801AA12C, 3);
        }
        break;
    case 0: case 1:
    case 7: case 8: case 9: case 10: case 11: case 12: case 13:
        break;
    }
    return 0;
}

s32 fn_800240B4(void) {
    return 0;
}

extern void fightCreate(void);
extern void *chrCreateForPlayer(void *, s32);
extern void *chrCreate(s32, s32, s32, s32, s32, s32, s32);
extern void fightCreate();
s32 fn_800240BC(s32 unused) {
    u8 *g = (u8 *)&lbl_801AAFF8;
    void *p;
    s32 flag = 0;
    s32 a, b, c, d;
    if (*(s16 *)(g + 0xAA) != 0) {
        p = g + 0xA4;
        flag = 1;
    } else if (*(s16 *)(g + 0x21A) != 0) {
        p = g + 0x214;
        flag = 0;
    }
    *(s32 *)(g + 0x14) = 5;
    *(s32 *)(g + 0x684) = 3;
    *(s32 *)(g + 0x50) = 0xFF;
    a = *(s32 *)(g + 0x698);
    b = *(s32 *)(g + 0x69C);
    c = *(s32 *)(g + 0x6A8);
    d = *(s32 *)(g + 0x6AC);
    *(s32 *)(g + 0x44) = *(s32 *)(g + 0x694);
    fightCreate(0);
    chrCreateForPlayer((s16 *)p, 0);
    if (flag == 0) {
        chrCreate(0, 0x10, a, c, 0, 0x4B, 0);
    } else {
        chrCreate(1, 0x10, b, d, 0, 0x4B, 0);
    }
    *(u32 *)(*(u8 **)(g + 0x668) + 0x11C) |= 2;
    *(u32 *)(*(u8 **)(g + 0x66C) + 0x11C) |= 2;
    return 0;
}

s32 gameCountPlayers(s32);
s32 gameStartOpeningMovie(s32 unused) {
    u8 *g = (u8 *)&lbl_801AAFF8;
    SelE *sel;
    s32 v;
    if (*(s16 *)(g + 0xAA) == 2) {
        sel = (SelE *)(g + 0xA4);
    } else if (*(s16 *)(g + 0x21A) == 2) {
        sel = (SelE *)(g + 0x214);
    }
    if (*(u32 *)(g + 0x684) != 0) {
        return 0;
    }
    *(s32 *)(g + 0x684) = 1;
    if (*(s32 *)(g + 0x10) != 2) {
        return 0;
    }
    if (*(s32 *)(g + 0x48) != 0) {
        return 0;
    }
    if (gameCountPlayers(0) == 2) {
        return 0;
    }
    if (*(s16 *)((u8 *)sel + 0x10) > 1) {
        return 0;
    }
    gameSetMoviePhase();
    fadeSetFlags(1);
    if (sel->f4 == 0) {
        v = 0x10;
    } else {
        v = 0x11;
    }
    switch (sel->fA) {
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
    u8 *g = (u8 *)&lbl_801AAFF8;
    SelE *sel;
    s32 v;
    if (*(s16 *)(g + 0xAA) != 0) {
        sel = (SelE *)(g + 0xA4);
    } else if (*(s16 *)(g + 0x21A) != 0) {
        sel = (SelE *)(g + 0x214);
    }
    gameSetMoviePhase();
    fadeSetFlags(1);
    *(s32 *)(g + 0x684) = 2;
    v = 1;
    if (*(u32 *)((u8 *)lbl_801AA12C + 0x20) != 0) {
        if (sel->f4 == 0) {
            v = 0x10;
        } else {
            v = 0x11;
        }
    }
    switch (sel->fA) {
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
    u8 *g = (u8 *)&lbl_801AAFF8;
    SelE *sel;
    s32 v;
    if (*(s16 *)(g + 0xAA) != 0) {
        sel = (SelE *)(g + 0xA4);
    } else if (*(s16 *)(g + 0x21A) != 0) {
        sel = (SelE *)(g + 0x214);
    }
    if (*(s32 *)(g + 0x10) != 2) {
        gameEnd(0);
        return 0;
    }
    gameSetMoviePhase();
    fadeSetFlags(1);
    if ((*(u32 *)((u8 *)lbl_801AA12C + 0x20) & (1 << sel->fA)) == 0) {
        v = 1;
    } else if (sel->f4 == 0) {
        v = 0x10;
    } else {
        v = 0x11;
    }
    switch (sel->fA) {
    case 1: case 2: case 3: case 4: case 6: case 7: case 8:
    case 10: case 11: case 12: case 13: case 14: case 16: case 17:
        movieStart(sel->fA, v | 0x100);
        break;
    default:
        gameStartEndingMovie(v);
        return 0;
    }
    return 1;
}

void gameStart(s32);
void fightSend(s32);
void selectCreate(s32);
void gamePreloadFight(s32);
void gameCreateFighters(s32);
s32 gameSetMoviePhase(void) {
    ((s32 *)&lbl_801AAFF8)[5] = 7;
    return 0;
}

void gameGotoSelect(s32 a, s32 b) {
    s32 *g = (s32 *)&lbl_801AAFF8;
    switch (g[3]) {
    case 0:
        gameStart(0);
        g[0] = b;
        g[3] = 6;
        g[8] = 0;
        break;
    case 1:
        fightSend(3);
        g[0] = b;
        g[8] = 0;
        break;
    case 6:
        if (g[0] & 0xC) {
            fightSend(2);
            g[8] = 0;
        }
        break;
    case 3:
        if (g[0] & 0xC) {
            fightSend(2);
            g[0] = 2;
            g[3] = 4;
            g[8] = 0;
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
    s32 *g = (s32 *)&lbl_801AAFF8;
    s32 *state = &g[3];
    switch (*state) {
    case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7:
        g[0] = a | 1;
        g[3] = 6;
        g[8] = 0;
        g[0x684 / 4] = 0;
        selectCreate(b);
        break;
    }
}

void gameStartFight(s32 a) {
    s32 *g = (s32 *)&lbl_801AAFF8;
    s32 *state = &g[3];
    switch (*state) {
    case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7:
        g[0] = a | 1;
        g[3] = 3;
        g[8] = 0;
        gamePreloadFight(0);
        gameCreateFighters(0);
        break;
    }
}

void gameGotoGameOver(s32 arg0) {
    s32 *g = (s32 *)&lbl_801AAFF8;
    switch (g[3]) {
    case 2:
    case 7:
        break;
    case 0:
    case 1:
    case 3:
    case 4:
    case 5:
    case 6:
        switch (g[4]) {
        case 0: case 1: case 3: case 4: case 7: case 8:
        case 10: case 11: case 12: case 13:
            break;
        case 2:
        case 6:
        case 9:
            fightSend(0);
            g[0] = arg0;
            g[3] = 2;
            g[8] = 0;
            break;
        case 5:
            g[0] = 1;
            g[3] = 7;
            g[8] = 0;
            g[0x684 / 4] = 3;
            fightSend(6);
            break;
        }
        break;
    }
}

void gameRemovePlayers(s32 arg0);
void gameEnd(s32 unused) {
    s32 *g = (s32 *)&lbl_801AAFF8;
    s32 *state = &g[3];
    switch (*state) {
    case 0: case 1: case 2: case 3: case 4: case 5: case 6:
        gameRemovePlayers(0); break;
    case 7: gameRemovePlayers(2); break;
    }
    *(s32 *)(lbl_801A8D78 + 0x4C) = -1;
    *(s32 *)(lbl_801A8D78 + 0x44) = 3;
    g[0] = 0;
    g[3] = 0;
    g[8] = 0;
    g[4] = 0;
}

void gameRemovePlayers(s32 arg0) {
    s32 i;
    for (i = 0; i < lbl_801AAFF8.f54; i++) {
        if (*(u16 *)((u8 *)&lbl_801AAFF8 + i * 0x170 + 0xA4) & 1) {
            playerLeave((u8 *)&lbl_801AAFF8 + i * 0x170 + 0xA4, arg0);
        }
    }
}

s32 opponentIsFinal(void) {
    s32 *g = (s32 *)&lbl_801AAFF8;
    if (g[3] == 0) {
        return 0;
    }
    if (g[4] == 5 && g[0x48 / 4] >= 0x3E8) {
        return 1;
    }
    if (**(s32 **)((u8 *)g + 0xA0) & 4) {
        return 1;
    }
    return 0;
}

s32 opponentIsSpecial(void) {
    s32 *g = (s32 *)&lbl_801AAFF8;
    if (g[3] == 0) {
        return 0;
    }
    if (**(s32 **)((u8 *)g + 0xA0) & 0x40) {
        return 1;
    }
    return 0;
}

s32 opponentsAreFinished(void) {
    s32 *g = (s32 *)&lbl_801AAFF8;
    if (g[3] == 0) {
        return 0;
    }
    if (*(s32 *)((u8 *)g + 0x9C) & 4) {
        return 1;
    }
    return 0;
}

s32 fn_80024928(void) {
    s32 *g = (s32 *)&lbl_801AAFF8;
    if (**(s32 **)((u8 *)g + 0xA0) & 2) {
        return 1;
    }
    return 0;
}

s32 gameCountPlayers(s32 arg0) {
    u8 *g = (u8 *)&lbl_801AAFF8;
    s16 *p = (s16 *)(g + 0xA4);
    s32 n = 0;
    s32 i;
    for (i = 0; i < *(s32 *)(g + 0x54); i++) {
        s16 v = p[3];
        if (v == 2) {
            n++;
        }
        if (arg0 != 0 && v == 3) {
            n++;
        }
        p = (s16 *)((u8 *)p + 0x170);
    }
    *(s32 *)(g + 0x18) = n;
    return n;
}

static inline s32 CountActive(u8 *g) {
    u8 *e = g + 0xA4;
    s32 cnt = *(s32 *)(g + 0x54);
    s32 n = 0;
    s32 i;
    for (i = 0; i < cnt; i++) {
        if ((*(u16 *)(g + 0xA4) & 1) && *(s16 *)(e + i * 0x170 + 6) == 0) {
            n++;
        }
        g += 0x170;
    }
    return n;
}

s32 gameCountActive(s32 unused) {
    return CountActive((u8 *)&lbl_801AAFF8);
}

s32 gameCountContinue(s32 unused) {
    u8 *g = (u8 *)&lbl_801AAFF8;
    s16 *p = (s16 *)(g + 0xA4);
    s32 n = 0;
    s32 i;
    for (i = 0; i < *(s32 *)(g + 0x54); i++) {
        if (p[3] == 3) {
            n++;
        }
        p = (s16 *)((u8 *)p + 0x170);
    }
    return n;
}

s32 gameGetContinueCount(void) {
    u8 *g = (u8 *)&lbl_801AAFF8;
    u8 *b = g + 0xA4;
    s16 *p = (s16 *)(g + 0xA4);
    s32 i;
    for (i = 0; i < *(s32 *)(g + 0x54); i++) {
        if (p[3] == 3) {
            b += i * 0x170;
            return *(s32 *)(b + 0x18) / 114;
        }
        p = (s16 *)((u8 *)p + 0x170);
    }
    return -1;
}

void gameCheckContinue(void) {
    extern void fightSend(s32);
    s32 *g = (s32 *)&lbl_801AAFF8;
    u8 *e;
    u8 *e2;
    s32 i;
    s32 n;
    s32 tmp[4];
    e = e2 = (u8 *)g + 0xA4;
    switch (lbl_801AAFF8.f10) {
    case 0: case 1: case 3: case 4: case 5: case 7: case 8:
    case 10: case 11: case 12: case 13:
        break;
    case 2:
    case 6:
    case 9:
        for (i = 0; i < g[0x54 / 4]; i++) {
            if (*(s16 *)(e + 6) == 3 && *(s32 *)(e + 0x18) < 0) {
                *(s32 *)(e + 0x18) = 0x474;
            }
            e += 0x170;
        }
        n = 0;
        for (i = 0; i < g[0x54 / 4]; i++) {
            if (*(s16 *)(e2 + 6) == 2) {
                n++;
            }
            e2 += 0x170;
        }
        g[6] = n;
        if (n == 0) {
            switch (g[3]) {
            case 1:
                break;
            case 0: case 2: case 3: case 4: case 5: case 6: case 7:
                fightSend(1);
                g[0] = 0;
                g[3] = 1;
                g[8] = 0;
                break;
            }
        }
        break;
    }
}

extern u8 lbl_801A8C74[];
s32 gameCountJoined(s32 arg0) {
    u8 *g = (u8 *)&lbl_801AAFF8;
    s16 *p = (s16 *)(g + 0xA4);
    s32 n = 0;
    s32 i;
    for (i = 0; i < *(s32 *)(g + 0x54); i++) {
        s16 v = p[3];
        if (v == 1) {
            n++;
        }
        if (v == 2) {
            n++;
        }
        p = (s16 *)((u8 *)p + 0x170);
    }
    return n;
}

void gameSetWinner(u16 *arg0, s32 arg1) {
    s32 n = 0;
    s32 i;
    switch (arg1) {
    case 0:
        for (i = 0; i < lbl_801AAFF8.f54; i++) {
            if (*(u16 *)((u8 *)&lbl_801AAFF8 + i * 0x170 + 0xA4) & 4) {
                n++;
            }
        }
        if (n == 0) {
            *arg0 |= 4;
        }
        break;
    case 1:
        for (i = 0; i < lbl_801AAFF8.f54; i++) {
            *(u16 *)((u8 *)&lbl_801AAFF8 + i * 0x170 + 0xA4) &= ~4;
        }
        *arg0 |= 4;
        break;
    }
}

s32 gameSkipPressed(s32 arg0) {
    u8 *g = (u8 *)&lbl_801AAFF8;
    u8 *q = lbl_801A8C74;
    u8 *e = g + 0xA4;
    s32 i;
    for (i = 0; i < *(s32 *)(g + 0x54); i++) {
        s32 f = 0;
        s16 t = *(s16 *)(e + i * 0x170 + 6);
        if (t == 2 && *(s32 *)(e + i * 0x170 + 0x18) > 10) {
            f = 1;
        }
        if (t == 3 && *(s32 *)(e + i * 0x170 + 0x18) < 0) {
            f = 1;
        }
        if (f) {
            if (arg0 == 0) {
                if (*(s32 *)(q + i * 0x40 + 0x28) & 0x1000) {
                    return 1;
                }
            } else {
                if (*(s32 *)(q + i * 0x40 + 0x28) & 0x100) {
                    return 1;
                }
                if (*(s32 *)(q + i * 0x40 + 0x28) & 0x1000) {
                    return 1;
                }
            }
        }
        if (*(s32 *)(g + 0x10) == 10 && (*(s32 *)(q + i * 0x40 + 0x28) & 0x1000)) {
            return 1;
        }
    }
    return 0;
}

void gameSend(s32 arg0) {
    *(s32 *)((u8 *)&lbl_801AAFF8 + 4) = arg0;
    taskSendAll(2);
}

extern void gameUpdate();
extern void gameUpdatePlayers();
extern void gameUpdatePause();
void playerDraw(void *arg0, int arg1);
extern void playerUpdate();
typedef struct { u16 s0; u8 pad2[0x4]; s16 s6; u8 pad8[0x14 - 8]; s32 f14; s32 f18; u8 pad1C[0x170 - 0x1C]; } E24D94;
typedef struct { s32 f0, f4, f8, fC, f10, f14, f18, f1C, f20; u8 pad24[0x54 - 0x24]; s32 n; u8 pad58[0xA4 - 0x58]; E24D94 e[1]; } G24D94;

s32 gameTask(s32 *arg0, u32 arg1) {
    G24D94 *g = (G24D94 *)&lbl_801AAFF8;
    s32 *mode;
    s32 i;
    s32 n;
    E24D94 *p;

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
                g->f0 |= 0x40;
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
        mode = (s32 *)(lbl_801A8D78 + 0x44);
        if (*mode == 7) {
            break;
        }
        gameUpdate(0);
        for (i = 0; i < g->n; i++) {
            playerUpdate(&g->e[i], 0);
        }
        n = 0;
        p = g->e;
        for (i = 0; i < g->n; i++) {
            if (p->s6 == 2) {
                n++;
            }
            p++;
        }
        g->f18 = n;
        gameUpdatePlayers(0);
        if (*mode == 9) {
            break;
        }
        gameUpdatePause(0);
        if (g->f10 != 0 && g->f14 != 7) {
            for (i = 0; i < g->n; i++) {
                playerDraw(&g->e[i], 0);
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

void fn_80025060(void) {

}

s32 fn_80025064(void) {
    return 0;
}

void gameUpdatePlayers(void) {
    register s32 i;
    s32 j;
    s32 cnt;
    E24D94 *p;
    E24D94 *e;

    e = p = ((G24D94 *)&lbl_801AAFF8)->e;
    if (*(s32 *)(lbl_801A8D78 + 0x44) == 9) {
        return;
    }
    switch (lbl_801AAFF8.fC) {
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
        for (i = 0; i < lbl_801AAFF8.f54; i++) {
            long t = p->s6;
            if (t == 2) {
                cnt++;
            }
            if (t == 3) {
                ++cnt;
            }
            p += 1;
        }
        lbl_801AAFF8.f18 = cnt;
        if (!cnt) {
            break;
        }
        lbl_801A8C34->f24 = lbl_801A8C34->f28 = lbl_801A8C34->f20 = lbl_801A8C34->f2C = 0;
        lbl_801A8C34->f38 = 0;
        for (j = 0; j < lbl_801AAFF8.f54; j++) {
            if (e[j].s6 == 2 && e[j].f18 > 10) {
                lbl_801A8C34->f24 |= ((PadState *)lbl_801A8C74)[j].f24;
                lbl_801A8C34->f28 |= ((PadState *)lbl_801A8C74)[j].f28;
                lbl_801A8C34->f20 |= ((PadState *)lbl_801A8C74)[j].f20;
                lbl_801A8C34->f2C |= ((PadState *)lbl_801A8C74)[j].f2C;
                if (((PadState *)lbl_801A8C74)[j].f38 < 0) {
                    lbl_801A8C34->f38 = -1 - j;
                }
            }
        }
        break;
    }
}

extern char lbl_801A8760[];
int taskGetCount(void);
s32 heapCountUsed(s32 arg0);
void padRumbleStopAll(void);
void recordAddUse(void *arg, s32 b);

static inline void ResetRound(void) {
    u8 *g = (u8 *)&lbl_801AAFF8;
    gameSetLife(lbl_801AA12C);
    *(s32 *)(g + 0x70) = 0;
    *(s32 *)(g + 0x104) = 0;
    *(s16 *)(g + 0xD2) = 0;
    *(s16 *)(g + 0xD4) = 0;
    *(s16 *)(g + 0xD6) = 0x1E00;
    *(s32 *)(g + 0x274) = 0;
    *(s16 *)(g + 0x242) = 0;
    *(s16 *)(g + 0x244) = 0;
    *(s16 *)(g + 0x246) = 0x1E00;
    *(s32 *)(g + 0x3E4) = 0;
    *(s16 *)(g + 0x3B2) = 0;
    *(s16 *)(g + 0x3B4) = 0;
    *(s16 *)(g + 0x3B6) = 0x1E00;
    *(s32 *)(g + 0x554) = 0;
    *(s16 *)(g + 0x522) = 0;
    *(s16 *)(g + 0x524) = 0;
    *(s16 *)(g + 0x526) = 0x1E00;
}

static inline void ResetPlayers(void) {
    G24D94 *g = (G24D94 *)&lbl_801AAFF8;
    E24D94 *p = g->e;
    s32 i;
    for (i = 0; i < g->n; i++) {
        recordAddUse(&p[i], 0);
        p[i].f14 = 0;
        p[i].s0 &= ~0x40;
    }
}

static inline void NextRound(void) {
    s32 *g = (s32 *)&lbl_801AAFF8;
    s32 *state = &g[3];
    switch (*state) {
    case 0: case 1: case 2:
        break;
    case 3: case 4: case 5: case 6: case 7:
        if (opponentsAreFinished() == 0) {
            opponentsSetCurrent(0);
            gameStartFight(8);
        } else {
            g[0] = 1;
            g[3] = 7;
            g[8] = 0;
            gameStartChrMovie(0);
        }
        break;
    }
}

void gameUpdatePause(void) {
    s16 fn_8000ABE8(s32);
    s32 pauseUpdate(void *);
    s32 *g = (s32 *)&lbl_801AAFF8;

    switch (g[3]) {
    case 0:
        break;
    case 1: case 2: case 3: case 5: case 6: case 7:
        if (g[0] & 0x20) {
            if (pauseUpdate(lbl_801A8C34) < 0) {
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
    GSt *g = &lbl_801AAFF8;
    s32 t = taskGetCount();

    heapCountUsed((s32)lbl_801A8760);
    if (g->f10 == 0) {
        gameEnd(0);
    } else if (t <= 3) {
        padRumbleStopAll();
        g->f0 &= ~0x40;
        switch (g->fC) {
        case 0:
        case 5:
            break;
        case 2:
            gameEnd(0);
            break;
        case 4: {
            s32 n = 0;
            u8 *p = (u8 *)g;
            s32 i;
            for (i = 0; i < g->f54; i++) {
                s16 v = *(s16 *)(p + 0xAA);
                if ((v == 2 || v == 3) && !(*(u16 *)(p + 0xA4) & 0x40)) {
                    n++;
                }
                p += 0x170;
            }
            if (n == 0) {
                g->f14 = 4;
                g->f44 = g->f98;
                gameStartFight(8);
            } else {
                gameStartSelect(8, 0);
            }
            break;
        }
        case 7:
            switch (g->f10) {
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
            switch (g->f10) {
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
                if (g->f0 & 0x100) {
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
                if (g->f0 & 0x100) {
                    g->f14 = 4;
                    gameStartFight(8);
                } else {
                    g->f48++;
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
            switch (g->f10) {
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
                g->f98 = g->f44;
            }
            break;
        }
    }
}
extern void gameNextState(s32);
extern void recordAddTime(s32);
void gameUpdate(void) {
    s32 *g = (s32 *)&lbl_801AAFF8;
    s32 v;
    if (g[0] & 0x40) {
        gameNextState(0);
    }
    recordAddTime(g[3]);
    g[8] = g[8] + 1;
    v = g[3];
    switch (v) {
    case 0: case 1: case 2: case 3:
    case 4: case 5: case 6: case 7:
        g[7] = g[7] + 1;
        break;
    }
}

void editClear(void) {
    extern St80026 lbl_801AB6B0;
    St80026 *s = &lbl_801AB6B0;
    int i;
    s->f0 = 0;
    s->f4 = 0;
    s->f8 = -1;
    s->fC = 0;
    s->f10 = -1;
    s->f14 = -1;
    s->f18 = 0;
    s->f1C = 0;
    for (i = 0; i < 256; i++) {
        s->w[0][i] = 0;
        s->b[0][i] = 0;
    }
    s->f520 = 0;
    s->f524 = NULL;
}

void editOpen(u8 *arg0, s32 arg1) {
    extern St80026 lbl_801AB6B0;
    St80026 *s = &lbl_801AB6B0;
    int i;
    s->f0 = 0;
    s->f4 = 0;
    s->f8 = arg1;
    s->fC = 0;
    s->f10 = -1;
    s->f14 = -1;
    s->f18 = 0;
    s->f1C = 0;
    for (i = 0; i < 256; i++) {
        s->w[0][i] = 0;
        s->b[0][i] = 0;
    }
    s->f520 = 0;
    s->f524 = arg0;
    if (s->f524 != NULL) {
        *s->f524 = 0;
    }
}

void editSelect(s32 arg0) {
    extern St80026 lbl_801AB6B0;
    St80026 *s = &lbl_801AB6B0;
    int i;
    if (!(s->fC & 8) && (s->fC & 1) && s->f10 >= 0) {
        s->fC |= 8;
        return;
    }
    s->fC = 1;
    s->f10 = arg0;
    s->f14 = -1;
    s->f18 = 0;
    s->f1C = 0;
    for (i = 0; i < 256; i++) {
        s->w[0][i] = 0;
        s->b[0][i] = 0;
    }
    s->f520 = 0;
    if (s->f524 != NULL) {
        *s->f524 = 0;
    }
}

void editClearFlags(s32 arg0) {
    extern s32 lbl_801AB6B0[];
    lbl_801AB6B0[3] &= ~arg0;
}

void editToggleFlags(s32 arg0) {
    extern s32 lbl_801AB6B0[];
    lbl_801AB6B0[3] ^= arg0;
}
