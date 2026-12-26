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

SaveData saveData;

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

void recordEndGame(Player *p, s32 result) {
    SaveData *s = &saveData;
    switch (gameWork.mode) {
    case 2:
        switch (result) {
        case 0:
            if (!(gameWork.unlockFlags & 0x40)) {
                gameWork.unlockFlags = 0;
            }
            return;
        case 1:
            if (!(gameWork.unlockFlags & 0x40)) {
                gameWork.unlockFlags = 0;
            }
            break;
        case 2:
            s->endings += 1;
            s->endingCoins += p->creditCount;
            s->endingTime += p->playTime;
            s->dirty = 1;
            optionData.moviesSeen |= 1 << p->chr;
            gameWork.unlockFlags |= 1;
            if (p->chr == 5) {
                gameWork.unlockFlags |= 0x20;
            }
            break;
        }
        if (p->creditCount == 1) {
            s->oneCoinGames += 1;
        } else if (p->creditCount < 6) {
            s->fewCoinGames += 1;
        } else {
            s->manyCoinGames += 1;
        }
        s->dirty = 1;
        break;
    case 5:
        switch (result) {
        case 0:
            if (!(gameWork.unlockFlags & 0x40)) {
                gameWork.unlockFlags = 0;
            }
            break;
        case 1:
        case 2:
            break;
        }
        break;
    case 6:
        switch (result) {
        case 0:
            if (!(gameWork.unlockFlags & 0x40)) {
                gameWork.unlockFlags = 0;
            }
            break;
        case 1:
            if (!(gameWork.unlockFlags & 0x40)) {
                gameWork.unlockFlags = 0;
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
    CharRecord *p = &saveData.entries[player->chr];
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
            p->humanWins++;
            p->humanFights++;
            p->winsAgainst[player->fighter->enemy->type]++;
        } else {
            p->comWins++;
            p->comFights++;
        }
        p->wins++;
        if (p->maxStreak < player->winStreak) {
            p->maxStreak = player->winStreak;
        }
        saveData.dirty = 1;
        break;
    }
}

void recordAddLoss(Player *player, s32 b) {
    CharRecord *p = &saveData.entries[player->chr];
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
            p->humanFights++;
        } else {
            p->comFights++;
        }
        saveData.dirty = 1;
        break;
    }
}

void recordAddUse(Player *p, s32 b) {
    SaveData *g = &saveData;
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
        g->entries[p->chr].uses++;
        g->dirty = 1;
        break;
    case 8:
    case 9:
        for (i = 0; i < s->teamSize; i++) {
            g->entries[p->members[i]].uses++;
        }
        g->dirty = 1;
        break;
    }
    sum = 0;
    for (i = 1; i < 18; i++) {
        sum += g->entries[i].uses;
    }
    if (!(optionData.unlockedChrs & 4)) {
        if (sum > 0x32) {
            gameWork.unlockFlags |= 2;
            gameWork.unlockFlags |= 0x40;
        }
    } else if (!(optionData.unlockedChrs & 8) && (optionData.unlockedChrs & 4)) {
        if (sum > 0x64) {
            gameWork.unlockFlags |= 4;
            gameWork.unlockFlags |= 0x40;
        }
    } else if (!(optionData.unlockedChrs & 1) && (optionData.unlockedChrs & 8)) {
        if (sum > 0x96) {
            gameWork.unlockFlags |= 8;
            gameWork.unlockFlags |= 0x40;
        }
    } else if (!(optionData.unlockedChrs & 2)) {
        if ((optionData.unlockedChrs & 1) && sum > 0xC8) {
            gameWork.unlockFlags |= 0x10;
            gameWork.unlockFlags |= 0x40;
        }
    }
}

void recordAddTime(s32 phase) {
    saveData.fights++;
    switch (phase) {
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

void saveDataApply(void *src) {
    int i;

    memcpy(&saveData, src, sizeof(saveData));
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
