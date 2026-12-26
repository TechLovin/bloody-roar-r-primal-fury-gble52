/* 0x8005C244-0x8006BEF8. Original file name unknown; boundaries from constant pools. */
#include "common.h"
#include "auto/text_80007778.h"
#include "auto/text_8000984C.h"
#include "auto/text_8000A300.h"
#include "auto/text_8000C85C.h"
#include "auto/text_8000DDBC.h"
#include "auto/text_80017E34.h"
#include "auto/text_80021D60.h"
#include "auto/text_80022F58.h"
#include "auto/text_8003DD68.h"
#include "auto/text_8004FA64.h"
#include "auto/text_8005C244.h"
#include "auto/text_8006BDA8.h"
#include "auto/text_8006BEF8.h"
#include "auto/text_80089318.h"
#include "auto/text_8008DFB4.h"
#include "auto/text_800E7A18.h"
#include "game/d_put.h"
#include "game/mc_main.h"
#include "stdio.h"
#include "string.h"




#define SLIDE_OUT_DOWN(e) do { (e)->destY = ((e)->h * 4 + 0x1e0) << 16; (e)->posTime = 20; (e)->animFlags |= 0x2000000; } while (0)

static s16 moviePlayerSel;
static s32 titleMenuCount;
static s32 moviePlayerWait;

/* The values of the options menu. */
typedef struct MenuValues {
    /* 0x00 */ s16 comStrength;
    /* 0x02 */ s16 life;
    /* 0x04 */ s16 winsNeeded;
    /* 0x06 */ s16 teamSize; /* 0: 3 characters, 1: 5 */
    /* 0x08 */ s16 roundTime;
    /* 0x0A */ s16 walls;
    /* 0x0C */ s16 blood;
    /* 0x0E */ s16 unk0E;
    /* 0x10 */ s16 stereo;
    /* 0x12 */ s16 seVolume;
    /* 0x14 */ s16 bgmVolume;
    /* 0x16 */ s16 bgmNo; /* the piece in the music player */
    /* 0x18 */ s16 sfxType; /* the kind in the sound test */
    /* 0x1A */ s16 sfxNo; /* the effect in the sound test */
    /* 0x1C */ s16 sfxLoaded; /* the kind whose banks are loaded */
    /* 0x1E */ s16 pack; /* handle of the open sound file */
    /* 0x20 */ s16 bank; /* the bank loaded last */
    /* 0x22 */ s16 bankCount; /* number of banks loaded */
    /* 0x24 */ s16 statsPage; /* the kind of statistic */
    /* 0x26 */ s16 statsChr; /* the character it is about */
    /* 0x28 */ s16 autoSave;
    /* 0x2A */ s16 chrCount;
    /* 0x2C */ s16 buttons[4][9]; /* the button settings of each player, then rumble */
} MenuValues;

typedef struct MenuWork {
    /* 0x00 */ MenuValues cur;
    /* 0x74 */ MenuValues saved; /* what they were when the menu opened */
} MenuWork;

MenuWork menuWork;
/* the values of the cheats page */
s16 cheatsWork[10];
/* Option menu rows, top to bottom: text alpha, height, text y, bar y, bar alpha. */
s32 menuTextAlpha[11];
s32 menuRowHeight[11];
s32 menuTextY[11];
s32 menuBarY[11];
s32 menuBarAlpha[11];

/* the items of the options menu, then of each page: [item][value] */
static char *menuNames[7] = {
    "OPTIONS", "GAME SETTINGS", "CONTROLLER CONFIGURATION", "AUDIO SETTINGS", "STATISTICS", "MEMORY CARD",
    "BACK",
};
static char *page1Values[8][8] = {
    { "GAME SETTINGS" },
    {
        "COM STRENGTH          1", "COM STRENGTH          2", "COM STRENGTH          3",
        "COM STRENGTH          4", "COM STRENGTH          5", "COM STRENGTH          6",
        "COM STRENGTH          7", "COM STRENGTH          8",
    },
    {
        "PLAYER STRENGTH       1", "PLAYER STRENGTH       2", "PLAYER STRENGTH       3",
        "PLAYER STRENGTH       4", "PLAYER STRENGTH       5", "PLAYER STRENGTH       6",
        "PLAYER STRENGTH       7", "PLAYER STRENGTH       8",
    },
    {
        "TIME LIMIT          20 sec", "TIME LIMIT          40 sec", "TIME LIMIT          60 sec",
        "TIME LIMIT          90 sec", "TIME LIMIT         INFINITE",
    },
    {
        "MATCH TO               ", "MATCH TO              1", "MATCH TO              2",
        "MATCH TO              3", "MATCH TO              4", "MATCH TO              5",
    },
    { "TEAM MEMBERS          3", "TEAM MEMBERS          5" },
    { "DEFAULT SETTINGS" },
    { "BACK" },
};
static char *page2Values[13][8] = {
    { "CONTROLLER CONFIGURATION", " " },
    { "     PLAYER 1", "     PLAYER 2" },
    {
        "          PUNCH", "           KICK", "          BEAST", "          BLOCK", "        NEAR SIDE",
        "         FAR SIDE", "          HYPER", "          ERROR",
    },
    {
        "          PUNCH", "           KICK", "          BEAST", "          BLOCK", "        NEAR SIDE",
        "         FAR SIDE", "          HYPER", "          ERROR",
    },
    {
        "          PUNCH", "           KICK", "          BEAST", "          BLOCK", "        NEAR SIDE",
        "         FAR SIDE", "          HYPER", "          ERROR",
    },
    {
        "          PUNCH", "           KICK", "          BEAST", "          BLOCK", "        NEAR SIDE",
        "         FAR SIDE", "          HYPER", "          ERROR",
    },
    {
        "          PUNCH", "           KICK", "          BEAST", "          BLOCK", "        NEAR SIDE",
        "         FAR SIDE", "          HYPER", "          ERROR",
    },
    {
        "          PUNCH", "           KICK", "          BEAST", "          BLOCK", "        NEAR SIDE",
        "         FAR SIDE", "          HYPER", "          ERROR",
    },
    {
        "          PUNCH", "           KICK", "          BEAST", "          BLOCK", "        NEAR SIDE",
        "         FAR SIDE", "          HYPER", "          ERROR",
    },
    { "RUMBLE FEATURE" },
    { "           OFF", "            ON" },
    { "DEFAULT SETTINGS" },
    { "BACK" },
};
static char *page3Values[10][30] = {
    { "AUDIO SETTINGS" },
    { "AUDIO OUTPUT          MONO", "AUDIO OUTPUT         STEREO" },
    { "MUSIC VOLUME                 " },
    { "SFX VOLUME                   " },
    {
        "MUSIC PLAYER        OPENING", "MUSIC PLAYER          MODE", "MUSIC PLAYER         SELECT",
        "MUSIC PLAYER        PROLOGUE", "MUSIC PLAYER           VS", "MUSIC PLAYER        STAGE 1",
        "MUSIC PLAYER        STAGE 2", "MUSIC PLAYER        STAGE 3", "MUSIC PLAYER        STAGE 4",
        "MUSIC PLAYER        STAGE 5", "MUSIC PLAYER        STAGE 6", "MUSIC PLAYER        STAGE 7",
        "MUSIC PLAYER        STAGE 8", "MUSIC PLAYER        STAGE 9", "MUSIC PLAYER        STAGE 10",
        "MUSIC PLAYER          WIN", "MUSIC PLAYER          LOSE", "MUSIC PLAYER        EPILOGUE",
        "MUSIC PLAYER        CREDITS", "MUSIC PLAYER       CHALLENGER", "MUSIC PLAYER        CONTINUE",
        "MUSIC PLAYER       GAME OVER", "MUSIC PLAYER        RANKING",
    },
    {
        " ", " ", " ", " ", " ", "                   ASIAN GATE", "                 CHINESE TEMPLE",
        "                    FREEWAY", "                AIRCRAFT CARRIER",
        "                MIDNIGHT ROOFTOP", "                   BACK ALLEY", "                    AQUARIUM",
        "                 INDIAN PALACE", "                EVIL LABORATORY",
        "                CHAOS LABORATORY", " ", " ", " ", " ", " ", " ", " ", " ", " ",
    },
    {
        "SFX TYPE             SHELL", "SFX TYPE              GAME", "SFX TYPE             VOICE",
        "SFX TYPE            STAGE 1", "SFX TYPE            STAGE 2", "SFX TYPE            STAGE 3",
        "SFX TYPE            STAGE 4", "SFX TYPE            STAGE 5", "SFX TYPE            STAGE 6",
        "SFX TYPE            STAGE 7", "SFX TYPE            STAGE 8", "SFX TYPE            STAGE 9",
        "SFX TYPE            STAGE 10", "SFX TYPE             ALICE", "SFX TYPE            BAKURYU",
        "SFX TYPE            BUSUZIMA", "SFX TYPE             CRONOS", "SFX TYPE              GADO",
        "SFX TYPE            GANESHA", "SFX TYPE             JENNY", "SFX TYPE             KOHRYU",
        "SFX TYPE              LONG", "SFX TYPE            SHENLONG", "SFX TYPE             SHINA",
        "SFX TYPE              STUN", "SFX TYPE             URANUS", "SFX TYPE             URIKO",
        "SFX TYPE              XION", "SFX TYPE              YUGO",
    },
    { "SFX TEST                     " },
    { "DEFAULT SETTINGS" },
    { "BACK" },
};
static char *page4Values[4][18] = {
    { "STATISTICS" },
    {
        "DISPLAY      ARCADE RANKING", "DISPLAY   TIME ATTACK RANKING", "DISPLAY     SURVIVAL RANKING",
        "DISPLAY    OVERALL STATISTICS", "DISPLAY    VS MODE STATISTICS", "DISPLAY      VS MODE MATRIX",
    },
    {
        "                 SHELL", "                 ALICE", "                BAKURYU",
        "                BUSUZIMA", "                 CRONOS", "                  FANG",
        "                  GADO", "                GANESHA", "                 JENNY",
        "                 KOHRYU", "                  LONG", "                SHENLONG",
        "                 SHINA", "                  STUN", "                 URANUS",
        "                 URIKO", "                  XION", "                  YUGO",
    },
    { "BACK" },
};
static char *page5Values[5][2] = {
    { "MEMORY CARD" },
    { "AUTO SAVE   OFF", "AUTO SAVE    ON" },
    { "LOAD" },
    { "SAVE" },
    { "BACK" },
};
static char *page8Values[3][20] = {
    { "MOVIE PLAYER" },
    {
        "MOVIE PLAY   OPENING", "MOVIE PLAY   PROLOGUE", "MOVIE PLAY    ALICE", "MOVIE PLAY   BAKURYU",
        "MOVIE PLAY   BUSUZIMA", "MOVIE PLAY    CRONOS", "MOVIE PLAY     FANG", "MOVIE PLAY     GADO",
        "MOVIE PLAY   GANESHA", "MOVIE PLAY    JENNY", "MOVIE PLAY    KOHRYU", "MOVIE PLAY     LONG",
        "MOVIE PLAY   SHENLONG", "MOVIE PLAY    SHINA", "MOVIE PLAY     STUN", "MOVIE PLAY    URANUS",
        "MOVIE PLAY    URIKO", "MOVIE PLAY     XION", "MOVIE PLAY     YUGO", "MOVIE PLAY   CREDITS",
    },
    { "BACK" },
};
static char *page9Values[10][4] = {
    { "CHEATS" },
    { "CHEATS                  OFF", "CHEATS                   ON" },
    {
        "KIDS MODE               OFF", "KIDS MODE            BIG HEADS", "KIDS MODE               KIDS",
        "KIDS MODE             BIG ARMS",
    },
    {
        "CHANGE BOUNDARIES       OFF", "CHANGE BOUNDARIES     NO WALLS", "CHANGE BOUNDARIES   FINAL ROUND",
        "CHANGE BOUNDARIES    WEAK WALLS",
    },
    { "CHANGE GAME SPEED       OFF", "CHANGE GAME SPEED    LOW SPEED", "CHANGE GAME SPEED    HIGH SPEED" },
    { "NO BLOCKING             OFF", "NO BLOCKING              ON" },
    { "MAX DIFFICULTY          OFF", "MAX DIFFICULTY           ON" },
    { "KNOCK DOWN BATTLE       OFF", "KNOCK DOWN BATTLE        ON" },
    {
        "ONE FORM ONLY           OFF", "ONE FORM ONLY        HUMAN MODE", "ONE FORM ONLY        BEAST MODE",
        "ONE FORM ONLY        HYPER MODE",
    },
    { "BACK" },
};
s32 titleSelection = -1;

static inline void cp8003F018(u32 n, void *src, void *dst) {
    memcpy(dst, src, n);
}

typedef struct PageRange {
    /* 0x0 */ s16 start, end;
} PageRange;

#define UNLOCKS (optionData.unlockedChrs)
/* slot 5 is never listed; 4, 7, 9 and 14 only once their bit is set */
#define SLOT_HIDDEN(i, f) (((i) == 4 && !((f) & 8)) || (i) == 5 || ((i) == 7 && !((f) & 4)) || ((i) == 9 && !((f) & 1)) || ((i) == 14 && !((f) & 2)))

/* trade the records of characters a and b; slot 0 is unused and serves as the temporary */
static inline void swapRecords(CharRecord *rec, int a, int b) {
    int i;
    u16 t;
    memcpy(&rec[0], &rec[a], 0x32);
    memcpy(&rec[a], &rec[b], 0x32);
    memcpy(&rec[b], &rec[0], 0x32);
    for (i = 0; i < 18; i++) {
        t = rec[i].winsAgainst[a];
        rec[i].winsAgainst[a] = rec[i].winsAgainst[b];
        rec[i].winsAgainst[b] = t;
    }
}

/* y position (16.16) of a table row, the rows spread over the screen's height */
#define ROW_Y(row) ((0x119 / menuWork.cur.chrCount * (row) + 0x87) << 16)
/* the same for a table that starts at top */
static inline s32 rowY(int row, int top) {
    return (0x119 / menuWork.cur.chrCount * row + top) << 16;
}

static inline s32 prevSlot(s32 sel) {
    sel--;
    if (sel < 0) {
        sel = 17;
    }
    return sel;
}

#define memcpy(d, s, n) cp8003F018(n, s, d)

#undef memcpy

void *titleCreate(s32 scriptArg) {
    s32 h;
    ScrTask *p;
    aramFileSetCacheFlags(0x2000);
    h = packOpen("fpack/game0003.fpk", 0);
    texIdSet(txgLoad("game/0030.txg", 0x800), 0x6F);
    texIdSet(txgLoad("game/0160.txg", 0x800), 0x69);
    packClose(h);
    aramFileSetCacheFlags(0);
    p = scrCreate("cmn/m_title", 5, 0);
    if (p != 0) {
        p->script.threads[1].regs[0] = scriptArg;
    }
    return p;
}

s32 titleInit(TitleWork *work, s32 unused1) {
    GSt *g = &gameWork;
    OptionMenu *q = &work->menu;
    g->flags = 1;
    g->mode = 1;
    g->screen = 2;
    if (titleSelection >= 0) {
        work->cursor = titleSelection;
    } else {
        work->cursor = 0;
    }
    work->flags = 0;
    work->unk98 = 0;
    work->wait = 0;
    work->moveWait = 0;
    work->idle = 0;
    q->flags = 0;
    q->page = 0;
    q->cursor = 0;
    q->voiceState = 0;
    q->wait = 0;
    q->moveWait = 0;
    if (sysWork.flags & 0x20) {
        sndRequest(0x203, 0xA, 0, 0);
        sndRequest(0x200, 0xA, 0, 0);
        titleReopenMenu(work, unused1);
    } else {
        titleStartLogo(work, unused1);
    }
    return 0;
}

s32 titleUpdateLogo(TitleWork *work, s32 unused1) {
    s32 v = work->wait;
    if (v != 0) {
        if ((padAll.pressed & 0x1000) && v < 0x73) {
            titleSkipLogo(work, unused1);
            return 0;
        }
        work->wait -= 1;
        return 1;
    }
    return 0;
}

s32 titleUpdateStart(TitleWork *p, s32 unused1) {
    if (p->wait != 0) {
        p->wait--;
        return 1;
    }
    p->idle++;
    if (padAll.pressed & 0x1000) {
        sndRequest(0x303, -1, 0x7F00, 0);
        sndRequest(0x300, 6, 0x7F00, 0);
        mcRunStartup(1);
        sndRequest(0x203, 0xA, 0, 0);
        sndRequest(0x200, 0xA, 0, 0);
        titleOpenMenu(p, unused1);
        return 0;
    }
    if (p->idle > 0x12C) {
        sysWork.sysMode = 4;
        gameWork.mode = 1;
        gameWork.flags = 1;
        titleSelection = p->cursor;
        return -1;
    }
    return 1;
}

s32 titleUpdateMenu(TitleWork *p, s32 arg) {
    s32 ret = 5;
    if (p->wait != 0) {
        p->wait--;
        return 5;
    }
    if (p->flags & 2) {
        switch (p->cursor) {
        case 8:
            moviePlayerOpen(p, arg);
            ret = 2;
            break;
        case 9:
            cheatsOpen(p, arg);
            ret = 4;
            break;
        case 10:
            titleOpenOptions(p, arg);
            ret = 1;
            break;
        }
        p->flags &= ~2;
        return ret;
    }
    if (p->moveWait == 0) {
        if (padAll.repeat & 0x10008) {
            s32 v;
            sndRequest(0x300, 0, 0x7F00, 0);
            do {
                p->cursor--;
                if (p->cursor < 0) {
                    p->cursor = 10;
                }
                v = p->cursor;
            } while ((v == 7 && !(optionData.unlockedModes & 2)) ||
                     (v == 8 && !(optionData.unlockedModes & 1)) ||
                     (v == 9 && optionData.unlockedCheats == 0));
            titleMoveMenu(p, arg);
        } else if (padAll.repeat & 0x20004) {
            s32 v;
            sndRequest(0x300, 0, 0x7F00, 0);
            do {
                p->cursor++;
                if (p->cursor > 10) {
                    p->cursor = 0;
                }
                v = p->cursor;
            } while ((v == 7 && !(optionData.unlockedModes & 2)) ||
                     (v == 8 && !(optionData.unlockedModes & 1)) ||
                     (v == 9 && optionData.unlockedCheats == 0));
            titleMoveMenu(p, arg);
        }
    } else {
        p->moveWait--;
    }
    switch (p->cursor) {
    case 0: gameWork.mode = 2; break;
    case 1: gameWork.mode = 3; break;
    case 3: gameWork.mode = 5; break;
    case 2: gameWork.mode = 6; break;
    case 4: gameWork.mode = 9; break;
    case 5: gameWork.mode = 8; break;
    case 6: gameWork.mode = 4; break;
    case 7: gameWork.mode = 7; break;
    case 8:
        gameWork.mode = 0;
        if (padAll.pressed & 0x1100) {
            Obj2d *e;
            sndRequest(0x300, 6, 0x7F00, 0);
            e = p->items[p->cursor];
            e->flags &= ~0x8000;
            e->cmdStart = e->cmd = p->cmdPress;
            e->wait = 0;
            p->flags |= 2;
            p->wait = 0x28;
        }
        break;
    case 9:
        gameWork.mode = 0;
        if (padAll.pressed & 0x1100) {
            Obj2d *e;
            sndRequest(0x300, 6, 0x7F00, 0);
            e = p->items[p->cursor];
            e->flags &= ~0x8000;
            e->cmdStart = e->cmd = p->cmdPress;
            e->wait = 0;
            p->flags |= 2;
            p->wait = 0x28;
        }
        break;
    case 10: {
        u32 *in = &padAll.held;
        if ((*in & 0x60) && dbgOptions.debug != 0) {
            gameWork.mode = 0;
            if (padAll.pressed & 0x1100) {
                SysWork *g;
                s32 *q;
                u32 a, b, v;
                sndRequest(0x300, 6, 0x7F00, 0);
                g = &sysWork;
                g->sysMode = 9;
                ret = 0;
                q = &g->testMode;
                *q = 0;
                titleSelection = p->cursor;
                v = *in;
                a = v & 0x40;
                if (a) *q = 0;
                b = v & 0x20;
                if (b) *q = 10;
                if (a && b) {
                    if ((v & 0x800) || (v & 0x400)) {
                        *q = 4;
                    } else {
                        *q = 1;
                    }
                }
                break;
            }
        }
        gameWork.mode = 0;
        if (padAll.pressed & 0x1100) {
            Obj2d *e;
            sndRequest(0x300, 6, 0x7F00, 0);
            e = p->items[p->cursor];
            e->flags &= ~0x8000;
            e->cmdStart = e->cmd = p->cmdPress;
            e->wait = 0;
            p->flags |= 2;
            p->wait = 0x28;
        }
        break;
    }
    }
    gameWork.flags = 0;
    if (padAll.pressed & 0x200) {
        bgmStop();
        p->idle = 0;
        p->wait = 12;
        gameWork.mode = 1;
        titleMenuWait(p, arg);
        return 3;
    }
    if (gameWork.phase != 0) {
        bgmStop();
        sysWork.sysMode = 6;
        ret = 0;
        titleSelection = p->cursor;
        titleStartMode(p, arg);
    }
    return ret;
}

s32 optionsUpdate(TitleWork *work, void *slide) {
    OptionMenu *p = &work->menu;
    s32 ret = 1;
    if (work->menu.wait != 0) {
        p->wait -= 1;
        return 1;
    }
    switch (p->page) {
    case 0:
        ret = optionsUpdateMain(work, slide);
        break;
    case 1:
        ret = optionsUpdateGame(work, slide);
        break;
    case 2:
        if (sysWork.menuResult == 1) {
            p->page = 0;
            p->cursor = 2;
            optionsSwitchPad(work, 0);
        }
        break;
    case 3:
        ret = optionsUpdateAudio(work, (s32) slide);
        break;
    case 4:
        ret = optionsUpdateStats(work, slide);
        break;
    case 5:
        ret = optionsUpdateCard(work, slide);
        break;
    case 6:
        break;
    }
    if (ret == 0) {
        titleCloseOptions(work, 0);
    }
    return ret;
}

/* Debug report, compiled out in the release build: only the arguments are evaluated. */
#define MENU_REPORT (void)

s32 fn_8005CC38(u32 kind) {
    /* GUESS: each case needs a statement that compiles to nothing, probably a debug report: without
       it the switch and its jump table (ten equal entries) go. The arguments are unknown. */
    switch (kind) {
    case 0:
        MENU_REPORT(kind);
        break;
    case 1:
        MENU_REPORT(kind);
        break;
    case 2:
        MENU_REPORT(kind);
        break;
    case 3:
        MENU_REPORT(kind);
        break;
    case 4:
        MENU_REPORT(kind);
        break;
    case 5:
        MENU_REPORT(kind);
        break;
    case 6:
        MENU_REPORT(kind);
        break;
    case 7:
        MENU_REPORT(kind);
        break;
    case 8:
        MENU_REPORT(kind);
        break;
    case 9:
        MENU_REPORT(kind);
        break;
    }
    return 0;
}

