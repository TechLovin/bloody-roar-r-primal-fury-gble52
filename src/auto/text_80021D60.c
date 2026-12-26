/* 0x80021D60-0x800225B0. Original file name unknown; boundaries from constant pools. */
#include "common.h"
#include "auto/text_800086DC.h"
#include "auto/text_8000984C.h"
#include "auto/text_8000A300.h"
#include "auto/text_80010120.h"
#include "auto/text_80013F24.h"
#include "auto/text_80016DE4.h"
#include "auto/text_8001BE98.h"
#include "auto/text_80021D60.h"
#include "auto/text_800225B0.h"
#include "auto/text_80022F58.h"
#include "auto/text_80026218.h"
#include "auto/text_8002A980.h"
#include "auto/text_800315DC.h"
#include "auto/text_80036D40.h"
#include "auto/text_8003A81C.h"
#include "auto/text_8003B800.h"
#include "auto/text_8003DD68.h"
#include "auto/text_80046AE8.h"
#include "auto/text_8005A7A4.h"
#include "auto/text_8006BEF8.h"
#include "auto/text_8008DFB4.h"
#include "sysdolphin/baselib/random.h"
#include "string.h"

WinWork saveData;

void saveDataClearDirty(s32 unused0) {
    saveData.dirty = 0;
}

void fn_80021D74(void *unused, s32 unused2) {
    if (gameWork.mode == 2) {
        return;
    } else if (gameWork.mode >= 2) {
        return;
    } else if (gameWork.mode < 2) {
        return;
    }
}

void recordEndGame(Player *p, s32 arg1) {
    u8 *s = (u8 *)&saveData;
    switch (gameWork.mode) {
    case 2:
        switch (arg1) {
        case 0:
            if (!(gameWork.f688 & 0x40)) {
                gameWork.f688 = 0;
            }
            return;
        case 1:
            if (!(gameWork.f688 & 0x40)) {
                gameWork.f688 = 0;
            }
            break;
        case 2:
            *(s32 *)(s + 0x904) += 1;
            *(s32 *)(s + 0x90C) += p->creditCount;
            *(s32 *)(s + 0x908) += p->playTime;
            *(s32 *)(s + 0x20) = 1;
            optionData.moviesSeen |= 1 << p->chr;
            gameWork.f688 |= 1;
            if (p->chr == 5) {
                gameWork.f688 |= 0x20;
            }
            break;
        }
        if (p->creditCount == 1) {
            *(s32 *)(s + 0x8F8) += 1;
        } else if (p->creditCount < 6) {
            *(s32 *)(s + 0x8FC) += 1;
        } else {
            *(s32 *)(s + 0x900) += 1;
        }
        *(s32 *)(s + 0x20) = 1;
        break;
    case 5:
        switch (arg1) {
        case 0:
            if (!(gameWork.f688 & 0x40)) {
                gameWork.f688 = 0;
            }
            break;
        case 1:
        case 2:
            break;
        }
        break;
    case 6:
        switch (arg1) {
        case 0:
            if (!(gameWork.f688 & 0x40)) {
                gameWork.f688 = 0;
            }
            break;
        case 1:
            if (!(gameWork.f688 & 0x40)) {
                gameWork.f688 = 0;
            }
            break;
        case 2:
            break;
        }
        break;
    case 3:
    case 4:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
        return;
    }
}

void recordAddWin(Player *player, s32 b) {
    u16 *p = (u16 *)((u8 *)&saveData + 0x54c + player->chr * 0x32);
    switch (gameWork.mode) {
    case 0:
    case 1:
    case 4:
    case 7:
    case 8:
    case 9:
    case 13:
        return;
    case 2:
    case 3:
    case 5:
    case 6:
    case 10:
    case 11:
    case 12:
        if (b == 0) {
            p[4]++;
            p[5]++;
            p[7 + player->fighter->enemy->type]++;
        } else {
            p[2]++;
            p[3]++;
        }
        p[1]++;
        if (p[6] < player->winStreak) {
            p[6] = player->winStreak;
        }
        *(s32 *)((u8 *)&saveData + 0x20) = 1;
        break;
    }
}

void recordAddLoss(Player *player, s32 b) {
    u16 *p = (u16 *)((u8 *)&saveData + 0x54c + player->chr * 0x32);
    switch (gameWork.mode) {
    case 0:
    case 1:
    case 4:
    case 7:
    case 8:
    case 9:
    case 13:
        return;
    case 2:
    case 3:
    case 5:
    case 6:
    case 10:
    case 11:
    case 12:
        if (b == 0) {
            p[5]++;
        } else {
            p[3]++;
        }
        *(s32 *)((u8 *)&saveData + 0x20) = 1;
        break;
    }
}