/* the music player's tracks */
const s16 menuCharOrder[24] = {
    0, 10, 11, 23, 19, 6, 2, 7, 3, 4, 5, 1, 8, 9, 21, 17, 20, 22, 15, 18, 13, 12, 14, 0,
};
/* sound ids of the sound test: [bank][number] */
const s16 menuVoices[30][50] = {
    { 0, 1, 2, 3, 4, 5, 6, 7, 8 },
    { 0x100, 0x101, 0x102, 0x103, 0x104, 0x105, 0x106, 0x107, 0x108, 0x109, 0x10A, 0x10B, 0x10C, 0x10D, 0x10E, 0x10F,
      0x110, 0x111, 0x112, 0x113, 0x114, 0x115, 0x116, 0x117, 0x118, 0x119, 0x11A, 0x11B, 0x11C, 0x11D, 0x11E, 0x11F,
      0x120, 0x121, 0x122, 0x123, 0x124, 0x125, 0x126, 0x127, 0x128, 0x129, 0x12A, 0x12B, 0x12C, 0x12D, 0x12E, 0x12F },
    { 0x501, 0x502, 0x508, 0x50D, 0x504, 0x50C, 0x50A, 0x50E, 0x506, 0x507, 0x503, 0x509, 0x510, 0x505, 0x50B, 0x500,
      0x511, 0x512, 0x513, 0x514, 0x515, 0x516, 0x517, 0x518, 0x519, 0x51B, 0x51C, 0x51D, 0x51E, 0x51F, 0x520, 0x521,
      0x522, 0x523, 0x524, 0x525, 0x526, 0x528 },
    { 0x400, 0x401, 0x402, 0x403 },
    { 0x400, 0x401, 0x402, 0x403 },
    { 0x400, 0x401, 0x402, 0x403 },
    { 0x400, 0x401, 0x402, 0x403 },
    { 0x400, 0x401, 0x402, 0x403 },
    { 0x400, 0x401, 0x402, 0x403 },
    { 0x400, 0x401, 0x402, 0x403 },
    { 0x400, 0x401, 0x402, 0x403 },
    { 0x400, 0x401, 0x402, 0x403 },
    { 0x400, 0x401, 0x402, 0x403 },
    { 0x11D, 0x200, 0x201, 0x202, 0x204, 0x205, 0x207, 0x208, 0x209, 0x220, 0x221, 0x222, 0x223, 0x224, 0x225, 0x226,
      0x227, 0x228, 0x229, 0x22A, 0x22B, 0x22C, 0x22D, 0x22E, 0x22F, 0x230, 0x231, 0x232, 0x233, 0x234, 0x235, 0x236 },
    { 0x11D, 0x200, 0x201, 0x202, 0x204, 0x205, 0x206, 0x207, 0x208, 0x209, 0x20A, 0x20B, 0x220, 0x221, 0x222, 0x223,
      0x224, 0x225, 0x226, 0x227, 0x228, 0x229, 0x22A, 0x22B, 0x22C, 0x22D, 0x22E, 0x22F, 0x230, 0x231, 0x232, 0x233,
      0x234, 0x235, 0x236, 0x237, 0x238, 0x239, 0x23A, 0x23B },
    { 0x11F, 0x200, 0x201, 0x202, 0x204, 0x205, 0x206, 0x207, 0x208, 0x209, 0x20A, 0x20B, 0x20C, 0x220, 0x221, 0x222,
      0x223, 0x224, 0x225, 0x226, 0x227, 0x228, 0x229, 0x22A, 0x22B, 0x22C, 0x22D, 0x22E, 0x22F, 0x230, 0x231, 0x232,
      0x233, 0x234, 0x235, 0x236, 0x237, 0x238, 0x239, 0x23A, 0x23B, 0x23C, 0x23D, 0x23E },
    { 0x11D, 0x200, 0x201, 0x202, 0x204, 0x206, 0x205, 0x207, 0x208, 0x209, 0x20A, 0x20B, 0x20C, 0x20D, 0x220, 0x221,
      0x222, 0x223, 0x225, 0x224, 0x226, 0x227, 0x228, 0x229, 0x22A, 0x22B, 0x22C, 0x22D, 0x22E, 0x22F, 0x230, 0x231,
      0x232, 0x233, 0x234, 0x235, 0x236, 0x237, 0x238, 0x239, 0x23A, 0x23B, 0x23C },
    { 0x11D, 0x200, 0x201, 0x202, 0x204, 0x205, 0x206, 0x207, 0x208, 0x209, 0x20A, 0x20B, 0x220, 0x221, 0x222, 0x223,
      0x224, 0x225, 0x226, 0x227, 0x228, 0x229, 0x22A, 0x22B, 0x22C, 0x22D, 0x22E, 0x22F, 0x230, 0x231, 0x232, 0x233 },
    { 0x11D, 0x200, 0x201, 0x202, 0x204, 0x206, 0x205, 0x207, 0x208, 0x20A, 0x20B, 0x220, 0x221, 0x222, 0x223, 0x224,
      0x225, 0x226, 0x227, 0x228, 0x229, 0x22A, 0x22B, 0x22C, 0x22D, 0x22E, 0x22F, 0x230, 0x231, 0x232, 0x233, 0x234,
      0x235, 0x236, 0x237, 0x238, 0x239, 0x23A },
    { 0x11E, 0x200, 0x201, 0x202, 0x204, 0x205, 0x207, 0x208, 0x209, 0x20A, 0x220, 0x221, 0x222, 0x223, 0x224, 0x225,
      0x226, 0x227, 0x228, 0x229, 0x22A, 0x22B, 0x22C, 0x22D, 0x22E, 0x22F, 0x230, 0x231, 0x232, 0x233, 0x234, 0x235,
      0x236, 0x237, 0x238, 0x239, 0x23A, 0x23B, 0x23C, 0x23D, 0x23E },
    { 0x11D, 0x200, 0x201, 0x202, 0x203, 0x204, 0x205, 0x206, 0x208, 0x209, 0x20A, 0x20B, 0x20C, 0x20D, 0x20E, 0x220,
      0x221, 0x222, 0x223, 0x224, 0x225, 0x226, 0x227, 0x228, 0x229, 0x22A, 0x22B, 0x22C, 0x22D, 0x22E, 0x22F, 0x230,
      0x231, 0x232, 0x233, 0x234, 0x235 },
    { 0x11D, 0x200, 0x201, 0x202, 0x204, 0x205, 0x206, 0x207, 0x208, 0x209, 0x220, 0x221, 0x222, 0x223, 0x224, 0x225,
      0x226, 0x227, 0x228, 0x229, 0x22A, 0x22B, 0x22C, 0x22D, 0x22E, 0x22F, 0x230, 0x231, 0x232, 0x233, 0x234, 0x235,
      0x236, 0x237, 0x238, 0x239 },
    { 0x11D, 0x200, 0x201, 0x202, 0x204, 0x205, 0x206, 0x207, 0x208, 0x209, 0x20A, 0x220, 0x221, 0x222, 0x223, 0x224,
      0x225, 0x226, 0x227, 0x228, 0x229, 0x22A, 0x22B, 0x22C, 0x22D, 0x22E, 0x22F, 0x230, 0x231, 0x232, 0x233 },
    { 0x11D, 0x200, 0x201, 0x202, 0x204, 0x205, 0x206, 0x207, 0x208, 0x220, 0x221, 0x222, 0x223, 0x224, 0x225, 0x226,
      0x227, 0x228, 0x229, 0x22A, 0x22B, 0x22C, 0x22D, 0x22E, 0x22F, 0x230, 0x231, 0x232, 0x233, 0x234, 0x235, 0x236,
      0x237, 0x238, 0x239, 0x23A, 0x23B, 0x23C, 0x23D, 0x23E, 0x23F },
    { 0x11D, 0x200, 0x201, 0x202, 0x204, 0x205, 0x206, 0x207, 0x208, 0x209, 0x20A, 0x220, 0x221, 0x222, 0x223, 0x224,
      0x225, 0x226, 0x227, 0x228, 0x229, 0x22A, 0x22B, 0x22C, 0x22D, 0x22E, 0x22F, 0x230, 0x231, 0x232 },
    { 0x11D, 0x200, 0x201, 0x202, 0x204, 0x205, 0x206, 0x207, 0x208, 0x209, 0x20A, 0x220, 0x221, 0x222, 0x223, 0x224,
      0x225, 0x226, 0x227, 0x228, 0x229, 0x22A, 0x22B, 0x22C, 0x22D, 0x22E, 0x22F, 0x230, 0x231, 0x232, 0x233, 0x234,
      0x235, 0x236 },
    { 0x11D, 0x200, 0x201, 0x202, 0x204, 0x205, 0x206, 0x207, 0x208, 0x209, 0x20A, 0x220, 0x221, 0x222, 0x223, 0x224,
      0x225, 0x226, 0x227, 0x228, 0x229, 0x22A, 0x22B, 0x22C, 0x22D, 0x22E, 0x22F, 0x230, 0x231, 0x228, 0x233, 0x234,
      0x236, 0x237, 0x238, 0x239 },
    { 0x11D, 0x200, 0x201, 0x202, 0x204, 0x205, 0x206, 0x207, 0x208, 0x209, 0x20A, 0x20B, 0x20C, 0x220, 0x221, 0x222,
      0x223, 0x224, 0x225, 0x226, 0x227, 0x228, 0x229, 0x22A, 0x22B, 0x22C, 0x22D, 0x22E, 0x22F, 0x230, 0x231, 0x232,
      0x233 },
    { 0x11D, 0x200, 0x201, 0x202, 0x203, 0x204, 0x205, 0x206, 0x207, 0x208, 0x209, 0x220, 0x221, 0x222, 0x223, 0x224,
      0x225, 0x226, 0x227, 0x228, 0x229, 0x22A, 0x22B, 0x22C, 0x22D, 0x22E, 0x22F, 0x230, 0x231, 0x232, 0x233, 0x234 },
};
/* by the value of page 8's item */
const s16 moviePlayerIds[20] = {
    18, 20, 1, 2, 3, 4, 0, 6, 7, 8, 0, 10, 12, 11, 13, 0, 14, 16, 17, 21,
};
/* how far each item's value goes, by page: [row], end not included */
const PageRange page1Ranges[8] = { { 0, 0 }, { 0, 8 }, { 0, 8 }, { 0, 5 }, { 1, 6 }, { 0, 2 } };
const PageRange page2Ranges[13] = {
    { 0, 0 }, { 0, 0 }, { 0, 7 }, { 0, 7 }, { 0, 7 }, { 0, 7 }, { 0, 7 }, { 0, 7 }, { 0, 7 }, { 0, 0 }, { 0, 2 },
};
const PageRange page4Ranges[4] = { { 0, 0 }, { 0, 6 }, { 0, 18 } };
const PageRange page5Ranges[5] = { { 0, 0 }, { 0, 2 } };
const PageRange page8Ranges[3] = { { 0, 0 }, { 0, 20 } };
/* by the bank chosen on page 3: how many entries of menuVoices are used */
const PageRange voiceRanges[30] = {
    { 0, 9 }, { 0, 48 }, { 0, 38 }, { 0, 4 }, { 0, 4 }, { 0, 4 }, { 0, 4 }, { 0, 4 }, { 0, 4 }, { 0, 4 },
    { 0, 4 }, { 0, 4 }, { 0, 4 }, { 0, 32 }, { 0, 40 }, { 0, 44 }, { 0, 43 }, { 0, 32 }, { 0, 38 }, { 0, 41 },
    { 0, 37 }, { 0, 36 }, { 0, 31 }, { 0, 41 }, { 0, 30 }, { 0, 34 }, { 0, 36 }, { 0, 33 }, { 0, 32 },
};
const PageRange page9Ranges[10] = {
    { 0, 0 }, { 0, 2 }, { 0, 4 }, { 0, 4 }, { 0, 3 }, { 0, 2 }, { 0, 2 }, { 0, 2 }, { 0, 4 },
};

/* by page: the items the cursor can be on, end not included */
const PageRange pageRanges[10] = {
    { 1, 7 }, { 1, 8 }, { 2, 13 }, { 1, 10 }, { 1, 4 }, { 1, 5 }, { 0, 0 }, { 0, 0 }, { 1, 3 }, { 1, 10 },
};
/* frame of each character's icon, in the rankings and above the matrix's columns */
const u8 rankIconFrames[20] = { 0, 1, 4, 5, 13, 16, 9, 12, 6, 15, 2, 8, 10, 7, 3, 14, 11 };
const u8 matrixIconFrames[20] = { 0, 1, 4, 5, 13, 16, 9, 12, 6, 15, 2, 10, 8, 7, 14, 3, 11 };
/* the matrix's columns from left to right: x (16.16), alpha and whether it is shown */
const s32 matrixColX[18] = {
    0xD00000, 0x1000000, 0x1300000, 0x1600000, 0x1900000, 0x1C00000, 0x1F00000, 0x2200000, 0x2500000,
    0x2800000, 0x2800000, 0x2800000, 0x2800000, 0x2800000, 0x2800000, 0x2800000, 0x2800000, 0x2800000,
};
const s32 matrixColAlpha[18] = { 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF };
const u8 matrixColShow[18] = { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
/* colours of the title menu's bars, and of the pad configuration's button names */
const u32 titleMenuColors[11] = {
    0xA0100000, 0x78102800, 0x50105000, 0x28107800, 0x0010A000, 0x00445800,
    0x00A01000, 0x4B8C1000, 0x96781000, 0x99540C00, 0x9C320800,
};
const u32 padButtonColors[7] = {
    0x40FF40FF, 0xFF4040FF, 0x808080FF, 0x808080FF, 0x808080FF, 0x808080FF, 0x4040FFFF,
};

/* bit 0: stages 3, 17 and 18 are unlocked */
static inline u32 getStageUnlocks(void) {
    return optionData.unlockedModes;
}

/* add to a menu value, wrapping around at both ends of its range */
static inline void stepValue(s16 *value, s32 delta, s16 start, s16 end) {
    *value += delta;
    if (*value >= end) {
        *value = start;
    } else if (*value < start) {
        *value = end - 1;
    }
}

/* step the value at v, then show the text of the new choice */
#define STEP_ROW(v, table) \
    stepValue(&(v), delta, start, end); \
    o->text = table[row][v]

/* the same, skipping the choices that are still locked */
#define STEP_ROW_WHILE(v, table, locked) \
    do { \
        stepValue(&(v), delta, start, end); \
    } while (locked); \
    o->text = table[row][v]

/* STEP_ROW for a value of the player's button settings */
#define PAD_VALUE(n) (menuWork.cur.buttons[player][n])
#define STEP_PAD_ROW(n, table) \
    PAD_VALUE(n) += delta; \
    if (PAD_VALUE(n) >= end) { \
        PAD_VALUE(n) = start; \
    } else if (PAD_VALUE(n) < start) { \
        PAD_VALUE(n) = end - 1; \
    } \
    o->text = table[row][PAD_VALUE(n)]


short optConvertButton(int a, short b) {
    if (a == 0) {
        switch (b) {
        case 0x10: return 0;
        case 0x20: return 1;
        case 0x40: return 2;
        case 0x280: return 3;
        case 0x800: return 4;
        case 0x1000: return 5;
        case 0x2000: return 6;
        }
        return 7;
    }
    switch (b) {
    case 0: return 0x10;
    case 1: return 0x20;
    case 2: return 0x40;
    case 3: return 0x280;
    case 4: return 0x800;
    case 5: return 0x1000;
    case 6: return 0x2000;
    }
    return 0;
}

s32 menuLoadPage(u32 page) {
    GSt *g = &gameWork;
    s16 (*rows)[9];
    s16 *p;
    u32 f;
    s32 i;
    switch (page) {
    case 1:
        menuWork.cur.comStrength = optionData.comStrength;
        menuWork.cur.life = optionData.life;
        menuWork.cur.winsNeeded = optionData.winsNeeded;
        menuWork.cur.teamSize = (optionData.teamSize == 3) ? 0 : 1;
        menuWork.cur.roundTime = optionData.roundTime;
        menuWork.cur.walls = optionData.walls;
        menuWork.cur.blood = (optionData.blood == 0x80) ? 1 : 0;
        break;
    case 2:
        rows = menuWork.cur.buttons;
        for (i = 0; i < 4; i++) {
            rows[i][1] = optConvertButton(0, saveData.padMaps[i][0]);
            rows[i][0] = optConvertButton(0, saveData.padMaps[i][1]);
            rows[i][2] = optConvertButton(0, saveData.padMaps[i][2]);
            rows[i][3] = optConvertButton(0, saveData.padMaps[i][3]);
            rows[i][4] = optConvertButton(0, saveData.padMaps[i][4]);
            rows[i][5] = optConvertButton(0, saveData.padMaps[i][5]);
            rows[i][6] = optConvertButton(0, saveData.padMaps[i][6]);
            rows[i][7] = optConvertButton(0, saveData.padMaps[i][7]);
            rows[i][8] = optionData.rumble[i];
        }
        break;
    case 3:
        menuWork.cur.stereo = optionData.stereo;
        menuWork.cur.bgmVolume = optionData.bgmVolume;
        menuWork.cur.seVolume = optionData.seVolume;
        menuWork.cur.bgmNo = 0;
        menuWork.cur.sfxType = 0;
        menuWork.cur.sfxNo = 0;
        menuWork.cur.sfxLoaded = menuWork.cur.sfxType;
        menuWork.cur.pack = 0;
        menuWork.cur.bank = 0;
        menuWork.cur.bankCount = 0;
        break;
    case 4:
        menuWork.cur.statsPage = 1;
        menuWork.cur.statsChr = 1;
        p = &menuWork.cur.chrCount;
        menuWork.cur.chrCount = 0xd;
        f = optionData.unlockedChrs;
        if (f & 1) *p += 1;
        if (f & 2) *p += 1;
        if (f & 4) *p += 1;
        if (f & 8) *p += 1;
        if (f & 0x10) *p += 1;
        break;
    case 5:
        menuWork.cur.autoSave = optionData.autoSave;
        break;
    case 8:
        moviePlayerSel = 0;
        break;
    case 9:
        cheatsWork[0] = 3;
        f = optionData.unlockedCheats;
        if (f & 7) cheatsWork[0]++;
        if (f & 0x38) cheatsWork[0]++;
        if (f & 0xC0) cheatsWork[0]++;
        if (f & 0x100) cheatsWork[0]++;
        if (f & 0x200) cheatsWork[0]++;
        if (f & 0x3800) cheatsWork[0]++;
        if (f & 0x200) cheatsWork[0]++;
        if (f & 0x400) cheatsWork[0]++;
        cheatsWork[1] = g->cheatsOn;
        f = optionData.cheats;
        if (f & 1) cheatsWork[2] = 1;
        else if (f & 2) cheatsWork[2] = 2;
        else if (f & 4) cheatsWork[2] = 3;
        else cheatsWork[2] = 0;
        if (f & 8) cheatsWork[3] = 1;
        else if (f & 0x10) cheatsWork[3] = 2;
        else if (f & 0x20) cheatsWork[3] = 3;
        else cheatsWork[3] = 0;
        if (f & 0x40) cheatsWork[4] = 1;
        else if (f & 0x80) cheatsWork[4] = 2;
        else cheatsWork[4] = 0;
        if (f & 0x100) cheatsWork[5] = 1;
        else cheatsWork[5] = 0;
        if (f & 0x200) cheatsWork[6] = 1;
        else cheatsWork[6] = 0;
        if (f & 0x400) cheatsWork[7] = 1;
        else cheatsWork[7] = 0;
        if (f & 0x800) cheatsWork[8] = 1;
        else if (f & 0x1000) cheatsWork[8] = 2;
        else if (f & 0x2000) cheatsWork[8] = 3;
        else cheatsWork[8] = 0;
        break;
    }
    return 0;
}

s32 menuStorePage(s32 page) {
    u32 *f;
    s32 i;
    switch (page) {
    case 1:
        optionData.comStrength = menuWork.cur.comStrength;
        optionData.life = menuWork.cur.life;
        optionData.winsNeeded = menuWork.cur.winsNeeded;
        optionData.teamSize = (menuWork.cur.teamSize == 0) ? 3 : 5;
        optionData.roundTime = menuWork.cur.roundTime;
        optionData.walls = menuWork.cur.walls;
        optionData.blood = (menuWork.cur.blood == 1) ? 0x80 : 0;
        break;
    case 2:
        /* needs the cast: buttons[i] alone puts the offset of the array into each load */
        for (i = 0; i < 4; i++) {
            saveData.padMaps[i][0] = optConvertButton(1, ((s16 (*)[9]) menuWork.cur.buttons[0])[i][1]);
            saveData.padMaps[i][1] = optConvertButton(1, ((s16 (*)[9]) menuWork.cur.buttons[0])[i][0]);
            saveData.padMaps[i][2] = optConvertButton(1, ((s16 (*)[9]) menuWork.cur.buttons[0])[i][2]);
            saveData.padMaps[i][3] = optConvertButton(1, ((s16 (*)[9]) menuWork.cur.buttons[0])[i][3]);
            saveData.padMaps[i][4] = optConvertButton(1, ((s16 (*)[9]) menuWork.cur.buttons[0])[i][4]);
            saveData.padMaps[i][5] = optConvertButton(1, ((s16 (*)[9]) menuWork.cur.buttons[0])[i][5]);
            saveData.padMaps[i][6] = optConvertButton(1, ((s16 (*)[9]) menuWork.cur.buttons[0])[i][6]);
            saveData.padMaps[i][7] = optConvertButton(1, ((s16 (*)[9]) menuWork.cur.buttons[0])[i][7]);
            optionData.rumble[i] = ((s16 (*)[9]) menuWork.cur.buttons[0])[i][8];
        }
        break;
    case 3:
        optionData.stereo = menuWork.cur.stereo;
        optionData.seVolume = menuWork.cur.seVolume;
        optionData.bgmVolume = menuWork.cur.bgmVolume;
        break;
    case 5:
        optionData.autoSave = menuWork.cur.autoSave;
        break;
    case 9:
        gameWork.cheatsOn = cheatsWork[1];
        f = &optionData.cheats;
        *f &= ~7;
        switch (cheatsWork[2]) {
        case 0: break;
        case 1: *f |= 1; break;
        case 2: *f |= 2; break;
        case 3: *f |= 4; break;
        }
        *f &= ~0x38;
        switch (cheatsWork[3]) {
        case 0: break;
        case 1: *f |= 8; break;
        case 2: *f |= 0x10; break;
        case 3: *f |= 0x20; break;
        }
        *f &= ~0xC0;
        switch (cheatsWork[4]) {
        case 0: break;
        case 1: *f |= 0x40; break;
        case 2: *f |= 0x80; break;
        }
        *f &= ~0x100;
        switch (cheatsWork[5]) {
        case 0: break;
        case 1: *f |= 0x100; break;
        }
        *f &= ~0x200;
        switch (cheatsWork[6]) {
        case 0: break;
        case 1: *f |= 0x200; break;
        }
        *f &= ~0x400;
        switch (cheatsWork[7]) {
        case 0: break;
        case 1: *f |= 0x400; break;
        }
        *f &= ~0x3800;
        switch (cheatsWork[8]) {
        case 0: break;
        case 1: *f |= 0x800; break;
        case 2: *f |= 0x1000; break;
        case 3: *f |= 0x2000; break;
        }
        break;
    }
    return 0;
}

s32 menuSetValues(TitleWork *a, PadPage *b, s32 page, s32 player) {
    Obj2d **items;
    int i;
    s32 sel[13];

    switch (page) {
    case 0:
        items = a->menu.mainItems;
        for (i = 0; i < 7; i++) {
            items[i]->text = menuNames[i];
        }
        break;
    case 1:
        items = a->menu.mainItems;
        sel[0] = 0;
        sel[1] = menuWork.cur.comStrength;
        sel[2] = menuWork.cur.life;
        sel[3] = menuWork.cur.roundTime;
        sel[4] = menuWork.cur.winsNeeded;
        sel[5] = menuWork.cur.teamSize;
        sel[6] = 0;
        sel[7] = 0;
        for (i = 0; i < 8; i++) {
            items[10 + i]->text = page1Values[i][sel[i]];
        }
        break;
    case 2:
        if (player == 0) {
            sel[0] = 0;
            sel[1] = 0;
            sel[2] = menuWork.cur.buttons[player][0];
            sel[3] = menuWork.cur.buttons[player][1];
            sel[4] = menuWork.cur.buttons[player][2];
            sel[5] = menuWork.cur.buttons[player][3];
            sel[6] = menuWork.cur.buttons[player][4];
            sel[7] = menuWork.cur.buttons[player][5];
            sel[8] = menuWork.cur.buttons[player][6];
            sel[9] = 0;
            sel[10] = menuWork.cur.buttons[player][8];
            sel[11] = 0;
            sel[12] = 0;
            for (i = 0; i < 13; i++) {
                b->items[player][i]->text = page2Values[i][sel[i]];
            }
        } else if (player == 1) {
            sel[0] = 1;
            sel[1] = 1;
            sel[2] = menuWork.cur.buttons[player][0];
            sel[3] = menuWork.cur.buttons[player][1];
            sel[4] = menuWork.cur.buttons[player][2];
            sel[5] = menuWork.cur.buttons[player][3];
            sel[6] = menuWork.cur.buttons[player][4];
            sel[7] = menuWork.cur.buttons[player][5];
            sel[8] = menuWork.cur.buttons[player][6];
            sel[9] = 0;
            sel[10] = menuWork.cur.buttons[player][8];
            sel[11] = 0;
            sel[12] = 0;
            for (i = 0; i < 13; i++) {
                b->items[player][i]->text = page2Values[i][sel[i]];
            }
        }
        break;
    case 3:
        items = a->menu.mainItems;
        sprintf(page3Values[2][0], "MUSIC VOLUME          %3d", menuWork.cur.bgmVolume);
        sprintf(page3Values[3][0], "SFX VOLUME            %3d", menuWork.cur.seVolume);
        sprintf(page3Values[7][0], "SFX PLAYER            %3d", menuWork.cur.sfxNo + 1);
        sel[0] = 0;
        sel[1] = menuWork.cur.stereo;
        sel[2] = 0;
        sel[3] = 0;
        sel[4] = 0;
        sel[6] = sel[5] = menuWork.cur.bgmNo;
        sel[7] = menuWork.cur.sfxType;
        sel[8] = 0;
        sel[9] = 0;
        sel[10] = 0;
        for (i = 0; i < 10; i++) {
            items[10 + i]->text = page3Values[i][sel[i]];
        }
        break;
    case 4:
        items = a->menu.mainItems;
        sel[0] = 0;
        sel[1] = menuWork.cur.statsPage;
        sel[2] = menuWork.cur.statsChr;
        sel[3] = 0;
        for (i = 0; i < 4; i++) {
            items[10 + i]->text = page4Values[i][sel[i]];
        }
        break;
    case 5:
        items = a->menu.mainItems;
        sel[0] = 0;
        sel[1] = menuWork.cur.autoSave;
        sel[2] = 0;
        sel[3] = 0;
        sel[4] = 0;
        for (i = 0; i < 5; i++) {
            items[10 + i]->text = page5Values[i][sel[i]];
        }
        break;
    case 8:
        items = a->menu.mainItems;
        sel[0] = 0;
        sel[1] = moviePlayerSel;
        sel[2] = 0;
        for (i = 0; i < 3; i++) {
            items[10 + i]->text = page8Values[i][sel[i]];
        }
        break;
    case 9:
        items = a->menu.mainItems;
        sel[0] = 0;
        sel[1] = cheatsWork[1];
        sel[2] = cheatsWork[2];
        sel[3] = cheatsWork[3];
        sel[4] = cheatsWork[4];
        sel[5] = cheatsWork[5];
        sel[6] = cheatsWork[6];
        sel[7] = cheatsWork[7];
        sel[8] = cheatsWork[8];
        sel[9] = 0;
        sel[10] = 0;
        for (i = 0; i < 10; i++) {
            items[10 + i]->text = page9Values[i][sel[i]];
        }
        break;
    }
    return 0;
}

static inline void resetButtonConfig(s16 *config) {
    config[1] = 0;
    config[0] = 1;
    config[2] = 2;
    config[3] = 3;
    config[4] = 4;
    config[5] = 5;
    config[6] = 6;
    config[7] = 7;
    config[8] = 0;
}

s32 menuSetDefaults(u32 page, s32 player) {
    MenuValues *options = &menuWork.cur;
    switch (page) {
    case 1:
        options->comStrength = 3;
        options->life = 3;
        options->winsNeeded = 2;
        options->teamSize = 0;
        options->roundTime = 2;
        options->walls = 1;
        options->blood = 1;
        break;
    case 2:
        resetButtonConfig(options->buttons[player]);
        break;
    case 3: {
        s16 *wait, *volumeB, *volumeA;
        volumeA = &options->seVolume;
        volumeB = &options->bgmVolume;
        wait = &options->bankCount;
        options->stereo = 1;
        options->seVolume = 100;
        options->bgmVolume = 100;
        options->bgmNo = 0;
        options->sfxType = 0;
        options->sfxNo = 0;
        options->sfxLoaded = options->sfxType;
        options->pack = 0;
        options->bank = 0;
        while (*wait != 0) {
            sndBankUnload();
            *wait -= 1;
        }
        bgmSetVolume(*volumeB);
        seSetVolume(*volumeA);
        break;
    }
    case 4:
        options->statsPage = 1;
        options->statsChr = 1;
        break;
    case 5:
        options->autoSave = 0;
        break;
    case 9:
        cheatsWork[1] = 0;
        cheatsWork[2] = 0;
        cheatsWork[3] = 0;
        cheatsWork[4] = 0;
        cheatsWork[5] = 0;
        cheatsWork[6] = 0;
        cheatsWork[7] = 0;
        cheatsWork[8] = 0;
        break;
    }
    return 0;
}

s32 menuIsChanged(void) {
    s16 *p;
    s16 *q;
    s32 i;
    if (menuWork.saved.comStrength != menuWork.cur.comStrength) return 1;
    if (menuWork.saved.life != menuWork.cur.life) return 1;
    if (menuWork.saved.winsNeeded != menuWork.cur.winsNeeded) return 1;
    if (menuWork.saved.teamSize != menuWork.cur.teamSize) return 1;
    if (menuWork.saved.roundTime != menuWork.cur.roundTime) return 1;
    if (menuWork.saved.bgmVolume != menuWork.cur.bgmVolume) return 1;
    if (menuWork.saved.seVolume != menuWork.cur.seVolume) return 1;
    p = menuWork.cur.buttons[0];
    q = menuWork.saved.buttons[0];
    for (i = 0; i < 4; i++) {
        if (q[0] != p[0]) return 1;
        if (q[1] != p[1]) return 1;
        if (q[2] != p[2]) return 1;
        if (q[3] != p[3]) return 1;
        if (q[4] != p[4]) return 1;
        if (q[5] != p[5]) return 1;
        if (q[6] != p[6]) return 1;
        if (q[7] != p[7]) return 1;
        if (q[8] != p[8]) return 1;
        p += 9;
        q += 9;
    }
    if (menuWork.saved.autoSave != menuWork.cur.autoSave) return 1;
    return 0;
}

/* two lines of help for the item under the cursor, by page */
static char *menuLabels[7][2] = {
    { NULL },
    { "Change various game settings.", " " },
    { "Change Player 1 and Player 2 controller configurations.", " " },
    { "Adjust volume levels and choose stereo or mono output.", " " },
    { "View statistics for each character.", " " },
    { "Save and load game data.", " " },
    { "Return to main menu.", " " },
};
static char *page1Labels[8][2] = {
    { NULL },
    { "Set the computer opponent strength.", " " },
    { "Set the player-character strength.", " " },
    { "Set the time limit for one round.", " " },
    { "Set the number of rounds required to win one match.", " " },
    { "Set the number of team members used in", "TEAM BATTLE and VS TEAM BATTLE modes." },
    { "Go back to default game settings.", " " },
    { "Return to options menu.", " " },
};
/* these also depend on the button */
static char *page2Labels[13][8][2] = {
    { { NULL } },
    { { NULL } },
    {
        { "Punch", " " },
        { "Kick", " " },
        { "Beastorize", "Beast attacks" },
        { "Block", "Evade" },
        { "Side-step out of screen", " " },
        { "Side-step into screen", " " },
        { "Hyper-beast transformation", " " },
        { " ", " " },
    },
    {
        { "Punch", " " },
        { "Kick", " " },
        { "Beastorize", "Beast attacks" },
        { "Block", "Evade" },
        { "Side-step out of screen", " " },
        { "Side-step into screen", " " },
        { "Hyper-beast transformation", " " },
        { " ", " " },
    },
    {
        { "Punch", " " },
        { "Kick", " " },
        { "Beastorize", "Beast attacks" },
        { "Block", "Evade" },
        { "Side-step out of screen", " " },
        { "Side-step into screen", " " },
        { "Hyper-beast transformation", " " },
        { " ", " " },
    },
    {
        { "Punch", " " },
        { "Kick", " " },
        { "Beastorize", "Beast attacks" },
        { "Block", "Evade" },
        { "Side-step out of screen", " " },
        { "Side-step into screen", " " },
        { "Hyper-beast transformation", " " },
        { " ", " " },
    },
    {
        { "Punch", " " },
        { "Kick", " " },
        { "Beastorize", "Beast attacks" },
        { "Block", "Evade" },
        { "Side-step out of screen", " " },
        { "Side-step into screen", " " },
        { "Hyper-beast transformation", " " },
        { " ", " " },
    },
    {
        { "Punch", " " },
        { "Kick", " " },
        { "Beastorize", "Beast attacks" },
        { "Block", "Evade" },
        { "Side-step out of screen", " " },
        { "Side-step into screen", " " },
        { "Hyper-beast transformation", " " },
        { " ", " " },
    },
    {
        { "Punch", " " },
        { "Kick", " " },
        { "Beastorize", "Beast attacks" },
        { "Block", "Evade" },
        { "Side-step out of screen", " " },
        { "Side-step into screen", " " },
        { "Hyper-beast transformation", " " },
        { " ", " " },
    },
    { { NULL } },
    {
        { "Turn rumble feature on/off", " " },
    },
    {
        { "Go back to default controls", " " },
    },
    {
        { "Return to pause menu", " " },
        { "Return to options menu", " " },
        { "Return to training menu", " " },
    },
};
static char *page3Labels[10][2] = {
    { NULL },
    { "Choose stereo or mono audio output.", " " },
    { "Adjust music volume.", " " },
    { "Adjust sound effects volume.", " " },
    { "Play various tracks of game music.", "PLAY:X Button   STOP:Y Button" },
    { NULL },
    { "Choose type of sound effect to test.", " " },
    { "Test various sound effects.", "PLAY:X Button   STOP:Y Button" },
    { "Go back to default audio settings.", " " },
    { "Return to options menu.", " " },
};
static char *page5Labels[5][2] = {
    { NULL },
    { "Turn auto save on/off.", " " },
    { "Load game data from a Memory Card.", " " },
    { "Save game data to a Memory Card.", " " },
    { "Return to options menu.", " " },
};
static char *page8Labels[3][2] = {
    { NULL },
    { "Choose a movie to view.", "PLAY:X Button   STOP:Y Button" },
    { "Return to main menu.", " " },
};
static char *page9Labels[10][2] = {
    { NULL },
    { "Turn CHEATS on/off. If you play with CHEATS on,", "your statistics will not be recorded." },
    { "Adjust your character's appearance.", " " },
    { "Adjust the walls in the stages.", " " },
    { "Adjust the speed of the characters.", " " },
    { "Turn blocking on/off.", " " },
    { "Play the game at maximum difficulty.", " " },
    { "Knock your opponent down, or be knocked down", "with a single attack." },
    { "Play the game in one form only,", "no transformations allowed." },
    { "Return to main menu.", " " },
};

/* one-player menu, from 0xAC */

#define SET_LABELS(table) \
    for (i = 0; i < 2; i++) { \
        o = p->labels[i]; \
        o->w = 0x14; \
        o->h = 0x18; \
        o->x = 0x120000; \
        o->y = (o->h * i + 0x168) << 16; \
        o->color = -0x100; \
        o->destColor = -1; \
        o->text = table[p->cursor][i]; \
        o->colorTime = 0x14; \
        o->animFlags |= 4; \
        o->flags &= ~0x10000; \
    }

s32 menuSetLabels(TitleWork *work, PadPage *b, s32 c, s32 d)
{
    Obj2d *o;
    s32 i;
    OptionMenu *p;
    s32 page;
    s32 v;
    u32 sel;

    if (work != 0) {
        page = work->menu.page;
        p = &work->menu;
    } else if (b != 0) {
        page = b->page;
        sel = b->cursor[d];
        switch (sel) {
        case 2: v = menuWork.cur.buttons[d][0]; break;
        case 3: v = menuWork.cur.buttons[d][1]; break;
        case 4: v = menuWork.cur.buttons[d][2]; break;
        case 5: v = menuWork.cur.buttons[d][3]; break;
        case 6: v = menuWork.cur.buttons[d][4]; break;
        case 7: v = menuWork.cur.buttons[d][5]; break;
        case 8: v = menuWork.cur.buttons[d][6]; break;
        case 0:
        case 1:
        case 9:
        case 10:
        case 11:
        case 12: v = 0; break;
        }
    }
    if (c == 1) {
        switch (page) {
        case 0:
            SET_LABELS(menuLabels);
            break;
        case 1:
            SET_LABELS(page1Labels);
            break;
        case 2:
            for (i = 0; i < 2; i++) {
                o = b->labels[d][i];
                if (d == 0) {
                    o->x = 0x120000;
                } else if (d == 1) {
                    o->x = 0x1520000;
                }
                o->w = 0x10;
                o->h = 0x18;
                o->y = (o->h * i + 0x16E) << 16;
                o->color = -0x100;
                o->destColor = -1;
                o->text = page2Labels[b->cursor[d]][v][i];
                if (gameWork.mode == 0 && b->cursor[d] == 12) {
                    o->text = page2Labels[b->cursor[d]][1][i];
                } else if (gameWork.mode == 4 && b->cursor[d] == 12) {
                    o->text = page2Labels[b->cursor[d]][2][i];
                }
                o->colorTime = 0x14;
                o->animFlags |= 4;
                o->flags &= ~0x10000;
            }
            break;
        case 3:
            SET_LABELS(page3Labels);
            break;
        case 5:
            SET_LABELS(page5Labels);
            break;
        case 8:
            SET_LABELS(page8Labels);
            break;
        case 9:
            SET_LABELS(page9Labels);
            break;
        }
    } else if (c == 0) {
        switch (page) {
        case 0:
        case 1:
        case 3:
        case 4:
        case 5:
            p->labels[0]->flags |= 0x10000;
            p->labels[1]->flags |= 0x10000;
            break;
        case 2:
            break;
        case 8:
        case 9:
            break;
        }
    }
    return 0;
}

/* the two arrows around the selected row, and the frames each still has to run */

/* c: 2 = cursor moved, 3 / 4 = left / right pressed, 5 = page opened */
#define ARROWS_ON_ROW(a, b, c, y, i) \
    switch (c) { \
        s32 pos; \
    case 2: \
        sndRequest(0x300, 7, 0x7F00, 0); \
        pos = (y) << 16; \
        menuSetArrows(a, b, 2, pos, i); \
        break; \
    case 3: \
        sndRequest(0x300, 8, 0x7F00, 0); \
        menuSetArrows(a, b, 3, 0, i); \
        break; \
    case 4: \
        sndRequest(0x300, 8, 0x7F00, 0); \
        menuSetArrows(a, b, 4, 0, i); \
        break; \
    case 5: \
        pos = (y) << 16; \
        menuSetArrows(a, b, 5, pos, i); \
        break; \
    }

/* the row has nothing to change: hide the arrows */
#define ARROWS_OFF_ROW(a, b, c, i) \
    switch (c) { \
    case 2: \
        sndRequest(0x300, 7, 0x7F00, 0); \
    case 1: \
    case 3: \
    case 4: \
        menuSetArrows(a, b, 1, 0, i); \
        break; \
    }

static char *menuArrow = ">";
s32 menuSetArrows(TitleWork *work, PadPage *padPage, s32 mode, s32 val, s32 idx) {
    Obj2d *left;
    Obj2d *right;
    s32 *openWait;
    OptionMenu *menu;
    s32 *pressWait;
    s32 page;
    PadPage *menu2 = padPage;

    if (work != 0) {
        menu = &work->menu;
        left = menu->arrows[0];
        right = menu->arrows[1];
        openWait = &menu->wait;
        pressWait = &menu->moveWait;
        page = menu->page;
    } else if (menu2 != 0) {
        left = menu2->arrows[idx][0];
        right = menu2->arrows[idx][1];
        openWait = &menu2->wait[idx];
        pressWait = &menu2->moveWait[idx];
        page = menu2->page;
    }
    switch (mode) {
    case 0:
        switch (page) {
        case 0:
            left->color = 0xff8020ff;
            left->text = menuArrow;
            right->color = 0xff8020ff;
            right->text = menuArrow;
            break;
        case 1:
            left->x = 0x1710000;
            left->w = -0x12;
            left->h = 0x12;
            right->x = 0x20a0000;
            right->w = 0x12;
            right->h = 0x12;
            break;
        case 2:
            if (idx == 0) {
                left->x = 0x870000;
                left->w = -0x12;
                left->h = 0x12;
                left->color = 0xff8020ff;
                left->text = menuArrow;
                right->x = 0x1200000;
                right->w = 0x12;
                right->h = 0x12;
                right->color = 0xff8020ff;
                right->text = menuArrow;
            } else if (idx == 1) {
                left->x = 0x1cb0000;
                left->w = -0x12;
                left->h = 0x12;
                left->color = 0xff8020ff;
                left->text = menuArrow;
                right->x = 0x2640000;
                right->w = 0x12;
                right->h = 0x12;
                right->color = 0xff8020ff;
                right->text = menuArrow;
            }
            break;
        case 3:
            left->x = 0x1710000;
            left->w = -0x12;
            left->h = 0x12;
            right->x = 0x22e0000;
            right->w = 0x12;
            right->h = 0x12;
            break;
        case 4:
            left->x = 0xcf0000;
            left->w = -0x12;
            left->h = 0x12;
            right->x = 0x22e0000;
            right->w = 0x12;
            right->h = 0x12;
            break;
        case 5:
            left->x = 0xf30000;
            left->w = -0x12;
            left->h = 0x12;
            right->x = 0x1320000;
            right->w = 0x12;
            right->h = 0x12;
            break;
        case 8:
            left->x = 0x1050000;
            left->w = -0x12;
            left->h = 0x12;
            left->color = 0xff8020ff;
            left->text = menuArrow;
            right->x = 0x19e0000;
            right->w = 0x12;
            right->h = 0x12;
            right->color = 0xff8020ff;
            right->text = menuArrow;
            break;
        case 9:
            left->x = 0x1830000;
            left->w = -0x12;
            left->h = 0x12;
            left->color = 0xff8020ff;
            left->text = menuArrow;
            right->x = 0x2520000;
            right->w = 0x12;
            right->h = 0x12;
            right->color = 0xff8020ff;
            right->text = menuArrow;
            break;
        }
        break;
    case 2:
        left->y = val;
        left->flags &= ~0x10000;
        right->y = val;
        right->flags &= ~0x10000;
        break;
    case 1:
        left->flags |= 0x10000;
        right->flags |= 0x10000;
        break;
    case 3:
        left->destW = left->w;
        left->w *= 2;
        left->destH = left->h;
        left->color = -1;
        left->destColor = 0xff8020ff;
        left->sizeTime = 4;
        left->colorTime = 4;
        left->animFlags |= 0x24;
        *pressWait = 4;
        break;
    case 4:
        right->destW = right->w;
        right->w *= 2;
        right->destH = right->h;
        right->color = -1;
        right->destColor = 0xff8020ff;
        right->sizeTime = 4;
        right->colorTime = 4;
        right->animFlags |= 0x24;
        *pressWait = 4;
        break;
    case 5:
        switch (page) {
        case 8:
        case 9:
            left->destX = left->x;
            left->y = -left->h << 18;
            left->destY = val;
            left->posTime = 0x14;
            left->animFlags |= 0x2000000;
            left->flags &= ~0x10000;
            right->destX = right->x;
            right->y = -right->h << 18;
            right->destY = val;
            right->posTime = 0x14;
            right->animFlags |= 0x2000000;
            right->flags &= ~0x10000;
            *openWait = 0x14;
            break;
        default:
            left->destX = left->x;
            left->y = (left->h * 4 + 0x1e0) << 16;
            left->destY = val;
            left->posTime = 0x14;
            left->animFlags |= 0x2000000;
            left->flags &= ~0x10000;
            right->destX = right->x;
            right->y = (right->h * 4 + 0x1e0) << 16;
            right->destY = val;
            right->posTime = 0x14;
            right->animFlags |= 0x2000000;
            right->flags &= ~0x10000;
            *openWait = 0x14;
            break;
        }
        break;
    }
    return 0;
}

s32 menuUpdateArrows(TitleWork *work, PadPage *padPage, s32 c, s32 i) {
    OptionMenu *menu;
    PadPage *menu2 = padPage;
    s32 *cursor;
    s32 sel;
    u32 page;

    if (work != 0) {
        menu = &work->menu;
        cursor = &menu->cursor;
        page = menu->page;
        sel = *cursor;
    } else if (menu2 != 0) {
        cursor = menu2->cursor;
        page = menu2->page;
        sel = cursor[i];
    }
    switch (page) {
    case 0:
        switch (c) {
        case 2:
            sndRequest(0x300, 7, 0x7F00, 0);
            break;
        case 1:
        case 3:
        case 4:
        case 5:
            break;
        }
        break;
    case 1:
        switch (sel) {
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
            ARROWS_ON_ROW(work, 0, c, sel * 0x27 + 0x30, 0);
            break;
        case 0:
        case 6:
        case 7:
        default:
            ARROWS_OFF_ROW(work, 0, c, 0);
            break;
        }
        break;
    case 2:
        switch (sel) {
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 10:
            ARROWS_ON_ROW(0, padPage, c, sel * 0x18 + 0x30, i);
            break;
        case 0:
        case 1:
        case 9:
        case 11:
        case 12:
        default:
            ARROWS_OFF_ROW(0, padPage, c, i);
            break;
        }
        break;
    case 3:
        switch (sel) {
        case 1:
        case 2:
        case 3:
        case 4:
        case 6:
        case 7:
            ARROWS_ON_ROW(work, 0, c, sel * 0x1F + 0x30, 0);
            break;
        case 5:
        case 8:
        case 9:
        default:
            ARROWS_OFF_ROW(work, 0, c, 0);
            break;
        }
        break;
    case 4:
        switch (sel) {
        case 1:
        case 2:
            ARROWS_ON_ROW(work, 0, c, sel * 0x12 + 0x30, 0);
            break;
        case 0:
        case 3:
        default:
            ARROWS_OFF_ROW(work, 0, c, 0);
            break;
        }
        break;
    case 5:
        switch (sel) {
        case 1:
            ARROWS_ON_ROW(work, 0, c, sel * 0x3E + 0x30, 0);
            break;
        case 0:
        case 2:
        case 3:
        default:
            ARROWS_OFF_ROW(work, 0, c, 0);
            break;
        }
        break;
    case 8:
        switch (sel) {
        case 1:
            ARROWS_ON_ROW(work, 0, c, sel * 0x68 + 0x30, 0);
            break;
        case 0:
        case 2:
        case 3:
        default:
            ARROWS_OFF_ROW(work, 0, c, 0);
            break;
        }
        break;
    case 9:
        switch (sel) {
        /* locked rows are not shown: move up a line for each one */
        case 8:
            if (!(optionData.unlockedCheats & 0x3800)) sel--;
        case 7:
            if (!(optionData.unlockedCheats & 0x400)) sel--;
        case 6:
            if (!(optionData.unlockedCheats & 0x200)) sel--;
        case 5:
            if (!(optionData.unlockedCheats & 0x100)) sel--;
        case 4:
            if (!(optionData.unlockedCheats & 0xC0)) sel--;
        case 3:
            if (!(optionData.unlockedCheats & 0x38)) sel--;
        case 2:
            if (!(optionData.unlockedCheats & 7)) sel--;
        case 1:
            ARROWS_ON_ROW(work, 0, c, (0x138 / cheatsWork[0]) * sel + 0x30, 0);
            break;
        case 0:
        case 9:
        default:
            ARROWS_OFF_ROW(work, 0, c, 0);
            break;
        }
        break;
    case 6:
    case 7:
        break;
    }
    return 0;
}

/* changes with the bank chosen on page 3 */
static PageRange page3Ranges[10] = {
    { 0, 0 }, { 0, 2 }, { 0, 101 }, { 0, 101 }, { 0, 23 }, { 0, 0 }, { 0, 29 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
};

s32 menuChangeValue(TitleWork *menu, PadPage *menu2, void *slide, s32 delta, s32 player) {
#define LOCKED(v, n, flags, bit) ((v) == (n) && !((flags) & (bit)))
#define EXTRA(n) (cheatsWork[n])
    u32 flags2, flags;
    OptionMenu *items;
    Obj2d *o;
    u32 page;
    s16 start, end;
    s32 row;

    if (menu != NULL) {
        items = &menu->menu;
        page = items->page;
        o = items->items[items->cursor];
        row = items->cursor;
    } else if (menu2 != NULL) {
        page = menu2->page;
        o = menu2->items[player][menu2->cursor[player]];
        row = menu2->cursor[player];
    }
    switch (page) {
    case 0:
        return 0;
    case 1:
        start = page1Ranges[row].start;
        end = page1Ranges[row].end;
        switch (row) {
        case 1: STEP_ROW(menuWork.cur.comStrength, page1Values); break;
        case 2: STEP_ROW(menuWork.cur.life, page1Values); break;
        case 3: STEP_ROW(menuWork.cur.roundTime, page1Values); break;
        case 4: STEP_ROW(menuWork.cur.winsNeeded, page1Values); break;
        case 5: STEP_ROW(menuWork.cur.teamSize, page1Values); break;
        case 0:
        case 6:
        case 7:
        default:
            return 0;
        }
        break;
    case 2:
        start = page2Ranges[row].start;
        end = page2Ranges[row].end;
        switch (row) {
        case 2: STEP_PAD_ROW(0, page2Values); break;
        case 3: STEP_PAD_ROW(1, page2Values); break;
        case 4: STEP_PAD_ROW(2, page2Values); break;
        case 5: STEP_PAD_ROW(3, page2Values); break;
        case 6: STEP_PAD_ROW(4, page2Values); break;
        case 7: STEP_PAD_ROW(5, page2Values); break;
        case 8: STEP_PAD_ROW(6, page2Values); break;
        case 10:
            STEP_PAD_ROW(8, page2Values);
            if ((optionData.rumble[player] = PAD_VALUE(8)) == 1) {
                padRumblePlay(player, 0, 60);
            }
            if (PAD_VALUE(8) == 0) {
                padRumbleSet(player, 2);
            }
            break;
        case 0:
        case 1:
        case 9:
        case 11:
        case 12:
        default:
            return 0;
        }
        break;
    case 3:
        start = page3Ranges[row].start;
        end = page3Ranges[row].end;
        switch (row) {
        case 1:
            STEP_ROW(menuWork.cur.stereo, page3Values);
            sndSetStereo(menuWork.cur.stereo);
            break;
        case 2:
            stepValue(&menuWork.cur.bgmVolume, delta, start, end);
            sprintf(page3Values[2][0], "MUSIC VOLUME          %3d", menuWork.cur.bgmVolume);
            bgmSetVolume(menuWork.cur.bgmVolume);
            break;
        case 3:
            stepValue(&menuWork.cur.seVolume, delta, start, end);
            sprintf(page3Values[3][0], "SFX VOLUME            %3d", menuWork.cur.seVolume);
            seSetVolume(menuWork.cur.seVolume);
            break;
        case 4:
            flags = optionData.unlockedChrs;
            flags2 = getStageUnlocks();
            STEP_ROW_WHILE(menuWork.cur.bgmNo, page3Values,
                LOCKED(menuWork.cur.bgmNo, 13, flags, 8) || LOCKED(menuWork.cur.bgmNo, 12, flags, 4) ||
                LOCKED(menuWork.cur.bgmNo, 14, flags, 2) || LOCKED(menuWork.cur.bgmNo, 3, flags2, 1) ||
                LOCKED(menuWork.cur.bgmNo, 17, flags2, 1) || LOCKED(menuWork.cur.bgmNo, 18, flags2, 1));
            items->items[5]->text = page3Values[5][menuWork.cur.bgmNo];
            break;
        case 6:
            flags = optionData.unlockedChrs;
            STEP_ROW_WHILE(menuWork.cur.sfxType, page3Values,
                LOCKED(menuWork.cur.sfxType, 12, flags, 2) || LOCKED(menuWork.cur.sfxType, 11, flags, 8) ||
                LOCKED(menuWork.cur.sfxType, 10, flags, 4) || LOCKED(menuWork.cur.sfxType, 16, flags, 8) ||
                LOCKED(menuWork.cur.sfxType, 18, flags, 4) || LOCKED(menuWork.cur.sfxType, 20, flags, 1) ||
                LOCKED(menuWork.cur.sfxType, 25, flags, 2));
            menuWork.cur.sfxNo = 0;
            sprintf(page3Values[7][0], "SFX PLAYER            %3d", menuWork.cur.sfxNo + 1);
            page3Ranges[7].end = voiceRanges[menuWork.cur.sfxType].end;
            break;
        case 7: {
            s16 last = voiceRanges[menuWork.cur.sfxType].end;
            s16 first = voiceRanges[menuWork.cur.sfxType].start;

            flags = optionData.unlockedChrs;
            do {
                stepValue(&menuWork.cur.sfxNo, delta, first, last);
            } while (menuWork.cur.sfxType == 2 &&
                     (LOCKED(menuWork.cur.sfxNo, 3, flags, 8) || LOCKED(menuWork.cur.sfxNo, 5, flags, 4) ||
                      LOCKED(menuWork.cur.sfxNo, 7, flags, 1) || LOCKED(menuWork.cur.sfxNo, 12, flags, 2)));
            sprintf(page3Values[7][0], "SFX PLAYER            %3d", menuWork.cur.sfxNo + 1);
            break;
        }
        case 0:
        case 5:
        case 8:
        case 9:
        default:
            return 0;
        }
        break;
    case 4:
        start = page4Ranges[row].start;
        end = page4Ranges[row].end;
        switch (row) {
        case 1:
            STEP_ROW_WHILE(menuWork.cur.statsPage, page4Values, menuWork.cur.statsPage == 0);
            if (menuWork.cur.statsPage >= 4) {
                items->items[2]->flags &= ~0x10000;
            } else {
                items->items[2]->flags |= 0x10000;
            }
            statsShowPage(menu, (s32) slide);
            break;
        case 2:
            flags = optionData.unlockedChrs;
            STEP_ROW_WHILE(menuWork.cur.statsChr, page4Values, menuWork.cur.statsChr == 0 || SLOT_HIDDEN(menuWork.cur.statsChr, flags));
            if (menuWork.cur.statsPage == 4) {
                statsShowVersus(menu, menuWork.cur.statsChr, (s32) slide);
            }
            if (menuWork.cur.statsPage == 5) {
                statsMoveMatrix(menu, menuWork.cur.statsChr, slide);
            }
            break;
        case 0:
        case 3:
        default:
            return 0;
        }
        break;
    case 5:
        start = page5Ranges[row].start;
        end = page5Ranges[row].end;
        switch (row) {
        case 1: STEP_ROW(menuWork.cur.autoSave, page5Values); break;
        case 0:
        case 2:
        default:
            return 0;
        }
        break;
    case 8:
        start = page8Ranges[row].start;
        end = page8Ranges[row].end;
        switch (row) {
        case 1: STEP_ROW_WHILE(moviePlayerSel, page8Values, moviePlayerIsUnlocked(moviePlayerSel) == 0); break;
        case 0:
        case 2:
        default:
            return 0;
        }
        break;
    case 9:
        start = page9Ranges[row].start;
        end = page9Ranges[row].end;
        switch (row) {
        case 1:
            STEP_ROW(EXTRA(1), page9Values);
            cheatsSetColors(menu, EXTRA(1));
            break;
        case 2:
            flags = optionData.unlockedCheats;
            STEP_ROW_WHILE(EXTRA(2), page9Values,
                LOCKED(EXTRA(2), 1, flags, 1) || LOCKED(EXTRA(2), 2, flags, 2) ||
                LOCKED(EXTRA(2), 3, flags, 4));
            break;
        case 3:
            flags = optionData.unlockedCheats;
            STEP_ROW_WHILE(EXTRA(3), page9Values,
                LOCKED(EXTRA(3), 1, flags, 8) || LOCKED(EXTRA(3), 2, flags, 0x10) ||
                LOCKED(EXTRA(3), 3, flags, 0x20));
            break;
        case 4:
            flags = optionData.unlockedCheats;
            STEP_ROW_WHILE(EXTRA(4), page9Values,
                LOCKED(EXTRA(4), 1, flags, 0x40) || LOCKED(EXTRA(4), 2, flags, 0x80));
            break;
        case 5: STEP_ROW(EXTRA(5), page9Values); break;
        case 6: STEP_ROW(EXTRA(6), page9Values); break;
        case 7: STEP_ROW(EXTRA(7), page9Values); break;
        case 8:
            flags = optionData.unlockedCheats;
            STEP_ROW_WHILE(EXTRA(8), page9Values,
                LOCKED(EXTRA(8), 1, flags, 0x800) || LOCKED(EXTRA(8), 2, flags, 0x1000) ||
                LOCKED(EXTRA(8), 3, flags, 0x2000));
            break;
        case 0:
        case 9:
        default:
            return 0;
        }
        break;
    case 6:
    case 7:
        break;
    }
    return 1;
#undef EXTRA
#undef VALUE
#undef LOCKED
}

s32 menuHighlightItem(TitleWork *a, PadPage *b, void *c) {
    s32 start;
    s32 end;
    OptionMenu *p;
    Obj2d **list;
    s32 j;
    Obj2d *it;
    s32 i;
    s32 page;
    if (a != NULL) {
        p = &a->menu;
        list = p->mainItems;
        list += 10;
        page = p->page;
        start = pageRanges[page].start;
        end = pageRanges[page].end;
        if (page == 0) {
            list = p->mainItems;
        }
        for (j = start; j < end; j++) {
            it = list[j];
            if (j == p->cursor) {
                it->color = 0xFF8020FF;
            } else {
                it->color = 0x808080FF;
            }
        }
    } else if (b != NULL) {
        page = b->page;
        start = pageRanges[page].start;
        end = pageRanges[page].end;
        for (i = 0; i < 2; i++) {
            list = b->items[i];
            for (j = start; j < end; j++) {
                it = list[j];
                if (j == b->cursor[i]) {
                    it->color = 0xFF8020FF;
                } else {
                    it->color = 0x808080FF;
                }
            }
            if (b->cursor[i] == 10) {
                list[9]->color = 0xFF8020FF;
            }
        }
    }
    return 0;
}

s32 optionsShowMain(TitleWork *work, s32 show) {
    OptionMenu *base = &work->menu;
    s32 i;
    Obj2d *it;
    switch (show) {
    case 1:
        it = base->mainItems[0];
        it->w = 0x16;
        it->h = 0x16;
        it->x = 0x200000;
        it->destX = it->x;
        it->y = -(it->h * 4) << 16;
        it->destY = 0x200000;
        it->color = 0x40A0FFFF;
        it->posTime = 0x14;
        it->animFlags |= 0x02000000;
        it->flags &= 0xFFFEFFFF;
        for (i = 1; i < 7; i++) {
            it = base->mainItems[i];
            it->w = 0x12;
            it->h = 0x12;
            it->x = 0x200000;
            it->destX = it->x;
            it->y = -(it->h * 4) << 16;
            it->destY = (i * 0x2C + 0x30) << 16;
            it->posTime = 0x14;
            it->animFlags |= 0x02000000;
            it->flags &= 0xFFFEFFFF;
            if (i == base->cursor) {
                it->color = 0xFF8020FF;
            } else {
                it->color = 0x808080FF;
            }
        }
        menuSetValues(work, 0, 0, 0);
        menuSetLabels(work, 0, 1, 0);
        break;
    case 0:
        for (i = 0; i < 7; i++) {
            it = base->mainItems[i];
            it->destX = it->x;
            it->destY = -(it->h * 4) << 16;
            it->posTime = 0x14;
            it->animFlags |= 0x02000000;
        }
        break;
    }
    base->wait = 0x14;
    return 0;
}

s32 optionsUpdateMain(TitleWork *work, void *unused1) {
    s32 ret = 1;
    OptionMenu *p = &work->menu;
    Obj2d *q;
    s32 *v;
    if (work->menu.flags & 2) {
        switch (p->cursor) {
        case 0:
            break;
        case 1:
            p->page = 1;
            p->cursor = 1;
            optionsSwitchGame(work, 1);
            break;
        case 2:
            menuSetLabels(work, 0, 0, 0);
            p->page = 2;
            p->cursor = 2;
            optionsSwitchPad(work, 1);
            break;
        case 3:
            p->page = 3;
            p->cursor = 1;
            optionsSwitchAudio(work, 1);
            break;
        case 4:
            menuSetLabels(work, 0, 0, 0);
            p->page = 4;
            p->cursor = 1;
            optionsSwitchStats(work, 1);
            break;
        case 5:
            p->page = 5;
            p->cursor = 1;
            optionsSwitchCard(work, 1);
            break;
        case 6:
            if (optionData.autoSave != 0) {
                if (menuIsChanged() != 0) {
                    menuStorePage(5);
                    saveData.dirty = 1;
                }
                if (saveData.dirty != 0) {
                    bgmStop();
                    p->flags |= 8;
                    mcRunSave(1);
                    sndRequest(0x203, 10, 0, 0);
                    sndRequest(0x200, 10, 0, 0);
                } else {
                    p->flags &= ~8;
                }
            } else {
                mcFlagsAnd(-9);
            }
            ret = 0;
            break;
        }
        p->flags &= ~2;
        return ret;
    }
    if (padAll.repeat & 0x10008) {
        p->cursor -= 1;
        if (p->cursor < 1) {
            p->cursor = 6;
        }
        menuHighlightItem(work, 0, unused1);
        menuUpdateArrows(work, 0, 2, 0);
        menuSetLabels(work, 0, 1, 0);
    } else if (padAll.repeat & 0x20004) {
        p->cursor += 1;
        if (p->cursor > 6) {
            p->cursor = 1;
        }
        menuHighlightItem(work, 0, unused1);
        menuUpdateArrows(work, 0, 2, 0);
        menuSetLabels(work, 0, 1, 0);
    }
    if (padAll.pressed & 0x200) {
        sndRequest(0x300, 5, 0x7F00, 0);
        p->cursor = 6;
        menuHighlightItem(work, 0, unused1);
        menuUpdateArrows(work, 0, 2, 0);
        menuSetLabels(work, 0, 1, 0);
        q = p->mainItems[6];
        q->flags &= 0xFFFF7FFF;
        v = p->cmdPress;
        q->cmd = v;
        q->cmdStart = v;
        q->wait = 0;
        p->flags |= 2;
        p->wait = 0x18;
    } else if (padAll.pressed & 0x1100) {
        sndRequest(0x300, 6, 0x7F00, 0);
        q = p->mainItems[p->cursor];
        q->flags &= 0xFFFF7FFF;
        v = p->cmdPress;
        q->cmd = v;
        q->cmdStart = v;
        q->wait = 0;
        p->flags |= 2;
        p->wait = 0x18;
    }
    return 1;
}

s32 optionsShowGame(TitleWork *work, s32 show) {
    OptionMenu *m = &work->menu;
    Obj2d *it;
    int i;
    switch (show) {
    case 1:
        for (i = 0; i < 23; i++) {
            it = m->items[i];
            it->color = 0;
            it->flags |= 0x10000;
        }
        it = m->items[0];
        it->w = 0x16;
        it->h = 0x16;
        it->x = 0x200000;
        it->y = ((it->h * 4) + 0x1E0) << 16;
        it->destX = it->x;
        it->destY = 0x200000;
        it->color = 0x40A0FFFF;
        it->posTime = 0x14;
        it->animFlags |= 0x02000000;
        it->flags &= 0xFFFEFFFF;
        for (i = 1; i < 8; i++) {
            it = m->items[i];
            it->w = 0x12;
            it->h = 0x12;
            it->x = 0x200000;
            it->y = ((it->h * 4) + 0x1E0) << 16;
            it->destX = it->x;
            it->destY = (i * 0x27 + 0x30) << 16;
            it->posTime = 0x14;
            it->animFlags |= 0x02000000;
            it->flags &= 0xFFFEFFFF;
            if (i == m->cursor) {
                it->color = 0xFF8020FF;
            } else {
                it->color = 0x808080FF;
            }
        }
        menuSetValues(work, 0, 1, 0);
        menuSetLabels(work, 0, 1, 0);
        break;
    case 0:
        for (i = 0; i < 8; i++) {
            it = m->items[i];
            it->destX = it->x;
            it->destY = ((it->h * 4) + 0x1E0) << 16;
            it->posTime = 0x14;
            it->animFlags |= 0x02000000;
        }
        break;
    }
    m->wait = 0x14;
    return 0;
}

s32 optionsUpdateGame(TitleWork *work, void *slide) {
    OptionMenu *p = &work->menu;
    Obj2d *q;
    s32 *v;
    s32 sel;
    if (work->menu.flags & 2) {
        p->page = 0;
        p->cursor = 1;
        optionsSwitchGame(work, 0);
        p->flags &= ~2;
        return 1;
    }
    if (p->moveWait == 0) {
        if (padAll.repeat & 0x10008) {
            p->cursor -= 1;
            if (p->cursor < 1) {
                p->cursor = 7;
            }
            menuHighlightItem(work, 0, slide);
            menuUpdateArrows(work, 0, 2, 0);
            menuSetLabels(work, 0, 1, 0);
        } else if (padAll.repeat & 0x20004) {
            p->cursor += 1;
            if (p->cursor > 7) {
                p->cursor = 1;
            }
            menuHighlightItem(work, 0, slide);
            menuUpdateArrows(work, 0, 2, 0);
            menuSetLabels(work, 0, 1, 0);
        } else if (padAll.repeat & 0x40001) {
            if (menuChangeValue(work, 0, slide, -1, 0) != 0) {
                menuUpdateArrows(work, 0, 3, 0);
            }
        } else if (padAll.repeat & 0x80002) {
            if (menuChangeValue(work, 0, slide, 1, 0) != 0) {
                menuUpdateArrows(work, 0, 4, 0);
            }
        }
    } else {
        p->moveWait -= 1;
    }
    if (padAll.pressed & 0x200) {
        sndRequest(0x300, 5, 0x7F00, 0);
        p->cursor = 7;
        menuHighlightItem(work, 0, slide);
        menuUpdateArrows(work, 0, 2, 0);
        menuSetLabels(work, 0, 1, 0);
        q = p->items[7];
        q->flags &= 0xFFFF7FFF;
        v = p->cmdPress;
        q->cmd = v;
        q->cmdStart = v;
        q->wait = 0;
        p->flags |= 2;
        p->wait = 0x18;
    } else if (padAll.pressed & 0x100) {
        sel = p->cursor;
        switch (sel) {
        case 6:
            sndRequest(0x300, 6, 0x7F00, 0);
            menuSetDefaults(1, 0);
            menuSetValues(work, 0, 1, 0);
            q = p->items[6];
            q->flags &= 0xFFFF7FFF;
            v = p->cmdFlash;
            q->cmd = v;
            q->cmdStart = v;
            q->wait = 0;
            p->wait = 6;
            break;
        case 7:
            sndRequest(0x300, 6, 0x7F00, 0);
            q = p->items[7];
            q->flags &= 0xFFFF7FFF;
            v = p->cmdPress;
            q->cmd = v;
            q->cmdStart = v;
            q->wait = 0;
            p->flags |= 2;
            p->wait = 0x18;
            break;
        }
    }
    return 1;
}

s32 optionsShowAudio(TitleWork *work, s32 show) {
    OptionMenu *m = &work->menu;
    Obj2d *it;
    int i;
    switch (show) {
    case 1:
        for (i = 0; i < 23; i++) {
            it = m->items[i];
            it->color = 0;
            it->flags |= 0x10000;
        }
        it = m->items[0];
        it->w = 0x16;
        it->h = 0x16;
        it->x = 0x200000;
        it->y = ((it->h * 4) + 0x1E0) << 16;
        it->destX = it->x;
        it->destY = 0x200000;
        it->color = 0x40A0FFFF;
        it->posTime = 0x14;
        it->animFlags |= 0x02000000;
        it->flags &= 0xFFFEFFFF;
        for (i = 1; i < 10; i++) {
            it = m->items[i];
            it->w = 0x12;
            it->h = 0x12;
            it->x = 0x200000;
            it->y = ((it->h * 4) + 0x1E0) << 16;
            it->destX = it->x;
            it->destY = (i * 0x1F + 0x30) << 16;
            it->posTime = 0x14;
            it->animFlags |= 0x02000000;
            it->flags &= 0xFFFEFFFF;
            if (i == m->cursor) {
                it->color = 0xFF8020FF;
            } else {
                it->color = 0x808080FF;
            }
        }
        menuSetValues(work, 0, 3, 0);
        menuSetLabels(work, 0, 1, 0);
        break;
    case 0:
        for (i = 0; i < 10; i++) {
            it = m->items[i];
            it->destY = ((it->h * 4) + 0x1E0) << 16;
            it->posTime = 0x14;
            it->animFlags |= 0x02000000;
        }
        break;
    }
    m->wait = 0x14;
    return 0;
}

/* release the banks loaded so far */
static inline void freeVoiceBanks(void) {
    while (menuWork.cur.bankCount != 0) {
        sndBankUnload();
        menuWork.cur.bankCount--;
    }
}

/* once the file is open, load it as a bank and close it */
static inline s32 loadVoiceBank(char *name, s32 bank, s32 group) {
    menuWork.cur.pack = packLoad(name, 0);
    if (menuWork.cur.pack >= 0) {
        menuWork.cur.bank = sndBankLoad(bank, group, 0);
        menuWork.cur.bankCount++;
        packClose(menuWork.cur.pack);
        return 1;
    }
    return 0;
}

/* load a voice bank file, then leave the loading state */
#define LOAD_VOICE_BANK(name, bank, group) \
    { \
        s32 loaded = loadVoiceBank(name, bank, group); \
        if (loaded) { \
            p->voiceState = 0xF0; \
        } \
    }

/* change the loaded voice bank to the selected one */
s32 optionsLoadVoices(TitleWork *work, s32 unused1) {
    OptionMenu *p = &work->menu;

    switch (p->voiceState) {
    case 0:
        freeVoiceBanks();
        p->voiceState = 1;
        break;
    case 1:
        switch (menuWork.cur.sfxType) {
        case 1:
            p->voiceState = 0xF0;
            break;
        case 2:
            p->voiceState = 0xF0;
            break;
        case 3:
            LOAD_VOICE_BANK("fpack/stg/0010000.fpk", 1, 4);
            break;
        case 4:
            LOAD_VOICE_BANK("fpack/stg/0020000.fpk", 2, 4);
            break;
        case 5:
            LOAD_VOICE_BANK("fpack/stg/0030000.fpk", 3, 4);
            break;
        case 6:
            LOAD_VOICE_BANK("fpack/stg/0040000.fpk", 4, 4);
            break;
        case 7:
            LOAD_VOICE_BANK("fpack/stg/0050000.fpk", 5, 4);
            break;
        case 8:
            LOAD_VOICE_BANK("fpack/stg/0060000.fpk", 6, 4);
            break;
        case 9:
            LOAD_VOICE_BANK("fpack/stg/0070000.fpk", 7, 4);
            break;
        case 10:
            LOAD_VOICE_BANK("fpack/stg/0080000.fpk", 8, 4);
            break;
        case 11:
            LOAD_VOICE_BANK("fpack/stg/0090000.fpk", 9, 4);
            break;
        case 12:
            LOAD_VOICE_BANK("fpack/stg/0090000.fpk", 9, 4);
            break;
        case 13:
            LOAD_VOICE_BANK("fpack/chr/ali3000.fpk", 1, 2);
            break;
        case 14:
            LOAD_VOICE_BANK("fpack/chr/bak3000.fpk", 2, 2);
            break;
        case 15:
            LOAD_VOICE_BANK("fpack/chr/bus3000.fpk", 3, 2);
            break;
        case 16:
            LOAD_VOICE_BANK("fpack/chr/chr3000.fpk", 4, 2);
            break;
        case 17:
            LOAD_VOICE_BANK("fpack/chr/gad3000.fpk", 6, 2);
            break;
        case 18:
            LOAD_VOICE_BANK("fpack/chr/gan3000.fpk", 7, 2);
            break;
        case 19:
            LOAD_VOICE_BANK("fpack/chr/jen3000.fpk", 8, 2);
            break;
        case 20:
            LOAD_VOICE_BANK("fpack/chr/koh3000.fpk", 9, 2);
            break;
        case 21:
            LOAD_VOICE_BANK("fpack/chr/lon3000.fpk", 10, 2);
            break;
        case 22:
            LOAD_VOICE_BANK("fpack/chr/she3000.fpk", 12, 2);
            break;
        case 23:
            LOAD_VOICE_BANK("fpack/chr/mar3000.fpk", 11, 2);
            break;
        case 24:
            LOAD_VOICE_BANK("fpack/chr/stu3000.fpk", 13, 2);
            break;
        case 25:
            LOAD_VOICE_BANK("fpack/chr/ura3000.fpk", 15, 2);
            break;
        case 26:
            LOAD_VOICE_BANK("fpack/chr/uli3000.fpk", 14, 2);
            break;
        case 27:
            LOAD_VOICE_BANK("fpack/chr/xio3000.fpk", 16, 2);
            break;
        case 28:
            LOAD_VOICE_BANK("fpack/chr/yug3000.fpk", 17, 2);
            break;
        case 0:
            menuWork.cur.bank = 0;
            p->voiceState = 0xF0;
            break;
        default:
            p->voiceState = 0xF0;
            break;
        }
        break;
    case 0xF0:
    case 0xF1:
        menuWork.cur.sfxLoaded = menuWork.cur.sfxType;
        p->voiceState = 0;
        p->flags &= ~1;
        break;
    }
    return 0;
}

s32 optionsUpdateAudio(TitleWork *work, s32 slide) {
    OptionMenu *p = &work->menu;
    s32 sel;
    if (work->menu.flags & 1) {
        optionsLoadVoices(work, slide);
        return 1;
    }
    if (p->flags & 2) {
        p->page = 0;
        p->cursor = 3;
        optionsSwitchAudio(work, 0);
        p->flags &= ~2;
        return 1;
    }
    if (p->moveWait == 0) {
        if (padAll.repeat & 0x10008) {
            do {
                p->cursor--;
                if (p->cursor < 1) p->cursor = 9;
            } while (p->cursor == 5);
            menuHighlightItem(work, 0, (void *) slide);
            menuUpdateArrows(work, 0, 2, 0);
            menuSetLabels(work, 0, 1, 0);
            if (p->cursor == 7) {
                if (menuWork.cur.sfxType != menuWork.cur.sfxLoaded) {
                    p->voiceState = 0;
                    p->flags |= 1;
                }
                return 1;
            }
            if (p->cursor == 4) {
                p->items[5]->color = 0xFF8020FF;
            }
        } else if (padAll.repeat & 0x20004) {
            do {
                p->cursor++;
                if (p->cursor > 9) p->cursor = 1;
            } while (p->cursor == 5);
            menuHighlightItem(work, 0, (void *) slide);
            menuUpdateArrows(work, 0, 2, 0);
            menuSetLabels(work, 0, 1, 0);
            if (p->cursor == 7) {
                if (menuWork.cur.sfxType != menuWork.cur.sfxLoaded) {
                    p->voiceState = 0;
                    p->flags |= 1;
                }
                return 1;
            }
            if (p->cursor == 4) {
                p->items[5]->color = 0xFF8020FF;
            }
        } else if (padAll.repeat & 0x40001) {
            if (menuChangeValue(work, 0, (void *)slide, -1, 0) != 0) {
                menuUpdateArrows(work, 0, 3, 0);
            }
        } else if (padAll.repeat & 0x80002) {
            if (menuChangeValue(work, 0, (void *)slide, 1, 0) != 0) {
                menuUpdateArrows(work, 0, 4, 0);
            }
        }
    } else {
        p->moveWait--;
    }
    if (padAll.pressed & 0x200) {
        Obj2d *q;
        sndRequest(0x303, -1, 0x7F00, 0);
        sndRequest(0x300, 5, 0x7F00, 0);
        p->cursor = 9;
        menuHighlightItem(work, 0, (void *) slide);
        menuUpdateArrows(work, 0, 2, 0);
        menuSetLabels(work, 0, 1, 0);
        q = p->items[9];
        q->flags &= 0xFFFF7FFF;
        q->cmdStart = q->cmd = p->cmdPress;
        q->wait = 0;
        p->flags |= 2;
        p->wait = 0x18;
    } else if (padAll.pressed & 0x100) {
        sel = p->cursor;
        switch (sel) {
        case 8: {
            Obj2d *q;
            bgmStop();
            sndRequest(0x303, -1, 0x7F00, 0);
            sndRequest(0x300, 6, 0x7F00, 0);
            menuSetDefaults(3, 0);
            menuSetValues(work, 0, 3, 0);
            q = p->items[8];
            q->flags &= 0xFFFF7FFF;
            q->cmdStart = q->cmd = p->cmdFlash;
            q->wait = 0;
            p->wait = 6;
            break;
        }
        case 9: {
            Obj2d *q;
            sndRequest(0x300, 6, 0x7F00, 0);
            while (menuWork.cur.bankCount != 0) {
                sndBankUnload();
                menuWork.cur.bankCount--;
            }
            q = p->items[9];
            q->flags &= 0xFFFF7FFF;
            q->cmdStart = q->cmd = p->cmdPress;
            q->wait = 0;
            p->flags |= 2;
            p->wait = 0x18;
            break;
        }
        }
    } else if (padAll.pressed & 0x400) {
        sel = p->cursor;
        switch (sel) {
        case 4: {
            Obj2d *q;
            bgmStop();
            sndRequest(0x203, menuCharOrder[menuWork.cur.bgmNo], 0, 0);
            sndRequest(0x200, menuCharOrder[menuWork.cur.bgmNo], 0, 0);
            q = p->items[4];
            q->flags &= 0xFFFF7FFF;
            q->cmdStart = q->cmd = p->cmdFlash;
            q->wait = 0;
            p->wait = 6;
            break;
        }
        case 7: {
            Obj2d *q;
            sndRequest(0x303, -1, 0x7F00, 0);
            sndRequest(0x300, menuVoices[menuWork.cur.sfxType][menuWork.cur.sfxNo], 0x7F00, 0);
            q = p->items[7];
            q->flags &= 0xFFFF7FFF;
            q->cmdStart = q->cmd = p->cmdFlash;
            q->wait = 0;
            p->wait = 6;
            break;
        }
        }
    } else if (padAll.pressed & 0x800) {
        sel = p->cursor;
        switch (sel) {
        case 8:
            break;
        case 4:
            bgmStop();
            break;
        case 7:
            sndRequest(0x303, -1, 0x7F00, 0);
            break;
        }
    }
    return 1;
}

/* the statistics' lines of text: overwritten with the numbers */
static char *statsLines[23] = {
    " \\  ------------------                     ", " ||  ------------------                     ",
    " 1st ------------------                     ", " 2nd ------------------                     ",
    " 3rd ------------------                     ", " 4th ------------------                     ",
    " 5th ------------------                     ", " 6th ------------------                     ",
    " 7th ------------------                     ", " 8th ------------------                     ",
    " 9th ------------------                     ", " 10th -----------------                     ",
    " 11th -----------------                     ", " 12th -----------------                     ",
    " 13th -----------------                     ", " 14th -----------------                     ",
    " 15th -----------------                     ", " 16th -----------------                     ",
    " 17th -----------------                     ", " 18th -----------------                     ",
    " 19th -----------------                     ", " 20th -----------------                     ",
    " 21th -----------------                     ",
};
static char *statsRanks[10] = { "1st", "2nd", "3rd", "4th", "5th", "6th", "7th", "8th", "9th", "10th" };
/* GUESS: the names of an older order of the characters, not used */
char *statsChrNamesOld[18] = {
    "COMMON", "ALICE", "BAKURYU", "BUSUZIMA", "CRONOS", "FANG", "GADO", "GANESHA", "JENNY", "KOHRYU", "LONG",
    "MARVEL", "SHENLONG", "STUN", "URANUS", "URIKO", "XION", "YUGO",
};
static char *statsChrNames[18] = {
    "SHELL", "ALICE", "BAKURYU", "BUSUZIMA", "CRONOS", "FANG", "GADO", "GANESHA", "JENNY", "KOHRYU", "LONG",
    "SHENLONG", "SHINA", "STUN", "URANUS", "URIKO", "XION", "YUGO",
};
static char statsCells[18][18][8] = { 0 };

/* place a row of items, starting at slot *sel; hidden slots don't use up a column */
static inline void placeRow(Obj2d **items, s32 *sel) {
    s32 k;
    const u8 *show;
    const s32 *alpha;
    const s32 *pos;
    Obj2d *o;
    pos = matrixColX;
    alpha = matrixColAlpha;
    show = matrixColShow;
    for (k = 0; k < 18; k++, (*sel)++) {
        if (*sel >= 18) {
            *sel = 0;
        }
        if (*sel == 0 || SLOT_HIDDEN(*sel, UNLOCKS)) continue;
        o = items[*sel];
        o->destX = *pos;
        o->destY = o->y;
        o->destColor = (o->color & ~0xFF) + *alpha;
        o->posTime = o->colorTime = 4;
        o->animFlags |= 6;
        if (*show != 0) {
            o->flags &= ~0x10000;
        } else {
            o->flags |= 0x10000;
        }
        pos++;
        alpha++;
        show++;
    }
}

/* put the character icons above the columns, starting at slot *sel */
static inline void placeIcons(Obj2d **items, s32 *sel) {
    Obj2d *o;
    s32 k;
    const u8 *show;
    const s32 *alpha;
    const s32 *pos;
    pos = matrixColX;
    alpha = matrixColAlpha;
    show = matrixColShow;
    for (k = 0; k < 18; k++, (*sel)++) {
        if (*sel >= 18) {
            *sel = 0;
        }
        if (*sel == 0 || SLOT_HIDDEN(*sel, UNLOCKS)) continue;
        o = items[*sel];
        o->image = matrixIconFrames[*sel];
        o->x = *pos;
        o->destX = o->x;
        o->y = 0x700000;
        o->color = *alpha - 0x100;
        if (*show != 0) {
            o->flags &= ~0x10000;
        } else {
            o->flags |= 0x10000;
        }
        pos++;
        alpha++;
        show++;
    }
}

/* one line of the win count ranking: rank, name, character, wins */
static inline void formatRankWins(char **line, char **rank, RankEntry *e) {
    if (e->wins > 1) {
        sprintf(*line, "%4s  %3s  %8s    %3d WINS", *rank, e->name, chrNames[e->chr], e->wins);
    } else {
        sprintf(*line, "%4s  %3s  %8s    %3d WIN", *rank, e->name, chrNames[e->chr], e->wins);
    }
}

/* let an item slide in from below the screen to its position */
#define SLIDE_IN(o) do { (o)->destY = (o)->y; (o)->y = ((o)->h * 4 + 0x1E0) << 16; (o)->posTime = 0x14; (o)->animFlags |= 0x02000000; } while (0)

/* fill in and show row i of a ranking: its text and the character's icon */
static inline void showRankRow(OptionMenu *b, int i, int chr, s32 slide) {
    Obj2d *o;
    o = b->items[i + 4];
    o->w = 0x10;
    o->h = 0x10;
    o->x = 0x400000;
    o->destX = o->x;
    o->y = (i * 0x20 + 0x77) << 16;
    o->color = -1;
    o->text = statsLines[i];
    o->flags &= ~0x10000;
    if (slide == 1) {
        SLIDE_IN(o);
    }
    o = b->rowIcons[i];
    o->image = rankIconFrames[chr];
    o->x = 0x1800000;
    o->y = (i * 0x20 + 0x6F) << 16;
    o->color = -1;
    o->flags &= ~0x10000;
    if (slide == 1) {
        o->destX = o->x;
        SLIDE_IN(o);
    }
}

s32 statsShowMatrix(TitleWork *work, s32 slot, s32 unused2) {
    CharRecord rec[18];
    OptionMenu *b = &work->menu;
    Obj2d *o;
    int i;
    int row;
    s32 first, sel;
    int wins, losses, total, div, w, l;
    const s32 *pos;
    const s32 *alpha;
    int games;
    const u8 *show;
    int k;
    u32 flags;

    for (i = 0; i < 18; i++) {
        memcpy(&rec[i], &saveData.entries[i], sizeof(CharRecord));
    }
    swapRecords(rec, 11, 12);
    swapRecords(rec, 14, 15);
    sprintf(statsLines[0], "  NAME   TOTAL");
    first = slot;
    o = b->items[4];
    o->w = 0x10;
    o->h = 0x10;
    o->x = 0x100000;
    o->destX = o->x;
    o->y = ROW_Y(0);
    o->color = 0x40FF40FF;
    o->text = statsLines[0];
    o->flags &= ~0x10000;
    flags = UNLOCKS;
    do {
        first--;
        if (first < 0) {
            first = 17;
        }
    } while (first <= 0 || SLOT_HIDDEN(first, flags));
    for (i = 1, row = 1; i < 18; i++) {
        if (SLOT_HIDDEN(i, UNLOCKS)) continue;
        sel = first;
        total = 0;
        pos = matrixColX;
        alpha = matrixColAlpha;
        show = matrixColShow;
        for (k = 0; k < 18; k++, sel++) {
            if (sel >= 18) {
                sel = 0;
            }
            if (sel == 0 || SLOT_HIDDEN(sel, UNLOCKS)) continue;
            wins = rec[i].winsAgainst[sel];
            losses = rec[sel].winsAgainst[i];
            if (sel == i) {
                wins = 0;
                losses = 0;
            }
            div = (games = wins + losses) == 0 ? 1 : games;
            w = wins * 1000 / div / 100;
            l = losses * 1000 / div / 100;
            if (w + l != 10 && w < l) {
                w++;
            }
            if (sel != i) {
                total += w;
            }
            if (sel == i) {
                sprintf(statsCells[i][sel], "-- ");
            } else {
                sprintf(statsCells[i][sel], "%2d ", w);
            }
            o = b->matrix[i][sel];
            o->x = *pos;
            o->destX = o->x;
            o->y = ROW_Y(row);
            if (games != 0) {
                o->color = -1;
            } else {
                o->color = 0x808080FF;
            }
            o->color = (o->color & ~0xFF) + *alpha;
            o->text = statsCells[i][sel];
            if (*show != 0) {
                o->flags &= ~0x10000;
            } else {
                o->flags |= 0x10000;
            }
            pos++;
            alpha++;
            show++;
        }
        sprintf(statsLines[i], "%8s  %3d", statsChrNames[i], total);
        o = b->items[i + 4];
        o->w = 0x10;
        o->h = 0x10;
        o->x = 0x100000;
        o->destX = o->x;
        o->y = ROW_Y(row);
        o->text = statsLines[i];
        if (i == slot) {
            o->color = 0xFF8020FF;
        } else {
            o->color = -1;
        }
        o->flags &= ~0x10000;
        row++;
    }
    sel = first;
    placeIcons(b->rowIcons, &sel);
    return 0;
}

s32 statsMoveMatrix(TitleWork *work, s32 slot, void *unused2) {
    OptionMenu *b = &work->menu;
    Obj2d *o;
    u32 flags;
    s32 i;
    s32 sel;
    s32 first;
    for (i = 1; i < 18; i++) {
        if (SLOT_HIDDEN(i, UNLOCKS)) continue;
        o = b->items[i + 4];
        if (i == slot) {
            o->color = 0xFF8020FF;
        } else {
            o->color = -1;
        }
    }
    first = slot;
    flags = UNLOCKS;
    do {
        first = prevSlot(first);
    } while (first <= 0 || SLOT_HIDDEN(first, flags));
    for (i = 1; i < 18; i++) {
        if (SLOT_HIDDEN(i, UNLOCKS)) continue;
        sel = first;
        placeRow(b->matrix[i], &sel);
    }
    sel = first;
    placeRow(b->rowIcons, &sel);
    return 0;
}

s32 statsShowOverall(TitleWork *work, s32 unused1) {
    CharRecord rec[18];
    int order[18];
    OptionMenu *b = &work->menu;
    Obj2d *o;
    CharRecord *p;
    int i, j, k;
    int row;
    int n, tmp, total, use, win, ko, div, wins;

    for (i = 0; i < 18; i++) {
        memcpy(&rec[i], &saveData.entries[i], sizeof(CharRecord));
    }
    swapRecords(rec, 11, 12);
    swapRecords(rec, 14, 15);
    for (i = 0; i < 18; i++) {
        order[i] = i;
    }
    for (i = 1; i < 17; i++) {
        for (j = 1; j < 17; j++) {
            if (rec[order[j + 1]].uses > rec[order[j]].uses) {
                tmp = order[j + 1];
                order[j + 1] = order[j];
                order[j] = tmp;
            }
        }
    }
    total = 0;
    for (i = 1; i < 18; i++) {
        total += rec[i].uses;
    }
    if (total == 0) total = 1;
    row = 0;
    sprintf(statsLines[0], "  NAME     PLAY  VS COM   VS HUMAN");
    sprintf(statsLines[1], "           RATE  WIN RATE WIN RATE");
    o = b->items[4];
    o->w = 0x10;
    o->h = 0x10;
    o->x = 0x200000;
    o->destX = o->x;
    o->y = ROW_Y(row);
    o->color = 0x40FF40FF;
    o->text = statsLines[0];
    o->flags &= ~0x10000;
    row++;
    o = b->items[5];
    o->w = 0x10;
    o->h = 0x10;
    o->x = 0x200000;
    o->destX = o->x;
    o->y = ROW_Y(row);
    o->color = 0x40FF40FF;
    o->text = statsLines[1];
    o->flags &= ~0x10000;
    row++;
    for (k = 0, i = 1; i < 18; i++, k++) {
        n = order[i];
        if (SLOT_HIDDEN(n, UNLOCKS)) continue;
        p = &rec[n];
        use = p->uses * 1000 / total;
        div = p->comFights;
        if (div == 0) div = 1;
        wins = p->comWins;
        win = wins * 1000 / div;
        div = p->humanFights;
        if (div == 0) div = 1;
        wins = p->humanWins;
        ko = wins * 1000 / div;
        sprintf(statsLines[i + 2], "%8s  %3d.%1d%%", statsChrNames[n], use / 10, use % 10);
        o = b->items[k + 6];
        o->w = 0x10;
        o->h = 0x10;
        o->x = 0x200000;
        o->destX = o->x;
        o->y = ROW_Y(row);
        if (p->uses == 0) {
            o->color = 0x808080FF;
        } else {
            o->color = -1;
        }
        o->text = statsLines[i + 2];
        o->flags &= ~0x10000;
        sprintf(statsCells[k][0], "%3d.%1d%%", win / 10, win % 10);
        o = b->matrix[k][0];
        o->x = 0x1400000;
        o->destX = o->x;
        o->y = ROW_Y(row);
        if (win / 10 + win % 10 == 0) {
            o->color = 0x808080FF;
        } else {
            o->color = -1;
        }
        o->text = statsCells[k][0];
        o->flags &= ~0x10000;
        sprintf(statsCells[k][1], "%3d.%1d%%", ko / 10, ko % 10);
        o = b->matrix[k][1];
        o->x = 0x1D00000;
        o->destX = o->x;
        o->y = ROW_Y(row);
        if (ko / 10 + ko % 10 == 0) {
            o->color = 0x808080FF;
        } else {
            o->color = -1;
        }
        o->text = statsCells[k][1];
        o->flags &= ~0x10000;
        row++;
    }
    return 0;
}

s32 statsShowVersus(TitleWork *work, s32 slot, s32 unused2) {
    CharRecord rec[18];
    OptionMenu *b = &work->menu;
    Obj2d *o;
    int i;
    int row;
    int wins, losses, rate, q, r, total;
    f32 w;

    for (i = 0; i < 18; i++) {
        memcpy(&rec[i], &saveData.entries[i], sizeof(CharRecord));
    }
    swapRecords(rec, 11, 12);
    swapRecords(rec, 14, 15);
    sprintf(statsLines[0], " NAME                 RATE  WIN:LOSE");
    o = b->items[4];
    o->w = 0x10;
    o->h = 0x10;
    o->x = 0x200000;
    o->destX = o->x;
    o->y = ROW_Y(0);
    o->color = 0x40FF40FF;
    o->text = statsLines[0];
    o->flags &= ~0x10000;
    for (i = 1, row = 1; i < 18; i++) {
        if (SLOT_HIDDEN(i, UNLOCKS)) continue;
        wins = rec[slot].winsAgainst[i];
        losses = rec[i].winsAgainst[slot];
        rate = wins * 1000 / (wins + losses == 0 ? 1 : wins + losses);
        q = rate / 10;
        r = rate % 10;
        w = rate / 1000.0f;
        total = wins + losses;
        if (wins > 9999) wins = 9999;
        if (losses > 9999) losses = 9999;
        sprintf(statsLines[i], "%8s             %3d.%1d%% %4d:%4d", statsChrNames[i], q, r, wins, losses);
        o = b->items[i + 4];
        o->w = 0x10;
        o->h = 0x10;
        o->x = 0x100000;
        o->destX = o->x;
        o->y = rowY(row, 0x87);
        if (i == slot) {
            o->color = 0xFF8020FF;
        } else if (total == 0) {
            o->color = 0x808080FF;
        } else {
            o->color = -1;
        }
        o->text = statsLines[i];
        o->flags &= ~0x10000;
        o = b->columnIcons[i];
        o->x = 0x900000;
        o->y = rowY(row, 0x89);
        o->destW = (r > 4 ? q + 1 : q) * 2;
        o->destH = o->h;
        o->destUv[0] = 0.0f;
        o->destUv[1] = 0.0f;
        o->destUv[2] = w;
        o->destUv[3] = 0.0f;
        o->destUv[4] = w;
        o->destUv[5] = 1.0f;
        o->destUv[6] = 0.0f;
        o->destUv[7] = 1.0f;
        o->color = -1;
        o->sizeTime = 4;
        o->uvTime = 4;
        o->animFlags |= 0x60;
        o->flags &= ~0x10000;
        row++;
    }
    return 0;
}

s32 statsShowPage(TitleWork *work, s32 slide) {
    OptionMenu *b = &work->menu;
    int i, j;
    RankEntry *e;
    RankEntry *p;
    int time, min, sec, frac;

    for (i = 4; i < 23; i++) {
        b->items[i]->flags |= 0x10000;
    }
    for (i = 0; i < 18; i++) {
        b->columnIcons[i]->flags |= 0x10000;
    }
    for (i = 0; i < 18; i++) {
        for (j = 0; j < 18; j++) {
            b->matrix[i][j]->flags |= 0x10000;
        }
    }
    for (i = 0; i < 18; i++) {
        b->rowIcons[i]->flags |= 0x10000;
    }
    switch (menuWork.cur.statsPage) {
    case 0:
        e = rankingGetEntry(0, 0);
        for (i = 0; i < 10; i++) {
            p = &e[i];
            time = p->time;
            frac = time % 60 * 100 / 60;
            time /= 60;
            sec = time % 60;
            time /= 60;
            min = time;
            if (time > 99) {
                min = frac = 99;
                sec = 59;
            }
            sprintf(statsLines[i], "%4s  %3s  %8s    %02d'%02d\"%02d", statsRanks[i], p->name, chrNames[p->chr], min, sec, frac);
            showRankRow(b, i, p->chr, 0);
        }
        break;
    case 1:
        e = rankingGetEntry(0, 3);
        for (i = 0; i < 10; i++) {
            p = &e[i];
            time = p->time;
            frac = time % 60 * 100 / 60;
            time /= 60;
            sec = time % 60;
            time /= 60;
            min = time;
            if (time > 99) {
                min = frac = 99;
                sec = 59;
            }
            sprintf(statsLines[i], "%4s  %3s  %8s    %02d'%02d\"%02d", statsRanks[i], p->name, chrNames[p->chr], min, sec, frac);
            showRankRow(b, i, p->chr, slide);
        }
        break;
    case 2:
        e = rankingGetEntry(0, 2);
        for (i = 0; i < 10; i++) {
            p = &e[i];
            formatRankWins(&statsLines[i], &statsRanks[i], p);
            showRankRow(b, i, p->chr, 0);
        }
        break;
    case 3:
        statsShowOverall(work, slide);
        break;
    case 4:
        statsShowVersus(work, menuWork.cur.statsChr, slide);
        break;
    case 5:
        statsShowMatrix(work, menuWork.cur.statsChr, slide);
        break;
    }
    return 0;
}

s32 optionsShowStats(TitleWork *work, s32 show) {
    OptionMenu *b = &work->menu;
    Obj2d *o;
    int i;
    int j;
    switch (show) {
    case 1:
        for (i = 0; i < 23; i++) {
            o = b->items[i];
            o->color = 0;
            o->flags |= 0x10000;
        }
        o = b->items[0];
        o->w = 0x16;
        o->h = 0x16;
        o->x = 0x200000;
        o->y = ((o->h * 4) + 0x1E0) << 16;
        o->destX = o->x;
        o->destY = 0x200000;
        o->color = 0x40A0FFFF;
        o->posTime = 0x14;
        o->animFlags |= 0x02000000;
        o->flags &= ~0x10000;
        for (i = 1; i < 4; i++) {
            o = b->items[i];
            o->w = 0x12;
            o->h = 0x12;
            o->x = 0x200000;
            o->y = ((o->h * 4) + 0x1E0) << 16;
            o->destX = o->x;
            o->destY = (i * 0x12 + 0x30) << 16;
            o->posTime = 0x14;
            o->animFlags |= 0x02000000;
            if (i == 2) o->flags |= 0x10000;
            else o->flags &= ~0x10000;
            if (i == b->cursor) o->color = 0xFF8020FF;
            else o->color = 0x808080FF;
        }
        for (i = 0; i < 18; i++) {
            o = b->columnIcons[i];
            o->destX = o->x;
            o->w = 0;
            o->flags |= 0x10000;
        }
        o = b->shade;
        o->destColor = 0;
        o->colorTime = 0x14;
        o->animFlags |= 4;
        menuSetValues(work, 0, 4, 0);
        statsShowPage(work, 1);
        break;
    case 0:
        for (i = 0; i < 23; i++) {
            o = b->items[i];
            o->destX = o->x;
            o->destY = ((o->h * 4) + 0x1E0) << 16;
            o->posTime = 0x14;
            o->animFlags |= 0x02000000;
        }
        for (i = 0; i < 18; i++) {
            o = b->columnIcons[i];
            o->destX = o->x;
            o->destY = ((o->h * 4) + 0x1E0) << 16;
            o->posTime = 0x14;
            o->animFlags |= 0x02000000;
        }
        for (i = 0; i < 18; i++) {
            for (j = 0; j < 18; j++) {
                o = b->matrix[i][j];
                o->destX = o->x;
                o->destY = ((o->h * 4) + 0x1E0) << 16;
                o->posTime = 0x14;
                o->animFlags |= 0x02000000;
            }
        }
        for (i = 0; i < 18; i++) {
            o = b->rowIcons[i];
            o->destX = o->x;
            o->destY = ((o->h * 4) + 0x1E0) << 16;
            o->posTime = 0x14;
            o->animFlags |= 0x02000000;
        }
        o = b->shade;
        o->destColor = 0x80;
        o->colorTime = 0x14;
        o->animFlags |= 4;
        break;
    }
    b->wait = 0x14;
    return 0;
}

s32 optionsUpdateStats(TitleWork *work, void *slide) {
    OptionMenu *p = &work->menu;
    Obj2d *q;
    s32 *v;
    s32 sel;
    if (work->menu.flags & 2) {
        p->page = 0;
        p->cursor = 4;
        optionsSwitchStats(work, 0);
        p->flags &= ~2;
        return 1;
    }
    if (p->moveWait == 0) {
        if (padAll.repeat & 0x10008) {
            do {
                p->cursor -= 1;
                if (p->cursor < 1) {
                    p->cursor = 3;
                }
            } while (p->cursor == 2 && menuWork.cur.statsPage < 4);
            menuHighlightItem(work, 0, slide);
            menuUpdateArrows(work, 0, 2, 0);
        } else if (padAll.repeat & 0x20004) {
            do {
                p->cursor += 1;
                if (p->cursor > 3) {
                    p->cursor = 1;
                }
            } while (p->cursor == 2 && menuWork.cur.statsPage < 4);
            menuHighlightItem(work, 0, slide);
            menuUpdateArrows(work, 0, 2, 0);
        } else if (padAll.repeat & 0x40001) {
            if (menuChangeValue(work, 0, slide, -1, 0) != 0) {
                menuUpdateArrows(work, 0, 3, 0);
            }
        } else if (padAll.repeat & 0x80002) {
            if (menuChangeValue(work, 0, slide, 1, 0) != 0) {
                menuUpdateArrows(work, 0, 4, 0);
            }
        }
    } else {
        p->moveWait -= 1;
    }
    if (padAll.pressed & 0x200) {
        sndRequest(0x300, 5, 0x7F00, 0);
        p->cursor = 3;
        menuHighlightItem(work, 0, slide);
        menuUpdateArrows(work, 0, 2, 0);
        q = p->items[3];
        q->flags &= 0xFFFF7FFF;
        v = p->cmdPress;
        q->cmd = v;
        q->cmdStart = v;
        q->wait = 0;
        p->flags |= 2;
        p->wait = 0x18;
    } else if (padAll.pressed & 0x100) {
        sel = p->cursor;
        switch (sel) {
        case 3:
            sndRequest(0x300, 6, 0x7F00, 0);
            q = p->items[3];
            q->flags &= 0xFFFF7FFF;
            v = p->cmdPress;
            q->cmd = v;
            q->cmdStart = v;
            q->wait = 0;
            p->flags |= 2;
            p->wait = 0x18;
            break;
        }
    }
    return 1;
}

s32 optionsShowCard(TitleWork *work, s32 show) {
    OptionMenu *m = &work->menu;
    Obj2d *it;
    int i;
    switch (show) {
    case 1:
        for (i = 0; i < 23; i++) {
            it = m->items[i];
            it->color = 0;
            it->flags |= 0x10000;
        }
        it = m->items[0];
        it->w = 0x16;
        it->h = 0x16;
        it->x = 0x200000;
        it->y = ((it->h * 4) + 0x1E0) << 16;
        it->destX = it->x;
        it->destY = 0x200000;
        it->color = 0x40A0FFFF;
        it->posTime = 0x14;
        it->animFlags |= 0x02000000;
        it->flags &= 0xFFFEFFFF;
        for (i = 1; i < 5; i++) {
            it = m->items[i];
            it->w = 0x12;
            it->h = 0x12;
            it->x = 0x200000;
            it->y = ((it->h * 4) + 0x1E0) << 16;
            it->destX = it->x;
            it->destY = (i * 0x3E + 0x30) << 16;
            it->posTime = 0x14;
            it->animFlags |= 0x02000000;
            it->flags &= 0xFFFEFFFF;
            if (i == m->cursor) {
                it->color = 0xFF8020FF;
            } else {
                it->color = 0x808080FF;
            }
        }
        menuSetValues(work, 0, 5, 0);
        menuSetLabels(work, 0, 1, 0);
        bgmStop();
        break;
    case 0:
        for (i = 0; i < 5; i++) {
            it = m->items[i];
            it->destX = it->x;
            it->destY = ((it->h * 4) + 0x1E0) << 16;
            it->posTime = 0x14;
            it->animFlags |= 0x02000000;
        }
        sndRequest(0x203, 0xA, 0, 0);
        sndRequest(0x200, 0xA, 0, 0);
        break;
    }
    m->wait = 0x14;
    return 0;
}

/* Fade a menu item to a colour over the given number of frames. */
static inline void fadeItemColor(Obj2d *item, s32 color, s32 frames) {
    item->destColor = color;
    item->colorTime = frames;
    item->animFlags |= 4;
}

/* Fade a row of four menu items to a colour. */
static inline void fadeItemRow(Obj2d **items, s32 color) {
    s32 i;
    for (i = 0; i < 4; i++) {
        fadeItemColor(items[i], color, 0x14);
    }
}

/* Give a menu item a new command list. */
static inline void restartItem(Obj2d *item, s32 *cmd) {
    item->cmd = cmd;
    item->cmdStart = cmd;
    item->wait = 0;
}

/* Restart the exit item's animation and start closing the menu. */
static inline void closeMenu(OptionMenu *menu) {
    Obj2d *item = menu->items[4];
    item->flags &= ~0x8000;
    restartItem(item, menu->cmdPress);
    menu->flags |= 2;
    menu->wait = 0x18;
}


/* Read the current options into the menu tables and keep a copy to detect changes. */
static inline void loadOptions(void) {
    menuLoadPage(1);
    menuLoadPage(2);
    menuLoadPage(3);
    menuLoadPage(4);
    menuLoadPage(5);
    memcpy(&menuWork.saved, &menuWork.cur, 0x2C);
    memcpy(menuWork.saved.buttons[0], menuWork.cur.buttons[0], sizeof(menuWork.cur.buttons[0]));
    memcpy(menuWork.saved.buttons[1], menuWork.cur.buttons[1], sizeof(menuWork.cur.buttons[1]));
    memcpy(menuWork.saved.buttons[2], menuWork.cur.buttons[2], sizeof(menuWork.cur.buttons[2]));
    memcpy(menuWork.saved.buttons[3], menuWork.cur.buttons[3], sizeof(menuWork.cur.buttons[3]));
}

s32 optionsUpdateCard(TitleWork *work, void *slide) {
    OptionMenu *p = &work->menu;
    if (mcFlagsTest(2) != 0) {
        return 1;
    }
    if (mcFlagsTest(4) != 0) {
        menuLoadPage(5);
        menuSetValues(work, 0, 5, 0);
        mcFlagsAnd(-5);
    }
    if (p->flags & 2) {
        p->page = 0;
        p->cursor = 5;
        optionsSwitchCard(work, 0);
        p->flags &= ~2;
        return 1;
    }
    if (p->moveWait == 0) {
        if (padAll.repeat & 0x10008) {
            p->cursor -= 1;
            if (p->cursor < 1) {
                p->cursor = 4;
            }
            menuHighlightItem(work, 0, slide);
            menuUpdateArrows(work, 0, 2, 0);
            menuSetLabels(work, 0, 1, 0);
        } else if (padAll.repeat & 0x20004) {
            p->cursor += 1;
            if (p->cursor > 4) {
                p->cursor = 1;
            }
            menuHighlightItem(work, 0, slide);
            menuUpdateArrows(work, 0, 2, 0);
            menuSetLabels(work, 0, 1, 0);
        } else if (padAll.repeat & 0x40001) {
            if (menuChangeValue(work, 0, slide, 1, 0) != 0) {
                menuUpdateArrows(work, 0, 3, 0);
            }
        } else if (padAll.repeat & 0x80002) {
            if (menuChangeValue(work, 0, slide, 1, 0) != 0) {
                menuUpdateArrows(work, 0, 4, 0);
            }
        }
    } else {
        p->moveWait -= 1;
    }
    if (padAll.pressed & 0x200) {
        sndRequest(0x300, 5, 0x7F00, 0);
        p->cursor = 4;
        menuHighlightItem(work, 0, slide);
        menuUpdateArrows(work, 0, 2, 0);
        menuSetLabels(work, 0, 1, 0);
        closeMenu(p);
    } else if (padAll.pressed & 0x100) {
        switch (p->cursor) {
        case 3:
            if (menuIsChanged() != 0) {
                menuStorePage(5);
                saveData.dirty = 1;
            }
            mcStartSave(0);
            loadOptions();
            break;
        case 2:
            menuStorePage(5);
            mcStartLoad(0);
            break;
        case 4:
            sndRequest(0x300, 6, 0x7F00, 0);
            closeMenu(p);
            break;
        }
    }
    return 1;
}

s32 titleDrawHelp(s32 unused0, s32 unused1) {
    if (movieGetState() == 0) {
        spriteBegin(0x69, 5);
        spriteCurSetTex(0xB, 0, 0);
        spriteCurSetPos(0x80, 0x1AC);
        spriteCurSetSize(0x80, 0x10);
        spriteCurClear();
        spriteBegin(0x69, 5);
        spriteCurSetTex(0xC, 0, 0);
        spriteCurSetPos(0x168, 0x1AC);
        spriteCurSetSize(0x98, 0x10);
        spriteCurClear();
    }
    return 0;
}

s32 titleEnd(s32 unused0, s32 unused1) {
    sysWork.result = -1;
    return 0;
}

s32 titleStartLogo(TitleWork *work, s32 unused1) {
    work->wait = 0x78;
    sysWork.msgArgs[0] = 0;
    taskSendAll(0x100000);
    return 0;
}

s32 titleSkipLogo(TitleWork *work, s32 unused1) {
    int i;
    int j;
    Obj2d *o;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 4; j++) {
            o = work->back[i][j];
            o->color = (o->color & ~0xFF) + 0xFF;
            o->animFlags &= ~4;
            if (o->rotZ == 0.0f) o->wait = 0;
        }
    }
    for (i = 0; i < 2; i++) {
        o = work->unk4C[i];
        o->color = (o->color & ~0xFF) + 0xFF;
        o->scale = 3.0f;
        o->animFlags &= ~0x14;
        if (o->rotZ == 0.0f) o->wait = 0;
    }
    o = work->unk54;
    o->color = (o->color & ~0xFF) + 0xFF;
    o->wait = 0;
    o->animFlags &= ~4;
    o->flags |= 0x8000;
    o = work->unk58;
    o->color = (o->color & ~0xFF) + 0xFF;
    o->wait = 0;
    o->animFlags &= ~4;
    work->wait = 0;
    sysWork.msgArgs[0] = 1;
    taskSendAll(0x100000);
    return 0;
}