void recordAddUse(Player *p, s32 b) {
    WinWork *g = (WinWork *)&saveData;
    GSt *s = &gameWork;
    int i;
    int sum;

    if (p->playTime == 0) {
        return;
    }
    switch (s->mode) {
    case 0:
    case 1:
    case 4:
    case 7:
    case 13:
        break;
    case 2:
    case 3:
    case 5:
    case 6:
    case 10:
    case 11:
    case 12:
        g->entries[p->chr].count++;
        g->dirty = 1;
        break;
    case 8:
    case 9:
        for (i = 0; i < s->teamSize; i++) {
            g->entries[p->members[i]].count++;
        }
        g->dirty = 1;
        break;
    }
    sum = 0;
    for (i = 1; i < 18; i++) {
        sum += g->entries[i].count;
    }
    if (!(optionData.unlockedChrs & 4)) {
        if (sum > 0x32) {
            gameWork.f688 |= 2;
            gameWork.f688 |= 0x40;
        }
    } else if (!(optionData.unlockedChrs & 8) && (optionData.unlockedChrs & 4)) {
        if (sum > 0x64) {
            gameWork.f688 |= 4;
            gameWork.f688 |= 0x40;
        }
    } else if (!(optionData.unlockedChrs & 1) && (optionData.unlockedChrs & 8)) {
        if (sum > 0x96) {
            gameWork.f688 |= 8;
            gameWork.f688 |= 0x40;
        }
    } else if (!(optionData.unlockedChrs & 2)) {
        if ((optionData.unlockedChrs & 1) && sum > 0xC8) {
            gameWork.f688 |= 0x10;
            gameWork.f688 |= 0x40;
        }
    }
}

void recordAddTime(s32 arg0) {
    saveData.unk8F0++;
    switch (arg0) {
    case 0:
        break;
    case 1:
    case 2:
    default:
        saveData.unk8F4++;
        break;
    }
}

static s8 *saveDataKey = (s8 *) "BRC20011212V000J";

/* names of the pages with the records */
static char *recordPageNames[6] = {
    "ARCADE RANKING", "ARCADE VS RANKING", "SURVIVAL RANKING", "PLAY DATA", "VS DIAGRAM", "A.D.S.",
};

/* not in the game, but its strings are; GUESS: name and code */
void recordDebugPrint(s32 page, s32 *v) {
    dbgPrintf("%04luH%02luM%02luS", v[0], v[1], v[2]);
    dbgPrintf("[PLAY DATA] %s\n", recordPageNames[page]);
    dbgPrintf("         PLAY      PLAY  VS COM.   VS HUM.\n");
    dbgPrintf("         COUNTS    RATE  WIN RATE  WIN RATE\n\n");
    dbgPrintf("  %3u.%1u%%", v[0], v[1]);
    dbgPrintf("    %3u.%1u%%", v[0], v[1]);
    dbgPrintf("    %3u.%1u%%\n", v[0], v[1]);
    dbgPrintf("        ");
    dbgPrintf("    ON TIME         :");
    dbgPrintf("    PLAY TIME       :");
    dbgPrintf("    1COIN PLAY      :%04d\n", v[0]);
    dbgPrintf("    2-5COIN PLAY    :%04d\n", v[0]);
    dbgPrintf("    6-COIN PLAY     :%04d\n", v[0]);
    dbgPrintf("    ENDING          :%04d\n", v[0]);
    dbgPrintf("    ENDING TIME AVE :");
    dbgPrintf("    ENDING COIN AVE :%04d\n\n", v[0]);
}

void *saveDataCollect(void) {
    memcpy(&saveData.options, &optionData, sizeof(saveData.options));
    memcpy(saveData.dbgOptions, &dbgOptions, sizeof(saveData.dbgOptions));
    return &saveData;
}

/* Number of leading key bytes that agree with the stored (inverted) key. */
static inline int countKeyBytes(int i) {

    for (; i < 16; i++) {
        if (saveData.key[i] != ((saveDataKey[i] ^ 0xFF) & 0xFF)) {
            break;
        }
    }
    return i;
}

void saveDataApply(void *arg0) {
    int i;

    memcpy(&saveData, arg0, sizeof(saveData));
    memcpy(&optionData, &saveData.options, sizeof(saveData.options));
    memcpy(&dbgOptions, saveData.dbgOptions, sizeof(saveData.dbgOptions));
    i = 0;
    saveData.dirty = i;
    optionsApply(&optionData);
    saveDataInitHeader(&dbgOptions);
    dbgOptions.debug = i;
    i = countKeyBytes(i);
    if (i == 16) {
        dbgOptions.debug = 1;
    }
    for (i = 0; i < 16; i++) {
        saveData.key[i] = 0;
    }
}