/* Option menu rows from top to bottom, 11 entries each. */
#define TEXT_ALPHA(i) menuTextAlpha[i]
#define ROW_H(i) menuRowHeight[i]
#define TEXT_Y(i) menuTextY[i]
#define BAR_Y(i) menuBarY[i]
#define BAR_ALPHA(i) menuBarAlpha[i]

/* GUESS: an unused function stood here, which the linker dropped: the five arrays lie in the order in which it
   uses them, not in that of titleInitRing. Drops one row: everything below the middle moves up. */
static void removeMenuRow(void) {
    int i;

    for (i = 5; i < 10; i++) {
        TEXT_ALPHA(i) = TEXT_ALPHA(i + 1);
        ROW_H(i) = ROW_H(i + 1);
        TEXT_Y(i) = TEXT_Y(i + 1);
        BAR_Y(i) = BAR_Y(i + 1);
        BAR_ALPHA(i) = TEXT_ALPHA(i + 1);
    }
    titleMenuCount--;
}

s32 titleInitRing(TitleWork *work, s32 unused1) {
    int i;

    TEXT_ALPHA(0) = 0xFF;
    TEXT_ALPHA(1) = 0x80;
    TEXT_ALPHA(2) = 0x40;
    TEXT_ALPHA(3) = 0;
    TEXT_ALPHA(4) = 0;
    TEXT_ALPHA(5) = 0;
    TEXT_ALPHA(6) = 0;
    TEXT_ALPHA(7) = 0;
    TEXT_ALPHA(8) = 0;
    TEXT_ALPHA(9) = 0x40;
    TEXT_ALPHA(10) = 0x80;
    BAR_ALPHA(0) = 0xFF;
    BAR_ALPHA(1) = 0x80;
    BAR_ALPHA(2) = 0x40;
    BAR_ALPHA(3) = 0;
    BAR_ALPHA(4) = 0;
    BAR_ALPHA(5) = 0;
    BAR_ALPHA(6) = 0;
    BAR_ALPHA(7) = 0;
    BAR_ALPHA(8) = 0;
    BAR_ALPHA(9) = 0x40;
    BAR_ALPHA(10) = 0x80;
    ROW_H(0) = 20;
    ROW_H(1) = 15;
    ROW_H(2) = 7;
    ROW_H(3) = 7;
    ROW_H(4) = 7;
    ROW_H(5) = 7;
    ROW_H(6) = 7;
    ROW_H(7) = 7;
    ROW_H(8) = 7;
    ROW_H(9) = 7;
    ROW_H(10) = 15;
    TEXT_Y(0) = 330 << 16;
    TEXT_Y(1) = 352 << 16;
    TEXT_Y(2) = 369 << 16;
    TEXT_Y(3) = 378 << 16;
    TEXT_Y(4) = 330 << 16;
    TEXT_Y(5) = 330 << 16;
    TEXT_Y(6) = 330 << 16;
    TEXT_Y(7) = 330 << 16;
    TEXT_Y(8) = 295 << 16;
    TEXT_Y(9) = 304 << 16;
    TEXT_Y(10) = 313 << 16;
    BAR_Y(0) = 340 << 16;
    BAR_Y(1) = 360 << 16;
    BAR_Y(2) = 373 << 16;
    BAR_Y(3) = 382 << 16;
    BAR_Y(4) = 330 << 16;
    BAR_Y(5) = 330 << 16;
    BAR_Y(6) = 330 << 16;
    BAR_Y(7) = 330 << 16;
    BAR_Y(8) = 298 << 16;
    BAR_Y(9) = 307 << 16;
    BAR_Y(10) = 320 << 16;
    titleMenuCount = 11;

    /* Each missing item drops one row: everything below the middle moves up. */
    if (!(optionData.unlockedModes & 1)) {
        for (i = 5; i < 10; i++) {
            TEXT_ALPHA(i) = TEXT_ALPHA(i + 1);
            ROW_H(i) = ROW_H(i + 1);
            TEXT_Y(i) = TEXT_Y(i + 1);
            BAR_Y(i) = BAR_Y(i + 1);
            BAR_ALPHA(i) = TEXT_ALPHA(i + 1);
        }
        titleMenuCount--;
    }
    if (!(optionData.unlockedModes & 2)) {
        for (i = 5; i < 10; i++) {
            TEXT_ALPHA(i) = TEXT_ALPHA(i + 1);
            ROW_H(i) = ROW_H(i + 1);
            TEXT_Y(i) = TEXT_Y(i + 1);
            BAR_Y(i) = BAR_Y(i + 1);
            BAR_ALPHA(i) = TEXT_ALPHA(i + 1);
        }
        titleMenuCount--;
    }
    if (optionData.unlockedCheats == 0) {
        for (i = 5; i < 10; i++) {
            TEXT_ALPHA(i) = TEXT_ALPHA(i + 1);
            ROW_H(i) = ROW_H(i + 1);
            TEXT_Y(i) = TEXT_Y(i + 1);
            BAR_Y(i) = BAR_Y(i + 1);
            BAR_ALPHA(i) = TEXT_ALPHA(i + 1);
        }
        titleMenuCount--;
    }
    return 0;
}

/* one sprite of the option menu */
/* labels, then the bars behind them */
static inline void setSpriteCmd(Obj2d *sprite, s32 *cmd) {
    sprite->cmdStart = sprite->cmd = cmd;
    sprite->wait = 0;
}

static char *titleMenuNames[11] = {
    "ARCADE", "VERSUS", "TIME ATTACK", "SURVIVAL", "TEAM BATTLE", "VS TEAM BATTLE", "TRAINING", "COM BATTLE",
    "MOVIE PLAYER", "CHEATS", "OPTIONS",
};

/* The menu item i places after the cursor; the items form a ring. */
static inline s32 titleItemAt(TitleWork *work, s32 i) {
    s32 v = work->cursor + i;
    if (v > 10) v -= 11;
    return v;
}

/* The command string a bar runs. */
static inline void barSetCmd(Obj2d *b, s32 *cmd) {
    b->cmdStart = b->cmd = cmd;
    b->wait = 0;
}

int titleOpenMenu(TitleWork *work, s32 unused1) {
    u32 c;
    s32 i, n, v;
    Obj2d *a, *b;

    titleInitRing(work, unused1);
    for (i = 0, n = 0; i < 11; i++) {
        v = titleItemAt(work, i);
        if (v == 7 && !(optionData.unlockedModes & 2)) continue;
        if (v == 8 && !(optionData.unlockedModes & 1)) continue;
        if (v == 9 && optionData.unlockedCheats == 0) continue;
        a = work->items[v];
        a->x = 0;
        a->y = TEXT_Y(n);
        a->color = TEXT_ALPHA(n) - 0x100;
        a->destColor = a->color;
        a->w = 0x14;
        a->h = ROW_H(n);
        a->text = titleMenuNames[v];
        a->flags &= 0xFFFEFFFF;
        b = work->bars[v];
        b->y = BAR_Y(n);
        if (n == 0) {
            b->color = titleMenuColors[v];
            setSpriteCmd(b, work->cmdSelected);
        } else if (n == 1 || n == titleMenuCount - 1) {
            c = titleMenuColors[v];
            b->color = (((((c >> 8) & 0xFF) >> 1) << 8) | ((((c >> 16) & 0xFF) >> 1) << 16) | (((c >> 24) >> 1) << 24)) + BAR_ALPHA(n);
            setSpriteCmd(b, work->cmdIdle);
        } else {
            c = titleMenuColors[v];
            b->color = ((((((c >> 8) & 0xFF) / 3) << 8) | ((((c >> 16) & 0xFF) / 3) << 16) | (((c >> 24) / 3) << 24))) + BAR_ALPHA(n);
            setSpriteCmd(b, work->cmdIdle);
        }
        b->h = ROW_H(n);
        n++;
        b->flags &= 0xFFFE7FFF;
    }
    work->wait = 0xC;
    sysWork.msgArgs[0] = 2;
    taskSendAll(0x100000);
    return 0;
}

s32 titleMenuWait(TitleWork *work, s32 unused1) {
    work->wait = 0xC;
    sysWork.msgArgs[0] = 0xE;
    taskSendAll(0x100000);
    return 0;
}

s32 titleReopenMenu(TitleWork *work, s32 unused1) {
    u32 c;
    s32 i, n, v;
    Obj2d *a, *b;

    titleInitRing(work, unused1);
    for (i = 0, n = 0; i < 11; i++) {
        v = titleItemAt(work, i);
        if (v == 7 && !(optionData.unlockedModes & 2)) continue;
        if (v == 8 && !(optionData.unlockedModes & 1)) continue;
        if (v == 9 && optionData.unlockedCheats == 0) continue;
        a = work->items[v];
        a->x = 0;
        a->y = TEXT_Y(n);
        a->color = TEXT_ALPHA(n) - 0x100;
        a->destColor = a->color;
        a->w = 0x14;
        a->h = ROW_H(n);
        a->text = titleMenuNames[v];
        a->flags &= 0xFFFEFFFF;
        b = work->bars[v];
        b->y = BAR_Y(n);
        if (n == 0) {
            b->color = titleMenuColors[v];
            setSpriteCmd(b, work->cmdSelected);
        } else if (n == 1 || n == titleMenuCount - 1) {
            c = titleMenuColors[v];
            b->color = (((((c >> 8) & 0xFF) >> 1) << 8) | ((((c >> 16) & 0xFF) >> 1) << 16) | (((c >> 24) >> 1) << 24)) + BAR_ALPHA(n);
            setSpriteCmd(b, work->cmdIdle);
        } else {
            c = titleMenuColors[v];
            b->color = ((((((c >> 8) & 0xFF) / 3) << 8) | ((((c >> 16) & 0xFF) / 3) << 16) | (((c >> 24) / 3) << 24))) + BAR_ALPHA(n);
            setSpriteCmd(b, work->cmdIdle);
        }
        b->h = ROW_H(n);
        n++;
        b->flags &= 0xFFFE7FFF;
    }
    work->wait = 0;
    sysWork.msgArgs[0] = 0xF;
    taskSendAll(0x100000);
    return 0;
}

s32 titleMoveMenu(TitleWork *work, s32 unused1) {
    u32 c;
    Obj2d *a, *b;
    s32 i, n, v;

    for (i = 0, n = 0; i < 11; i++) {
        v = titleItemAt(work, i);
        if (v == 7 && !(optionData.unlockedModes & 2)) continue;
        if (v == 8 && !(optionData.unlockedModes & 1)) continue;
        if (v == 9 && optionData.unlockedCheats == 0) continue;
        a = work->items[v];
        a->destX = 0;
        a->destY = TEXT_Y(n);
        a->destColor = (a->destColor & 0xFFFFFF00) + TEXT_ALPHA(n);
        a->destW = 0x14;
        a->destH = ROW_H(n);
        a->posTime = a->colorTime = a->sizeTime = 6;
        a->animFlags |= 0x26;
        b = work->bars[v];
        b->destX = b->x;
        b->destY = BAR_Y(n);
        if (n == 0) {
            b->color = titleMenuColors[v];
            barSetCmd(b, work->cmdSelected);
        } else if (n == 1 || n == titleMenuCount - 1) {
            c = titleMenuColors[v];
            b->destColor = (((((c >> 8) & 0xFF) >> 1) << 8) | ((((c >> 16) & 0xFF) >> 1) << 16) | (((c >> 24) >> 1) << 24)) + BAR_ALPHA(n);
            barSetCmd(b, work->cmdIdle);
        } else {
            c = titleMenuColors[v];
            b->destColor = ((((((c >> 8) & 0xFF) / 3) << 8) | ((((c >> 16) & 0xFF) / 3) << 16) | (((c >> 24) / 3) << 24))) + BAR_ALPHA(n);
            barSetCmd(b, work->cmdIdle);
        }
        b->destW = b->w;
        b->destH = ROW_H(n);
        n++;
        b->posTime = b->colorTime = b->sizeTime = 6;
        b->flags &= 0xFFFF7FFF;
        b->animFlags |= 0x26;
    }
    work->moveWait = 6;
    sysWork.msgArgs[0] = 3;
    taskSendAll(0x100000);
    return 0;
}

s32 titleOpenOptions(TitleWork *work, s32 unused1) {
    OptionMenu *menu = &work->menu;
    menu->flags = 0;
    menu->page = 0;
    menu->cursor = 1;
    fadeItemRow(work->back[0], 0x3500A0FF);
    fadeItemRow(work->back[1], 0x5944FF);
    loadOptions();
    optionsShowMain(work, 1);
    menuSetArrows(work, 0, 0, 0, 0);
    menu->wait = 0x14;
    sysWork.msgArgs[0] = 4;
    taskSendAll(0x100000);
    return 0;
}

s32 titleCloseOptions(TitleWork *work, s32 page) {
    Obj2d *a, *b;
    s32 i, j, n, v;
    u32 c;
    Obj2d *t;

    switch (page) {
    case 0:
        titleInitRing(work, page);
        for (i = 0, n = 0; i < 11; i++) {
            v = titleItemAt(work, i);
            if (v == 7 && !(optionData.unlockedModes & 2)) continue;
            if (v == 8 && !(optionData.unlockedModes & 1)) continue;
            if (v == 9 && optionData.unlockedCheats == 0) continue;
            a = work->items[v];
            a->x = 0;
            a->y = TEXT_Y(n);
            a->color = -0x100;
            a->destColor = (a->color & 0xFFFFFF00) + TEXT_ALPHA(n);
            a->w = 0x14;
            a->h = ROW_H(n);
            a->text = titleMenuNames[v];
            a->colorTime = 0x14;
            a->animFlags |= 4;
            a->flags &= 0xFFFEFFFF;
            b = work->bars[v];
            b->y = BAR_Y(n);
            if (n == 0) {
                b->color = titleMenuColors[v];
                barSetCmd(b, work->cmdSelected);
            } else if (n == 1 || n == titleMenuCount - 1) {
                c = titleMenuColors[v];
                b->destColor = (((((c >> 8) & 0xFF) >> 1) << 8) | ((((c >> 16) & 0xFF) >> 1) << 16) | (((c >> 24) >> 1) << 24)) + BAR_ALPHA(n);
                barSetCmd(b, work->cmdIdle);
            } else {
                c = titleMenuColors[v];
                b->destColor = ((((((c >> 8) & 0xFF) / 3) << 8) | ((((c >> 16) & 0xFF) / 3) << 16) | (((c >> 24) / 3) << 24))) + BAR_ALPHA(n);
                barSetCmd(b, work->cmdIdle);
            }
            b->h = ROW_H(n);
            b->colorTime = 0x14;
            n++;
            b->animFlags |= 4;
            b->flags &= 0xFFFE7FFF;
        }
        work->wait = 0x14;
        sysWork.msgArgs[0] = 5;
        taskSendAll(0x100000);
        break;
    default:
        break;
    }
    for (j = 0; j < 4; j++) {
        t = work->back[0][j];
        t->destColor = 0x960000FF;
        t->colorTime = 0x14;
        t->animFlags |= 4;
    }
    for (j = 0; j < 4; j++) {
        t = work->back[1][j];
        t->destColor = 0x4E4BFF;
        t->colorTime = 0x14;
        t->animFlags |= 4;
    }
    return 0;
}

s32 titleStartMode(TitleWork *work, s32 unused1) {
    work->wait = 0xF0;
    sysWork.msgArgs[0] = 6;
    taskSendAll(0x100000);
    return 0;
}

s32 optionsSwitchGame(TitleWork *work, s32 show) {
    switch (show) {
    case 1:
        menuLoadPage(1);
        optionsShowGame(work, 1);
        optionsShowMain(work, 0);
        menuSetArrows(work, 0, 0, 0, 0);
        menuUpdateArrows(work, 0, 5, 0);
        break;
    case 0:
        menuStorePage(1);
        optionsShowGame(work, 0);
        optionsShowMain(work, 1);
        menuSetArrows(work, 0, 1, 0, 0);
        break;
    }
    work->wait = 0x14;
    sysWork.msgArgs[0] = 7;
    taskSendAll(0x100000);
    return 0;
}

s32 optionsSwitchPad(TitleWork *work, s32 show) {
    OptionMenu *p = &work->menu;
    Obj2d *q;
    switch (show) {
    case 1:
        optionsShowMain(work, 0);
        padConfigCreate(0);
        q = p->shade;
        q->destColor = 0;
        q->colorTime = 0x14;
        q->animFlags |= 4;
        break;
    case 0:
        optionsShowMain(work, 1);
        q = p->shade;
        q->destColor = 0x80;
        q->colorTime = 0x14;
        q->animFlags |= 4;
        break;
    }
    work->wait = 0x14;
    sysWork.msgArgs[0] = 0xC;
    taskSendAll(0x100000);
    return 0;
}

s32 optionsSwitchAudio(TitleWork *work, s32 show) {
    switch (show) {
    case 1:
        menuLoadPage(3);
        optionsShowAudio(work, 1);
        optionsShowMain(work, 0);
        menuSetArrows(work, 0, 0, 0, 0);
        menuUpdateArrows(work, 0, 5, 0);
        bgmStop();
        break;
    case 0:
        menuStorePage(3);
        optionsShowAudio(work, 0);
        optionsShowMain(work, 1);
        menuSetArrows(work, 0, 1, 0, 0);
        bgmStop();
        sndRequest(0x203, 0xA, 0, 0);
        sndRequest(0x200, 0xA, 0, 0);
        break;
    }
    work->wait = 0x14;
    sysWork.msgArgs[0] = 8;
    taskSendAll(0x100000);
    return 0;
}

s32 optionsSwitchStats(TitleWork *work, s32 show) {
    switch (show) {
    case 1:
        menuLoadPage(4);
        optionsShowStats(work, 1);
        optionsShowMain(work, 0);
        menuSetArrows(work, 0, 0, 0, 0);
        menuUpdateArrows(work, 0, 5, 0);
        break;
    case 0:
        menuStorePage(4);
        optionsShowStats(work, 0);
        optionsShowMain(work, 1);
        menuSetArrows(work, 0, 1, 0, 0);
        break;
    }
    work->wait = 0x14;
    sysWork.msgArgs[0] = 0xD;
    taskSendAll(0x100000);
    return 0;
}

s32 optionsSwitchCard(TitleWork *work, s32 show) {
    switch (show) {
    case 1:
        menuLoadPage(5);
        optionsShowCard(work, 1);
        optionsShowMain(work, 0);
        menuSetArrows(work, 0, 0, 0, 0);
        menuUpdateArrows(work, 0, 5, 0);
        break;
    case 0:
        menuStorePage(5);
        optionsShowCard(work, 0);
        optionsShowMain(work, 1);
        menuSetArrows(work, 0, 1, 0, 0);
        break;
    }
    work->wait = 0x14;
    sysWork.msgArgs[0] = 9;
    taskSendAll(0x100000);
    return 0;
}

void *padConfigCreate(s32 scriptArg) {
    ScrTask *p;
    sysWork.menuResult = 0;
    menuLoadPage(2);
    p = scrCreate("cmn/m_pad", 5, 0);
    if (p != NULL) {
        p->script.threads[1].regs[0] = scriptArg;
    }
    return p;
}

s32 padConfigInit(PadPage *page, s32 unused1) {
    page->flags = 0;
    page->page = 2;
    page->cursor[3] = 2;
    page->cursor[2] = 2;
    page->cursor[1] = 2;
    page->cursor[0] = 2;
    page->wait[3] = 0;
    page->wait[2] = 0;
    page->wait[1] = 0;
    page->wait[0] = 0;
    page->moveWait[3] = 0;
    page->moveWait[2] = 0;
    page->moveWait[1] = 0;
    page->moveWait[0] = 0;
    padConfigShow(page, unused1);
    return 0;
}

/* same as closeMenu() for the two-player menu: player i leaves through the last item */
static inline void closeMenu2P(PadPage *menu, s32 i) {
    Obj2d *item = menu->items[i][12];
    item->flags &= ~0x8000;
    restartItem(item, menu->cmdPress);
    menu->flags |= 2;
    menu->wait[0] = 0x18;
    menu->wait[1] = 0x18;
}

s32 padConfigUpdate(PadPage *menu, void *slide) {
    u32 masks[2] = { 4, 8 };
    s32 i;
    s32 sel;
    for (i = 0; i < 2; i++) {
        if (gameWork.mode != 0 && !(gameWork.players[i].flags & 2) && gameWork.chrs[i]->control != 0x1E) {
            if (menu->flags & masks[i]) {
                menu->shade[i]->layer = 5;
                menu->flags &= ~masks[i];
            }
            continue;
        }
        if (padStates[i].err == -1) {
            if (menu->flags & masks[i]) {
                menu->shade[i]->layer = 5;
                menu->flags &= ~masks[i];
            }
            continue;
        }
        if (!(menu->flags & masks[i])) {
            menu->shade[i]->layer = 4;
            menu->flags |= masks[i];
        }
        if (menu->wait[i] != 0) {
            menu->wait[i]--;
            continue;
        }
        if (menu->flags & 2) {
            padConfigHide(menu, 0);
            menu->flags &= ~2;
            return 0;
        }
        if (menu->moveWait[i] == 0) {
            if (padStates[i].repeat & 0x10008) {
                do {
                    menu->cursor[i]--;
                    if (menu->cursor[i] < 2) {
                        menu->cursor[i] = 12;
                    }
                } while (menu->cursor[i] == 9);
                menuHighlightItem(0, menu, slide);
                menuUpdateArrows(0, menu, 2, i);
                menuSetLabels(0, menu, 1, i);
            } else if (padStates[i].repeat & 0x20004) {
                do {
                    menu->cursor[i]++;
                    if (menu->cursor[i] > 12) {
                        menu->cursor[i] = 2;
                    }
                } while (menu->cursor[i] == 9);
                menuHighlightItem(0, menu, slide);
                menuUpdateArrows(0, menu, 2, i);
                menuSetLabels(0, menu, 1, i);
            } else if (padStates[i].repeat & 0x40001) {
                if (menuChangeValue(0, menu, slide, -1, i) != 0) {
                    menuUpdateArrows(0, menu, 3, i);
                    if (menu->cursor[i] != 10) {
                        menuSetLabels(0, menu, 1, i);
                    }
                }
            } else if (padStates[i].repeat & 0x80002) {
                if (menuChangeValue(0, menu, slide, 1, i) != 0) {
                    menuUpdateArrows(0, menu, 4, i);
                    if (menu->cursor[i] != 10) {
                        menuSetLabels(0, menu, 1, i);
                    }
                }
            }
        } else {
            menu->moveWait[i]--;
        }
        if (padStates[i].pressed & 0x200) {
            sndRequest(0x300, 5, 0x7F00, 0);
            menu->cursor[i] = 12;
            menuHighlightItem(0, menu, slide);
            menuUpdateArrows(0, menu, 2, i);
            menuSetLabels(0, menu, 1, i);
            closeMenu2P(menu, i);
        } else if (padStates[i].pressed & 0x500) {
            sel = menu->cursor[i];
            switch (sel) {
            case 11: {
                Obj2d *item;
                s32 *cmd;
                sndRequest(0x300, 6, 0x7F00, 0);
                menuSetDefaults(2, i);
                menuSetValues(0, menu, 2, i);
                item = menu->items[i][11];
                item->flags &= ~0x8000;
                cmd = menu->cmdFlash;
                item->cmd = cmd;
                item->cmdStart = cmd;
                item->wait = 0;
                menu->wait[i] = 6;
                break;
            }
            case 12:
                sndRequest(0x300, 6, 0x7F00, 0);
                closeMenu2P(menu, i);
                return 1;
            }
        }
    }
    return 1;
}

s32 fn_80069380(s32 unused0, s32 unused1) {
    return 0;
}

s32 padConfigEnd(s32 unused0, s32 unused1) {
    sysWork.menuResult = 1;
    menuStorePage(2);
    return 0;
}

static char *padButtonNames[7] = { "A", "B", "X", "Y", "L", "R", "Z" };

s32 padConfigShow(PadPage *page, s32 unused1) {
    Obj2d *it;
    s32 i, j, x;
    u32 lockFlags[2] = { 4, 8 };
    it = page->items[0][0];
    it->w = 0x16;
    it->h = 0x16;
    it->x = 0x200000;
    it->destX = it->x;
    it->y = ((it->h * 4) + 0x1E0) << 16;
    it->destY = 0x200000;
    it->color = 0x40A0FFFF;
    it->posTime = 0x14;
    it->animFlags |= 0x02000000;
    x = 0x12;
    for (i = 0; i < 2; i++) {
        for (j = 1; j < 13; j++) {
            it = page->items[i][j];
            it->w = 0x10;
            it->h = 0x12;
            it->x = x << 16;
            it->destX = it->x;
            it->y = ((it->h * 4) + 0x1E0) << 16;
            it->destY = (0x30 + j * 0x18) << 16;
            it->posTime = 0x14;
            it->animFlags |= 0x02000000;
            if (j == 1) {
                it->color = -1;
            } else if (j == page->cursor[i]) {
                it->color = 0xFF8020FF;
            } else {
                it->color = 0x808080FF;
            }
        }
        menuSetValues(0, page, 2, i);
        x = 0x152;
    }
    x = 0x12;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 7; j++) {
            it = page->buttons[i][j];
            it->w = 0x12;
            it->h = 0x12;
            it->x = x << 16;
            it->destX = it->x;
            it->y = ((it->h * 4) + 0x1E0) << 16;
            it->destY = (((j + 2) * 0x18) + 0x30) << 16;
            it->color = padButtonColors[j];
            it->text = padButtonNames[j];
            it->posTime = 0x14;
            it->animFlags |= 0x02000000;
        }
        x = 0x152;
    }
    x = 0x2A;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 7; j++) {
            it = page->buttonBacks[i][j];
            it->w = 0xC;
            it->h = 0xC;
            it->x = x << 16;
            it->destX = it->x;
            it->y = ((it->h * 4) + 0x1E0) << 16;
            it->destY = (((j + 2) * 0x18) + 0x35) << 16;
            it->color = padButtonColors[j];
            it->posTime = 0x14;
            it->animFlags |= 0x02000000;
        }
        x = 0x16A;
    }
    menuSetArrows(0, page, 0, 0, 0);
    menuSetArrows(0, page, 0, 0, 1);
    menuUpdateArrows(0, page, 5, 0);
    menuUpdateArrows(0, page, 5, 1);
    menuSetLabels(0, page, 1, 0);
    menuSetLabels(0, page, 1, 1);
    if (gameWork.mode == 0) {
        for (i = 0; i < 2; i++) {
            it = page->shade[i];
            it->x = (0xA2 + i * 0x140) << 16;
            if (padStates[i].err != -1) {
                page->flags |= lockFlags[i];
                it->layer = 4;
                it->color = 0;
            } else {
                it->layer = 5;
                it->color = 0;
            }
        }
    } else {
        for (i = 0; i < 2; i++) {
            it = page->shade[i];
            it->x = (0xA2 + i * 0x140) << 16;
            if ((gameWork.players[i].flags & 2) || gameWork.chrs[i]->control == 0x1E) {
                page->flags |= lockFlags[i];
                it->layer = 4;
                it->color = 0;
            } else {
                it->layer = 5;
                it->color = 0;
            }
        }
    }
    page->wait[3] = 0x14;
    page->wait[2] = 0x14;
    page->wait[1] = 0x14;
    page->wait[0] = 0x14;
    sysWork.msgArgs[0] = 0;
    taskSendAll(0x200000);
    return 0;
}

s32 padConfigHide(PadPage *o, s32 unused1) {
    int i, j;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 13; j++) {
            Obj2d *e = o->items[i][j];
            SLIDE_OUT_DOWN(e);
        }
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 7; j++) { Obj2d *e = o->buttons[i][j]; SLIDE_OUT_DOWN(e); }
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 7; j++) { Obj2d *e = o->buttonBacks[i][j]; SLIDE_OUT_DOWN(e); }
    }
    o->wait[3] = 20;
    o->wait[2] = 20;
    o->wait[1] = 20;
    o->wait[0] = 20;
    sysWork.msgArgs[0] = 1;
    taskSendAll(0x200000);
    return 0;
}

s32 moviePlayerShow(TitleWork *work, s32 show) {
    OptionMenu *b = &work->menu;
    Obj2d *f;
    int i;
    switch (show) {
    case 1:
        for (i = 0; i < 23; i++) {
            f = b->items[i];
            f->color = 0;
            f->flags |= 0x10000;
        }
        f = b->items[0];
        f->w = 0x16;
        f->h = 0x16;
        f->x = 0x200000;
        f->y = (-(f->h * 4)) << 16;
        f->destX = f->x;
        f->destY = 0x200000;
        f->color = 0x40A0FFFF;
        f->posTime = 0x14;
        f->animFlags |= 0x2000000;
        f->flags &= 0xFFFEFFFF;
        for (i = 1; i < 3; i++) {
            f = b->items[i];
            f->w = 0x12;
            f->h = 0x12;
            f->x = 0x200000;
            f->y = (-(f->h * 4)) << 16;
            f->destX = f->x;
            f->destY = (i * 0x68 + 0x30) << 16;
            f->posTime = 0x14;
            f->animFlags |= 0x2000000;
            f->flags &= 0xFFFEFFFF;
            if (i == b->cursor) {
                f->color = 0xFF8020FF;
            } else {
                f->color = 0x808080FF;
            }
        }
        menuSetValues(work, 0, 8, 0);
        menuSetLabels(work, 0, 1, 0);
        break;
    case 0:
        for (i = 0; i < 3; i++) {
            f = b->items[i];
            f->destX = f->x;
            f->destY = (-(f->h * 4)) << 16;
            f->posTime = 0x14;
            f->animFlags |= 0x2000000;
        }
        break;
    }
    work->wait = 0x14;
    return 0;
}

s32 moviePlayerOpen(TitleWork *work, s32 unused1) {
    OptionMenu *p = &work->menu;
    s32 i;
    work->menu.flags = 0;
    work->menu.page = 8;
    work->menu.cursor = 1;
    menuLoadPage(8);
    moviePlayerShow(work, 1);
    menuSetArrows(work, 0, 0, 0, 0);
    menuUpdateArrows(work, 0, 5, 0);
    for (i = 0; i < 4; i++) {
        Obj2d *q = work->back[0][i];
        q->destColor = 0x3500A0FF;
        q->colorTime = 0x14;
        q->animFlags |= 4;
    }
    for (i = 4; i < 8; i++) {
        Obj2d *q = work->back[0][i];
        q->destColor = 0x5944FF;
        q->colorTime = 0x14;
        q->animFlags |= 4;
    }
    p->wait = 0x14;
    sysWork.msgArgs[0] = 10;
    taskSendAll(0x100000);
    return 0;
}

s32 moviePlayerClose(TitleWork *work, void *unused1) {
    Obj2d *a, *b;
    s32 i, n, v;
    u32 c;
    Obj2d *t;

    titleInitRing(work, (s32) unused1);
    for (i = 0, n = 0; i < 11; i++) {
        v = titleItemAt(work, i);
        if (v == 7 && !(optionData.unlockedModes & 2)) continue;
        if (v == 8 && !(optionData.unlockedModes & 1)) continue;
        if (v == 9 && optionData.unlockedCheats == 0) continue;
        a = work->items[v];
        a->destColor = (a->destColor & 0xFFFFFF00) + menuTextAlpha[n];
        a->colorTime = 0x14;
        a->animFlags |= 4;
        a->flags &= 0xFFFEFFFF;
        b = work->bars[v];
        if (n == 0) {
            b->color = titleMenuColors[v];
            barSetCmd(b, work->cmdSelected);
        } else if (n == 1 || n == titleMenuCount - 1) {
            c = titleMenuColors[v];
            b->destColor = (((((c >> 8) & 0xFF) >> 1) << 8) | ((((c >> 16) & 0xFF) >> 1) << 16) | (((c >> 24) >> 1) << 24)) + menuBarAlpha[n];
            barSetCmd(b, work->cmdIdle);
        } else {
            c = titleMenuColors[v];
            b->destColor = ((((((c >> 8) & 0xFF) / 3) << 8) | ((((c >> 16) & 0xFF) / 3) << 16) | (((c >> 24) / 3) << 24))) + menuBarAlpha[n];
            barSetCmd(b, work->cmdIdle);
        }
        b->colorTime = 0x14;
        n++;
        b->animFlags |= 4;
        b->flags &= 0xFFFE7FFF;
    }
    moviePlayerShow(work, 0);
    for (i = 0; i < 4; i++) {
        t = work->back[0][i];
        t->destColor = 0x960000FF;
        t->colorTime = 0x14;
        t->animFlags |= 4;
    }
    for (i = 0; i < 4; i++) {
        t = work->back[1][i];
        t->destColor = 0x4E4BFF;
        t->colorTime = 0x14;
        t->animFlags |= 4;
    }
    work->wait = 0x14;
    sysWork.msgArgs[0] = 0xB;
    taskSendAll(0x100000);
    return 0;
}

s32 moviePlayerIsUnlocked(u32 id) {
    switch (id) {
    case 0: return 1;
    case 1: return 1;
    case 2: return optionData.moviesSeen & 0x2;
    case 3: return optionData.moviesSeen & 0x4;
    case 4: return optionData.moviesSeen & 0x8;
    case 5: return optionData.moviesSeen & 0x10;
    case 6: return 0;
    case 7: return optionData.moviesSeen & 0x40;
    case 8: return optionData.moviesSeen & 0x80;
    case 9: return optionData.moviesSeen & 0x100;
    case 10: return 0;
    case 11: return optionData.moviesSeen & 0x400;
    case 12: return optionData.moviesSeen & 0x1000;
    case 13: return optionData.moviesSeen & 0x800;
    case 14: return optionData.moviesSeen & 0x2000;
    case 15: return 0;
    case 16: return optionData.moviesSeen & 0x4000;
    case 17: return optionData.moviesSeen & 0x10000;
    case 18: return optionData.moviesSeen & 0x20000;
    case 19: return 1;
    default: return 0;
    }
}

/* As closeMenu, for the movie page: its exit item is the second. */
static inline void movieCloseMenu(OptionMenu *menu) {
    Obj2d *item = menu->items[2];
    item->flags &= ~0x8000;
    restartItem(item, menu->cmdPress);
    menu->flags |= 2;
    menu->wait = 0x18;
}

s32 moviePlayerUpdate(TitleWork *work, void *slide) {
    OptionMenu *p = &work->menu;
    if (work->menu.wait != 0) {
        p->wait -= 1;
        return 1;
    }
    if (moviePlayerWait != 0) {
        moviePlayerWait -= 1;
    }
    if (movieGetFlags() & 0x200) {
        taskSendAll(0x80000000);
        sndRequest(0x203, 0xA, 0, 0);
        sndRequest(0x200, 0xA, 0, 0);
        p->flags &= ~0x10;
        moviePlayerWait = 0x14;
        return 1;
    }
    switch (movieGetState()) {
    case 2:
        return 1;
    case 1:
    case -1:
    default:
        return 1;
    case 0:
        if (p->flags & 2) {
            p->page = 0;
            p->cursor = 8;
            moviePlayerClose(work, 0);
            p->flags &= ~2;
            return 0;
        }
        if (!(p->flags & 0x10)) {
            if (p->moveWait == 0) {
                if (padAll.repeat & 0x10008) {
                    p->cursor -= 1;
                    if (p->cursor < 1) {
                        p->cursor = 2;
                    }
                    menuHighlightItem(work, 0, slide);
                    menuUpdateArrows(work, 0, 2, 0);
                    menuSetLabels(work, 0, 1, 0);
                } else if (padAll.repeat & 0x20004) {
                    p->cursor += 1;
                    if (p->cursor > 2) {
                        p->cursor = 1;
                    }
                    menuHighlightItem(work, 0, slide);
                    menuUpdateArrows(work, 0, 2, 0);
                    menuSetLabels(work, 0, 1, 0);
                } else if (padAll.repeat & 0x40001) {
                    if (menuChangeValue(work, 0, slide, -1, 0) != 0) {
                        menuUpdateArrows(work, 0, 3, 0);
                    }
                } else if (padAll.repeat & 0x80002) {
                    if (menuChangeValue(work, 0, slide, 1, 0) != 0) {
                        menuUpdateArrows(work, 0, 4, 0);
                    }
                }
            } else {
                p->moveWait -= 1;
            }
            if (padAll.pressed & 0x200) {
                sndRequest(0x300, 5, 0x7F00, 0);
                p->cursor = 2;
                menuHighlightItem(work, 0, slide);
                menuUpdateArrows(work, 0, 2, 0);
                menuSetLabels(work, 0, 1, 0);
                movieCloseMenu(p);
            } else if (padAll.pressed & 0x100) {
                switch (p->cursor) {
                case 2:
                    sndRequest(0x300, 6, 0x7F00, 0);
                    movieCloseMenu(p);
                    break;
                }
            } else if (padAll.pressed & 0x400) {
                switch (p->cursor) {
                case 1:
                    if (moviePlayerWait == 0 && movieStart(moviePlayerIds[moviePlayerSel], 3) != 0) {
                        bgmStop();
                        sndRequest(0x300, 6, 0x7F00, 0);
                        taskSendAll(0x40000000);
                        p->flags |= 0x10;
                    }
                    break;
                }
            }
        }
        return 1;
    }
}

s32 cheatsShow(TitleWork *work, s32 show) {
    OptionMenu *m = &work->menu;
    Obj2d *it;
    int n;
    int i;
    switch (show) {
    case 1:
        for (i = 0; i < 23; i++) {
            it = m->items[i];
            it->color = 0;
            it->flags |= 0x10000;
        }
        it = m->items[0];
        it->w = 0x16;
        it->h = 0x16;
        it->x = 0x200000;
        it->y = -(it->h * 4) << 16;
        it->destX = it->x;
        it->destY = 0x200000;
        it->color = 0x40A0FFFF;
        it->posTime = 0x14;
        it->animFlags |= 0x02000000;
        it->flags &= 0xFFFEFFFF;
        for (i = n = 1; i < 10; i++) {
            if (i == 2 && !(optionData.unlockedCheats & 7)) continue;
            if (i == 3 && !(optionData.unlockedCheats & 0x38)) continue;
            if (i == 4 && !(optionData.unlockedCheats & 0xC0)) continue;
            if (i == 5 && !(optionData.unlockedCheats & 0x100)) continue;
            if (i == 6 && !(optionData.unlockedCheats & 0x200)) continue;
            if (i == 8 && !(optionData.unlockedCheats & 0x3800)) continue;
            if (i == 7 && !(optionData.unlockedCheats & 0x400)) continue;
            it = m->items[i];
            it->w = 0x12;
            it->h = 0x12;
            it->x = 0x200000;
            it->y = -(it->h * 4) << 16;
            it->destX = it->x;
            it->destY = ((0x138 / cheatsWork[0]) * n + 0x30) << 16;
            it->posTime = 0x14;
            it->animFlags |= 0x02000000;
            it->flags &= 0xFFFEFFFF;
            if (i == m->cursor) {
                it->color = 0xFF8020FF;
            } else {
                it->color = 0x808080FF;
            }
            n++;
        }
        menuSetValues(work, 0, 9, 0);
        menuSetLabels(work, 0, 1, 0);
        cheatsSetColors(work, cheatsWork[1]);
        break;
    case 0:
        menuStorePage(9);
        for (i = 0; i < 10; i++) {
            it = m->items[i];
            it->destX = it->x;
            it->destY = -(it->h * 4) << 16;
            it->posTime = 0x14;
            it->animFlags |= 0x02000000;
        }
        break;
    }
    work->wait = 0x14;
    return 0;
}

s32 cheatsOpen(TitleWork *work, s32 unused1) {
    OptionMenu *p = &work->menu;
    s32 i;
    work->menu.flags = 0;
    work->menu.page = 9;
    work->menu.cursor = 1;
    menuLoadPage(9);
    cheatsShow(work, 1);
    menuSetArrows(work, 0, 0, 0, 0);
    menuUpdateArrows(work, 0, 5, 0);
    for (i = 0; i < 4; i++) {
        Obj2d *q = work->back[0][i];
        q->destColor = 0x3500A0FF;
        q->colorTime = 0x14;
        q->animFlags |= 4;
    }
    for (i = 4; i < 8; i++) {
        Obj2d *q = work->back[0][i];
        q->destColor = 0x5944FF;
        q->colorTime = 0x14;
        q->animFlags |= 4;
    }
    p->wait = 0x14;
    sysWork.msgArgs[0] = 0x10;
    taskSendAll(0x100000);
    return 0;
}

s32 cheatsClose(TitleWork *work, void *unused1) {
    Obj2d *a, *b;
    s32 i, n, v;
    u32 c;
    Obj2d *t;

    titleInitRing(work, (s32) unused1);
    for (i = 0, n = 0; i < 11; i++) {
        v = titleItemAt(work, i);
        if (v == 7 && !(optionData.unlockedModes & 2)) continue;
        if (v == 8 && !(optionData.unlockedModes & 1)) continue;
        if (v == 9 && optionData.unlockedCheats == 0) continue;
        a = work->items[v];
        a->destColor = (a->destColor & 0xFFFFFF00) + menuTextAlpha[n];
        a->colorTime = 0x14;
        a->animFlags |= 4;
        a->flags &= 0xFFFEFFFF;
        b = work->bars[v];
        if (n == 0) {
            b->color = titleMenuColors[v];
            barSetCmd(b, work->cmdSelected);
        } else if (n == 1 || n == titleMenuCount - 1) {
            c = titleMenuColors[v];
            b->destColor = (((((c >> 8) & 0xFF) >> 1) << 8) | ((((c >> 16) & 0xFF) >> 1) << 16) | (((c >> 24) >> 1) << 24)) + menuBarAlpha[n];
            barSetCmd(b, work->cmdIdle);
        } else {
            c = titleMenuColors[v];
            b->destColor = ((((((c >> 8) & 0xFF) / 3) << 8) | ((((c >> 16) & 0xFF) / 3) << 16) | (((c >> 24) / 3) << 24))) + menuBarAlpha[n];
            barSetCmd(b, work->cmdIdle);
        }
        b->colorTime = 0x14;
        n++;
        b->animFlags |= 4;
        b->flags &= 0xFFFE7FFF;
    }
    cheatsShow(work, 0);
    for (i = 0; i < 4; i++) {
        t = work->back[0][i];
        t->destColor = 0x960000FF;
        t->colorTime = 0x14;
        t->animFlags |= 4;
    }
    for (i = 0; i < 4; i++) {
        t = work->back[1][i];
        t->destColor = 0x4E4BFF;
        t->colorTime = 0x14;
        t->animFlags |= 4;
    }
    work->wait = 0x14;
    sysWork.msgArgs[0] = 0x11;
    taskSendAll(0x100000);
    return 0;
}

s32 cheatsSetColors(TitleWork *work, s32 cheatsOn) {
    OptionMenu *m = &work->menu;
    Obj2d *it;
    int i;
    switch (cheatsOn) {
    case 1:
        for (i = 2; i < 9; i++) {
            it = m->items[i];
            it->color = 0x808080FF;
            if (i == m->cursor) {
                it->color = 0xFF8020FF;
            }
            if (i == 2 && !(optionData.unlockedCheats & 7)) it->color = 0;
            if (i == 3 && !(optionData.unlockedCheats & 0x38)) it->color = 0;
            if (i == 4 && !(optionData.unlockedCheats & 0xC0)) it->color = 0;
            if (i == 5 && !(optionData.unlockedCheats & 0x100)) it->color = 0;
            if (i == 6 && !(optionData.unlockedCheats & 0x200)) it->color = 0;
            if (i == 8 && !(optionData.unlockedCheats & 0x3800)) it->color = 0;
            if (i == 7 && !(optionData.unlockedCheats & 0x400)) it->color = 0;
        }
        break;
    case 0:
        for (i = 2; i < 9; i++) {
            it = m->items[i];
            it->color = 0x202020FF;
            if (i == 2 && !(optionData.unlockedCheats & 7)) it->color = 0;
            if (i == 3 && !(optionData.unlockedCheats & 0x38)) it->color = 0;
            if (i == 4 && !(optionData.unlockedCheats & 0xC0)) it->color = 0;
            if (i == 5 && !(optionData.unlockedCheats & 0x100)) it->color = 0;
            if (i == 6 && !(optionData.unlockedCheats & 0x200)) it->color = 0;
            if (i == 8 && !(optionData.unlockedCheats & 0x3800)) it->color = 0;
            if (i == 7 && !(optionData.unlockedCheats & 0x400)) it->color = 0;
        }
        break;
    }
    return 0;
}

s32 cheatsUpdate(TitleWork *work, void *slide) {
    OptionMenu *p = &work->menu;
    Obj2d *q;
    s32 s;
    if (work->menu.wait != 0) {
        p->wait -= 1;
        return 1;
    }
    if (p->flags & 2) {
        p->page = 0;
        p->cursor = 9;
        cheatsClose(work, 0);
        p->flags &= ~2;
        return 0;
    }
    if (p->moveWait == 0) {
        if (padAll.repeat & 0x10008) {
            do {
                p->cursor -= 1;
                if (p->cursor < 1) {
                    p->cursor = 9;
                }
                s = p->cursor;
            } while ((s != 1 && s != 9 && cheatsWork[1] == 0)
                  || (s == 2 && !(optionData.unlockedCheats & 7))
                  || (s == 3 && !(optionData.unlockedCheats & 0x38))
                  || (s == 4 && !(optionData.unlockedCheats & 0xC0))
                  || (s == 5 && !(optionData.unlockedCheats & 0x100))
                  || (s == 6 && !(optionData.unlockedCheats & 0x200))
                  || (s == 7 && !(optionData.unlockedCheats & 0x400))
                  || (s == 8 && !(optionData.unlockedCheats & 0x3800)));
            menuHighlightItem(work, 0, slide);
            menuUpdateArrows(work, 0, 2, 0);
            menuSetLabels(work, 0, 1, 0);
            cheatsSetColors(work, cheatsWork[1]);
        } else if (padAll.repeat & 0x20004) {
            do {
                p->cursor += 1;
                if (p->cursor > 9) {
                    p->cursor = 1;
                }
                s = p->cursor;
            } while ((s != 1 && s != 9 && cheatsWork[1] == 0)
                  || (s == 2 && !(optionData.unlockedCheats & 7))
                  || (s == 3 && !(optionData.unlockedCheats & 0x38))
                  || (s == 4 && !(optionData.unlockedCheats & 0xC0))
                  || (s == 5 && !(optionData.unlockedCheats & 0x100))
                  || (s == 6 && !(optionData.unlockedCheats & 0x200))
                  || (s == 7 && !(optionData.unlockedCheats & 0x400))
                  || (s == 8 && !(optionData.unlockedCheats & 0x3800)));
            menuHighlightItem(work, 0, slide);
            menuUpdateArrows(work, 0, 2, 0);
            menuSetLabels(work, 0, 1, 0);
            cheatsSetColors(work, cheatsWork[1]);
        } else if (padAll.repeat & 0x40001) {
            if (menuChangeValue(work, 0, slide, -1, 0) != 0) {
                menuUpdateArrows(work, 0, 3, 0);
            }
        } else if (padAll.repeat & 0x80002) {
            if (menuChangeValue(work, 0, slide, 1, 0) != 0) {
                menuUpdateArrows(work, 0, 4, 0);
            }
        }
    } else {
        p->moveWait -= 1;
    }
    if (padAll.pressed & 0x200) {
        sndRequest(0x300, 5, 0x7F00, 0);
        p->cursor = 9;
        menuHighlightItem(work, 0, slide);
        menuUpdateArrows(work, 0, 2, 0);
        menuSetLabels(work, 0, 1, 0);
        cheatsSetColors(work, cheatsWork[1]);
        q = p->items[9];
        q->flags &= 0xFFFF7FFF;
        setSpriteCmd(q, p->cmdPress);
        p->flags |= 2;
        p->wait = 0x18;
    } else if (padAll.pressed & 0x100) {
        switch (p->cursor) {
        case 9:
            sndRequest(0x300, 6, 0x7F00, 0);
            q = p->items[9];
            q->flags &= 0xFFFF7FFF;
            setSpriteCmd(q, p->cmdPress);
            p->flags |= 2;
            p->wait = 0x18;
            break;
        }
    }
    return 1;
}

