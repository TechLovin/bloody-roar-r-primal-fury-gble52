/* 0x80036D40-0x800393D8. Original file name unknown; boundaries from constant pools. */
#include "common.h"
#include "auto/text_8000709C.h"
#include "auto/text_80007778.h"
#include "auto/text_800086DC.h"
#include "auto/text_8000984C.h"
#include "auto/text_8000A300.h"
#include "auto/text_80022F58.h"
#include "auto/text_80036D40.h"
#include "auto/text_8008DFB4.h"
#include "sysdolphin/baselib/controller.h"
#include "sysdolphin/baselib/gobj.h"
#include "stdio.h"
#include "string.h"



/* The debug menus. result goes to sysWork.menuResult at the end. */
typedef struct GameMenuSide {
    /* 0x0 */ s16 type;
    /* 0x2 */ s16 body;
    /* 0x4 */ s16 life;
    /* 0x6 */ s16 cpu;
    /* 0x8 */ s16 mode;
    /* 0xA */ s16 kids;
} GameMenuSide;

typedef struct DbgGameMenu {
    /* 0x00 */ DbgMenu menu;
    /* 0x1C */ s32 state;
    /* 0x20 */ s32 page;
    /* 0x24 */ s32 result;
    /* 0x28 */ GameMenuSide sides[4];
    /* 0x58 */ s16 stage;
    /* 0x5A */ s16 difficulty;
    /* 0x5C */ s16 roundTime;
    /* 0x5E */ s16 winsNeeded;
    /* 0x60 */ s16 sound;
    /* 0x62 */ s16 walls;
    /* 0x64 */ s16 blood;
    /* 0x66 */ s16 escapeKey;
    /* 0x68 */ s16 escapeTime;
    /* 0x6A */ s16 escapeAuto;
    /* 0x6C */ s16 escapeCancel;
    /* 0x6E */ s16 hyperCancel;
    /* 0x70 */ s16 teamSize;
    /* 0x72 */ s16 rumble;
    /* 0x74 */ s16 stageMax;
    /* 0x76 */ s16 debug;
} DbgGameMenu; /* size 0x78 */

typedef struct DbgViewerMenu {
    /* 0x00 */ DbgMenu menu;
    /* 0x1C */ s32 state;
    /* 0x20 */ s32 page;
    /* 0x24 */ s32 result;
    /* 0x28 */ s16 dir; /* index into assetDirNames; printed as CLASS */
    /* 0x2A */ s16 type;
    /* 0x2C */ s16 no;
    /* 0x2E */ s16 body;
    /* 0x30 */ s16 motionType;
} DbgViewerMenu; /* size 0x34 */

typedef struct DbgPadMenu {
    /* 0x00 */ DbgMenu menu;
    /* 0x1C */ s32 state;
    /* 0x20 */ s32 page;
    /* 0x24 */ s32 result;
    /* 0x28 */ s16 repeatStart;
    /* 0x2A */ s16 repeatInterval;
    /* 0x2C */ s16 adcType;
    /* 0x2E */ s16 adcTh;
    /* 0x30 */ s16 adcAngle;
    /* 0x32 */ s16 stickType;
    /* 0x34 */ s16 stickShift;
    /* 0x36 */ s16 stickMax;
    /* 0x38 */ s16 stickMin;
    /* 0x3A */ s16 stickScale;
    /* 0x3C */ s16 unk3C;
    /* 0x3E */ s16 unk3E;
    /* 0x40 */ s16 unk40;
    /* 0x42 */ s16 unk42;
    /* 0x44 */ s16 lrShift;
    /* 0x46 */ s16 lrMax;
    /* 0x48 */ s16 lrMin;
    /* 0x4A */ s16 lrScale;
    /* 0x4C */ s16 crossDir;
} DbgPadMenu; /* size 0x50 */

s32 dbgGameMenu(DbgGameMenu *p, u32 msg);
s32 dbgGameMenu0(DbgGameMenu *p, u16 item);
s32 dbgGameMenu1(DbgGameMenu *p, u16 item);
s32 dbgViewerMenu(DbgViewerMenu *p, u32 msg);
s32 dbgViewerMenuItem(DbgViewerMenu *p, u16 item);
s32 dbgPadMenu(DbgPadMenu *p, u32 msg);
s32 dbgPadMenuItem(DbgPadMenu *p, u16 item);

/* Names of the asset directories and, for characters, of the directories in them. */
static char *assetDirNames[6] = {
    "cmn", "chr", "stg", "mot", "game", "etc",
};
static char *assetChrNames[18] = {
    "cmn", "ali", "bak", "bus", "chr", "fan", "gad", "gan", "jen", "koh", "lon", "mar",
    "she", "stu", "uli", "ura", "xio", "yug",
};

/* texts of the game menu */
static char *dbgBodyNames[11] = {
    " 1P", " 2P", " 3P", " 4P", " 5P", " 6P", " 7P", " 8P", " 9P", "10P", "ETC",
};
static char *dbgModeNames[8] = {
    "---", "--G", "-M-", "-MG", "B--", "B-G", "BM-", "BMG",
};
static char *dbgKidsNames[8] = {
    "---", "--D", "-T-", "-TD", "U--", "U-D", "UT-", "UTD",
};

void assetMakePath(char *path, s32 dir, s32 type, s32 body, s32 no, char *ext) {
    switch (dir) {
    case 0:
        sprintf(path, "cmn/%02d%02d", (body + (no / 100)) % 100, no % 100);
        break;
    case 4:
        sprintf(path, "game/%02d%02d", (body + (no / 100)) % 100, no % 100);
        break;
    case 1:
        if (type < 0x12) {
            sprintf(path, "chr/%s", assetChrNames[type]);
        } else {
            sprintf(path, "chr/%03d", type);
        }
        break;
    case 2:
        if (type == 0) {
            sprintf(path, "stg/cmn");
        } else {
            sprintf(path, "stg/%03d", type);
        }
        break;
    case 3:
        if (type < 0x12) {
            sprintf(path, "chr/%s", assetChrNames[type]);
        } else {
            sprintf(path, "chr/%03d", type);
        }
        break;
    }
    if (dir != 0 && dir != 4) {
        sprintf(path + 7, "/%02d%02d", (body + (no / 100)) % 100, no % 100);
    }
    if (ext != 0) {
        strcat(path, ext);
    }
}

void packMakePath(char *buf, int mode, int idx, int a, int b, char *name) {
    switch (mode) {
    case 0:
        sprintf(buf, "fpack/cmn%02d%02d", (a + b / 100) % 100, b % 100);
        break;
    case 4:
        sprintf(buf, "fpack/game%02d%02d", (a + b / 100) % 100, b % 100);
        break;
    case 1:
        if (idx < 0x12) {
            sprintf(buf, "fpack/chr/%s", assetChrNames[idx]);
        } else {
            sprintf(buf, "fpack/chr/%03d");
        }
        break;
    case 2:
        if (idx == 0) {
            sprintf(buf, "fpack/stg/cmn");
        } else {
            sprintf(buf, "fpack/stg/%03d");
        }
        break;
    case 3:
        if (idx < 0x12) {
            sprintf(buf, "fpack/chr/%s", assetChrNames[idx]);
        } else {
            sprintf(buf, "fpack/chr/%03d");
        }
        break;
    }
    if (mode != 0 && mode != 4) {
        sprintf(buf + 0xD, "%02d%02d", (a + b / 100) % 100, b % 100);
    }
    if (name != 0) {
        strcat(buf, name);
        return;
    }
    strcat(buf, ".fpk");
}

void dbgInitGameMenu(s32 stage, s32 type1, s32 type2) {
    dbgOptions.type[0] = type1;
    dbgOptions.body[0] = 0;
    dbgOptions.life[0] = 0x64;
    dbgOptions.cpu[0] = 0;
    dbgOptions.chrFlags[0] = 1;
    dbgOptions.type[1] = type2;
    dbgOptions.body[1] = 0;
    dbgOptions.life[1] = 0x64;
    dbgOptions.cpu[1] = 0;
    dbgOptions.chrFlags[1] = 0;
    dbgOptions.type[2] = 0;
    dbgOptions.body[2] = 0;
    dbgOptions.life[2] = 0x64;
    dbgOptions.cpu[2] = 0;
    dbgOptions.chrFlags[2] = 1;
    dbgOptions.type[3] = 0;
    dbgOptions.body[3] = 0;
    dbgOptions.life[3] = 0x64;
    dbgOptions.cpu[3] = 0;
    dbgOptions.chrFlags[3] = 1;
    dbgOptions.unk2C = 0;
    dbgOptions.stageTouch = 0;
    dbgOptions.stage = stage;
    dbgOptions.difficulty = 0x80;
    dbgOptions.escapeKey = 0xD;
    dbgOptions.escapeTime = 0xA;
    dbgOptions.escapeAuto = 0xC;
    dbgOptions.escapeCancel = 8;
    dbgOptions.hyperCancel = 0xA;
}

s32 dbgRunGameMenu(s32 page) {
    DbgGameMenu s;

    s.state = 0;
    s.page = page;
    frameInit(0);
    frameLoopBegin();
    sysWork.result = 0;
    sysWork.unk50 = 0;
    while (sysWork.result >= 0) {
        sysWork.padCount = frameWait();
        while (sysWork.padCount != 0) {
            padUpdate();
            dbgGameMenu(&s, 0);
            taskRunLists(0, 5);
            HSD_GObj_RunProcs();
            taskRunLists(5, 0x19);
            sysWork.padCount = sysWork.padCount - 1;
        }
        frameDraw();
    }
    frameLoopEnd();
    frameExit();
    return sysWork.result;
}

s32 dbgGameMenu(DbgGameMenu *p, u32 msg) {
    DbgMenu *menu = &p->menu;
    if (msg != 0) {
        return 0;
    }
    switch (p->state) {
    case 0:
        p->result = 0;
        if (p->page == 0) {
            dbgMenuInit(menu, (void *) ((s32)dbgGameMenu0), 0xC);
        } else {
            dbgMenuInit(menu, (void *) ((s32)dbgGameMenu1), 0x10);
        }
        p->sides[0].type = dbgOptions.type[0];
        p->sides[0].body = dbgOptions.body[0];
        p->sides[0].life = dbgOptions.life[0];
        p->sides[0].cpu = dbgOptions.cpu[0];
        p->sides[0].mode = dbgOptions.chrFlags[0] & 7;
        p->sides[0].kids = (dbgOptions.chrFlags[0] >> 4) & 7;
        p->sides[1].type = dbgOptions.type[1];
        p->sides[1].body = dbgOptions.body[1];
        p->sides[1].life = dbgOptions.life[1];
        p->sides[1].cpu = dbgOptions.cpu[1];
        p->sides[1].mode = dbgOptions.chrFlags[1] & 7;
        p->sides[1].kids = (dbgOptions.chrFlags[1] >> 4) & 7;
        p->sides[2].type = dbgOptions.type[2];
        p->sides[2].body = dbgOptions.body[2];
        p->sides[2].life = dbgOptions.life[2];
        p->sides[2].cpu = dbgOptions.cpu[2];
        p->sides[2].mode = dbgOptions.chrFlags[2] & 7;
        p->sides[2].kids = (dbgOptions.chrFlags[2] >> 4) & 7;
        p->sides[3].type = dbgOptions.type[3];
        p->sides[3].body = dbgOptions.body[3];
        p->sides[3].life = dbgOptions.life[3];
        p->sides[3].cpu = dbgOptions.cpu[3];
        p->sides[3].mode = dbgOptions.chrFlags[3] & 7;
        p->sides[3].kids = (dbgOptions.chrFlags[3] >> 4) & 7;
        p->stage = dbgOptions.stage;
        p->difficulty = dbgOptions.difficulty;
        p->roundTime = optionData.roundTime;
        p->winsNeeded = optionData.winsNeeded;
        p->sound = optionData.sound;
        p->walls = optionData.walls;
        p->blood = optionData.blood;
        p->escapeKey = dbgOptions.escapeKey;
        p->escapeTime = dbgOptions.escapeTime;
        p->escapeAuto = dbgOptions.escapeAuto;
        p->escapeCancel = dbgOptions.escapeCancel;
        p->hyperCancel = dbgOptions.hyperCancel;
        p->teamSize = optionData.teamSize;
        p->rumble = optionData.rumble[0];
        p->stageMax = (s16) gameWork.opponentCount;
        p->debug = dbgOptions.debug;
        optionData.pauseOn = 1;
        p->state = p->state + 1;
        break;
    case 1:
        if (p->page == 0) {
            dbgMenuRun(menu);
        } else {
            dbgMenuRun(menu);
        }
        if (padAll.pressed & 0x1000) {
            sndRequest(0x300, 6, 0x7F00, 0);
            p->state = 0xF0;
            p->result = 0;
        }
        break;
    case 0xF0:
        if (p->result == 0) {
            dbgOptions.type[0] = p->sides[0].type;
            dbgOptions.body[0] = p->sides[0].body;
            dbgOptions.life[0] = p->sides[0].life;
            dbgOptions.cpu[0] = p->sides[0].cpu;
            dbgOptions.chrFlags[0] = p->sides[0].mode | (p->sides[0].kids << 4);
            dbgOptions.type[1] = p->sides[1].type;
            dbgOptions.body[1] = p->sides[1].body;
            dbgOptions.life[1] = p->sides[1].life;
            dbgOptions.cpu[1] = p->sides[1].cpu;
            dbgOptions.chrFlags[1] = p->sides[1].mode | (p->sides[1].kids << 4);
            dbgOptions.type[2] = p->sides[2].type;
            dbgOptions.body[2] = p->sides[2].body;
            dbgOptions.life[2] = p->sides[2].life;
            dbgOptions.cpu[2] = p->sides[2].cpu;
            dbgOptions.chrFlags[2] = p->sides[2].mode | (p->sides[2].kids << 4);
            dbgOptions.type[3] = p->sides[3].type;
            dbgOptions.body[3] = p->sides[3].body;
            dbgOptions.life[3] = p->sides[3].life;
            dbgOptions.cpu[3] = p->sides[3].cpu;
            dbgOptions.chrFlags[3] = p->sides[3].mode | (p->sides[3].kids << 4);
            dbgOptions.stage = p->stage;
            dbgOptions.difficulty = p->difficulty;
            optionData.roundTime = p->roundTime;
            optionData.winsNeeded = p->winsNeeded;
            optionData.sound = p->sound;
            optionData.walls = p->walls;
            optionData.blood = p->blood;
            dbgOptions.escapeKey = p->escapeKey;
            dbgOptions.escapeTime = p->escapeTime;
            dbgOptions.escapeAuto = p->escapeAuto;
            dbgOptions.escapeCancel = p->escapeCancel;
            dbgOptions.hyperCancel = p->hyperCancel;
            optionData.teamSize = p->teamSize;
            optionData.rumble[0] = p->rumble;
            gameWork.opponentCount = p->stageMax;
            gameApplyOptions(&optionData);
            gameApplyDebugMenu(&dbgOptions);
        }
        p->state = p->state + 1;
    case 0xF1:
        p->state = -1;
        sysWork.menuResult = p->result;
        sysWork.result = -1;
        break;
    }
    return 0;
}

s32 dbgGameMenu0(DbgGameMenu *p, u16 item) {
    switch (item) {
    case 0x100: dbgPrintf("    GAME MENU 0\n\n"); break;
    case 0x1FF: break;
    case 0x01: menuAdjustValue(&p->sides[0].type, 0, 0x11, 1); break;
    case 0x101: dbgPrintf("1PTYPE %s\n", assetChrNames[p->sides[0].type]); break;
    case 0x02: menuAdjustValue(&p->sides[0].body, 0, 0xA, 1); break;
    case 0x102: dbgPrintf("1PBODY %s\n", dbgBodyNames[p->sides[0].body]); break;
    case 0x03: menuAdjustValue(&p->sides[0].life, 0, 0xC8, 1); break;
    case 0x103: dbgPrintf("1PLIFE %3d\n", p->sides[0].life); break;
    case 0x04: menuAdjustValue(&p->sides[0].cpu, 0, 0x63, 1); break;
    case 0x104: dbgPrintf("1P CPU %3x\n", p->sides[0].cpu); break;
    case 0x05: menuAdjustValue(&p->sides[0].mode, 0, 7, 1); break;
    case 0x105: dbgPrintf("1PMODE %s\n", dbgModeNames[p->sides[0].mode]); break;
    case 0x06: menuAdjustValue(&p->sides[0].kids, 0, 7, 1); break;
    case 0x106: dbgPrintf("1PKIDS %s\n", dbgKidsNames[p->sides[0].kids]); dbgPrintf("\n"); break;
    case 0x07: menuAdjustValue(&p->sides[1].type, 0, 0x11, 1); break;
    case 0x107: dbgPrintf("2PTYPE %s\n", assetChrNames[p->sides[1].type]); break;
    case 0x08: menuAdjustValue(&p->sides[1].body, 0, 0xA, 1); break;
    case 0x108: dbgPrintf("2PBODY %s\n", dbgBodyNames[p->sides[1].body]); break;
    case 0x09: menuAdjustValue(&p->sides[1].life, 0, 0xC8, 1); break;
    case 0x109: dbgPrintf("2PLIFE %3d\n", p->sides[1].life); break;
    case 0x0A: menuAdjustValue(&p->sides[1].cpu, 0, 0x63, 1); break;
    case 0x10A: dbgPrintf("2P CPU %3x\n", p->sides[1].cpu); break;
    case 0x0B: menuAdjustValue(&p->sides[1].mode, 0, 7, 1); break;
    case 0x10B: dbgPrintf("2PMODE %s\n", dbgModeNames[p->sides[1].mode]); break;
    case 0x0C: menuAdjustValue(&p->sides[1].kids, 0, 7, 1); break;
    case 0x10C: dbgPrintf("2PKIDS %s\n", dbgKidsNames[p->sides[1].kids]); dbgPrintf("\n"); break;
    case 0x0D: menuAdjustValue(&p->sides[2].type, 0, 0x11, 1); break;
    case 0x10D: dbgPrintf("3PTYPE %s\n", assetChrNames[p->sides[2].type]); break;
    case 0x0E: menuAdjustValue(&p->sides[2].body, 0, 0xA, 1); break;
    case 0x10E: dbgPrintf("3PBODY %s\n", dbgBodyNames[p->sides[2].body]); break;
    case 0x0F: menuAdjustValue(&p->sides[2].life, 0, 0xC8, 1); break;
    case 0x10F: dbgPrintf("3PLIFE %3d\n", p->sides[2].life); break;
    case 0x10: menuAdjustValue(&p->sides[2].cpu, 0, 0x63, 1); break;
    case 0x110: dbgPrintf("3P CPU %3x\n", p->sides[2].cpu); break;
    case 0x11: menuAdjustValue(&p->sides[2].mode, 0, 7, 1); break;
    case 0x111: dbgPrintf("3PMODE %s\n", dbgModeNames[p->sides[2].mode]); break;
    case 0x12: menuAdjustValue(&p->sides[2].kids, 0, 7, 1); break;
    case 0x112: dbgPrintf("3PKIDS %s\n", dbgKidsNames[p->sides[2].kids]); dbgPrintf("\n"); break;
    case 0x13: menuAdjustValue(&p->sides[3].type, 0, 0x11, 1); break;
    case 0x113: dbgPrintf("4PTYPE %s\n", assetChrNames[p->sides[3].type]); break;
    case 0x14: menuAdjustValue(&p->sides[3].body, 0, 0xA, 1); break;
    case 0x114: dbgPrintf("4PBODY %s\n", dbgBodyNames[p->sides[3].body]); break;
    case 0x15: menuAdjustValue(&p->sides[3].life, 0, 0xC8, 1); break;
    case 0x115: dbgPrintf("4PLIFE %3d\n", p->sides[3].life); break;
    case 0x16: menuAdjustValue(&p->sides[3].cpu, 0, 0x63, 1); break;
    case 0x116: dbgPrintf("4P CPU %3x\n", p->sides[3].cpu); break;
    case 0x17: menuAdjustValue(&p->sides[3].mode, 0, 7, 1); break;
    case 0x117: dbgPrintf("4PMODE %s\n", dbgModeNames[p->sides[3].mode]); break;
    case 0x18: menuAdjustValue(&p->sides[3].kids, 0, 7, 1); break;
    case 0x118: dbgPrintf("4PKIDS %s\n", dbgKidsNames[p->sides[3].kids]); dbgPrintf("\n"); break;
    default: return 1;
    }
    return 0;
}

s32 dbgGameMenu1(DbgGameMenu *p, u16 item) {
    s32 result = 0; /* GUESS: takes the 4 bytes of frame the original has */
    switch (item) {
    case 0x100:
        dbgPrintf("    GAME MENU 1\n\n");
        break;
    case 1:
        menuAdjustValue(&p->stage, 0, 99, 1);
        break;
    case 0x101:
        dbgPrintf("STAGE  %3d\n", p->stage);
        break;
    case 2:
        menuAdjustValue(&p->difficulty, 0, 255, 1);
        break;
    case 0x102:
        dbgPrintf("DIFFIC  %2x\n", p->difficulty);
        break;
    case 3:
        menuAdjustValue(&p->roundTime, 0, 6, 1);
        break;
    case 0x103:
        dbgPrintf("TIME    ");
        switch (p->roundTime) {
        case 0: dbgPrintf("20sec\n"); break;
        case 1: dbgPrintf("40sec\n"); break;
        case 2: dbgPrintf("60sec\n"); break;
        case 3: dbgPrintf("90sec\n"); break;
        case 4: dbgPrintf("-----\n"); break;
        case 5: dbgPrintf(" 1sec\n"); break;
        case 6: dbgPrintf("-----\n"); break;
        }
        break;
    case 4:
        menuAdjustValue(&p->winsNeeded, 0, 99, 1);
        break;
    case 0x104:
        dbgPrintf("ROUND  %3d\n", p->winsNeeded);
        break;
    case 5:
        menuAdjustValue(&p->sound, 0, 3, 1);
        break;
    case 0x105:
        dbgPrintf("SOUND   ");
        switch (p->sound) {
        case 0: dbgPrintf("SE:OFF BGM:OFF\n"); break;
        case 1: dbgPrintf("SE: ON BGM:OFF\n"); break;
        case 2: dbgPrintf("SE:OFF BGM: ON\n"); break;
        case 3: dbgPrintf("SE: ON BGM: ON\n"); break;
        }
        break;
    case 6:
        menuAdjustValue(&p->walls, 0, 7, 1);
        break;
    case 0x106:
        dbgPrintf("WALL    ");
        switch (p->walls) {
        case 0: dbgPrintf("ON FINAL\n"); break;
        case 1: dbgPrintf("ON HP MAX\n"); break;
        case 2: dbgPrintf("ON HP MIN\n"); break;
        case 3: dbgPrintf("OFF \n"); break;
        case 4: dbgPrintf("ON FINAL TEMAE\n"); break;
        case 5: dbgPrintf("ON FINAL TEMAE2\n"); break;
        case 6: dbgPrintf("ALLOFF\n"); break;
        case 7: dbgPrintf("NOBREAK\n"); break;
        }
        break;
    case 7:
        menuAdjustValue(&p->blood, 0, 255, 1);
        break;
    case 0x107:
        dbgPrintf("BLOOD   %02x\n", p->blood);
        dbgPrintf("\n", p->blood);
        break;
    case 8:
        menuAdjustValue(&p->escapeKey, 0, 255, 1);
        break;
    case 0x108:
        dbgPrintf("ESCAPE KEY    %d\n", p->escapeKey);
        break;
    case 9:
        menuAdjustValue(&p->escapeTime, 0, 255, 1);
        break;
    case 0x109:
        dbgPrintf("ESCAPE TIME   %d\n", p->escapeTime);
        break;
    case 10:
        menuAdjustValue(&p->escapeAuto, 0, 255, 1);
        break;
    case 0x10a:
        dbgPrintf("ESCAPE AUTO   %d\n", p->escapeAuto);
        break;
    case 11:
        menuAdjustValue(&p->escapeCancel, 0, 255, 1);
        break;
    case 0x10b:
        dbgPrintf("ESCAPE CANCEL %d\n", p->escapeCancel);
        break;
    case 12:
        menuAdjustValue(&p->hyperCancel, 0, 255, 1);
        break;
    case 0x10c:
        dbgPrintf("HYPER CANCEL  %d\n", p->hyperCancel);
        dbgPrintf("\n");
        break;
    case 13:
        menuAdjustValue(&p->teamSize, 0, 99, 1);
        break;
    case 0x10d:
        dbgPrintf("TEAM ROUND    %d\n", p->teamSize);
        break;
    case 14:
        if (menuAdjustValue(&p->rumble, 0, 1, 1) != 0) {
            if (p->rumble == 0) {
                padRumbleSet(0, 0);
            } else {
                padRumbleSet(0, 3);
            }
        }
        break;
    case 0x10e:
        dbgPrintf("VIBRATION     %d\n", p->rumble);
        dbgPrintf("\n");
        break;
    case 15:
        menuAdjustValue(&p->stageMax, 0, 99, 1);
        break;
    case 0x10f:
        dbgPrintf("STG MAX       %d\n", p->stageMax);
        break;
    case 16:
        if (menuAdjustValue(&p->debug, 0, 99, 1) != 0) {
            dbgOptions.debug = p->debug;
        }
        break;
    case 0x110:
        dbgPrintf("DEBUG         %d\n", p->debug);
        break;
    case 0x1ff:
        break;
    default:
        return 1;
    }
    return result;
}

void dbgInitViewerMenu(s32 unused0) {
    dbgOptions.viewDir = 1;
    dbgOptions.viewType = 1;
    dbgOptions.viewNo = 0;
    dbgOptions.viewBody = 0;
    dbgOptions.viewMotionType = 1;
}

s32 dbgRunViewerMenu(s32 page) {
    DbgViewerMenu s;

    s.state = 0;
    s.page = page;
    frameInit(0);
    frameLoopBegin();
    sysWork.result = 0;
    sysWork.unk50 = 0;
    while (sysWork.result >= 0) {
        sysWork.padCount = frameWait();
        while (sysWork.padCount != 0) {
            padUpdate();
            dbgViewerMenu(&s, 0);
            taskRunLists(0, 5);
            HSD_GObj_RunProcs();
            taskRunLists(5, 0x19);
            sysWork.padCount = sysWork.padCount - 1;
        }
        frameDraw();
    }
    frameLoopEnd();
    frameExit();
    return sysWork.result;
}

s32 dbgViewerMenu(DbgViewerMenu *p, u32 msg) {
    DbgMenu *menu = &p->menu;
    if (msg != 0) {
        return 0;
    }
    switch (p->state) {
    case 0:
        p->result = 0;
        switch (p->page) {
        case 0:
            dbgMenuInit(menu, (void *) ((s32)dbgViewerMenuItem), 4);
            break;
        case 1:
            dbgMenuInit(menu, (void *) ((s32)dbgViewerMenuItem), 5);
            break;
        case 2:
            dbgMenuInit(menu, (void *) ((s32)dbgViewerMenuItem), 4);
            break;
        }
        p->dir = dbgOptions.viewDir;
        p->type = dbgOptions.viewType;
        p->no = dbgOptions.viewNo;
        p->body = dbgOptions.viewBody;
        p->motionType = dbgOptions.viewMotionType;
        p->state = p->state + 1;
        break;
    case 1:
        dbgMenuRun(menu);
        if (padAll.pressed & 0x1000) {
            sndRequest(0x300, 6, 0x7F00, 0);
            p->state = 0xF0;
            p->result = 0;
        }
        break;
    case 0xF0:
        if (p->result == 0) {
            dbgOptions.viewDir = p->dir;
            dbgOptions.viewType = p->type;
            dbgOptions.viewNo = p->no;
            dbgOptions.viewBody = p->body;
            dbgOptions.viewMotionType = p->motionType;
        }
        p->state = p->state + 1;
    case 0xF1:
        p->state = -1;
        sysWork.menuResult = p->result;
        sysWork.result = -1;
        break;
    }
    return 0;
}

s32 dbgViewerMenuItem(DbgViewerMenu *p, u16 item) {
    char buf[264];
    s32 v;
    switch (item) {
    case 0x100:
        dbgPrintf("    VIEWER MENU\n\n");
        break;
    case 1:
        menuAdjustValue(&p->dir, 0, 4, 1);
        break;
    case 0x101:
        dbgPrintf("CLASS %s\n", assetDirNames[p->dir]);
        break;
    case 2:
        if (menuAdjustValue(&p->type, 0, 0x63, 1)) {
            p->motionType = p->type;
        }
        break;
    case 0x102:
        dbgPrintf("TYPE  ");
        switch (p->dir) {
        case 0:
        case 4:
            v = p->type;
            dbgPrintf("%03d\n", v);
            break;
        case 1:
            v = p->type;
            if (v < 0x12) {
                dbgPrintf("%s\n", assetChrNames[v]);
            } else {
                dbgPrintf("%03d\n", v);
            }
            break;
        case 2:
            v = p->type;
            if ((s16)v == 0) {
                dbgPrintf("CMN\n");
            } else {
                dbgPrintf("%03d\n", v);
            }
            break;
        case 3:
            v = p->type;
            if (v < 0x12) {
                dbgPrintf("%s\n", assetChrNames[v]);
            } else {
                dbgPrintf("%03d\n", v);
            }
            break;
        }
        break;
    case 3:
        menuAdjustValue(&p->body, 0, 0x63, 1);
        break;
    case 0x103:
        switch (p->dir) {
        case 1:
            dbgPrintf("BODY  %s\n", dbgBodyNames[p->body]);
            break;
        case 0:
        case 2:
        case 3:
        case 4:
        default:
            dbgPrintf("BODY   %02d\n", p->body);
            break;
        }
        break;
    case 4:
        menuAdjustNumber(&p->no, 0, 0x3e7, 1);
        break;
    case 0x104:
        dbgPrintf("NO    %03d\n", p->no);
        dbgPrintf("\n");
        break;
    case 5:
        menuAdjustValue(&p->motionType, 0, 0x63, 1);
        break;
    case 0x105:
        dbgPrintf("MTYPE ");
        v = p->motionType;
        if (v < 0x12) {
            dbgPrintf("%s\n", assetChrNames[v]);
        } else {
            dbgPrintf("%03d\n", v);
        }
        break;
    case 0x1ff:
        assetMakePath(buf, p->dir, p->type, p->body, p->no, "");
        dbgPrintf("\n    FILE NAME : %s\n\n", buf);
        break;
    default:
        return 1;
    }
    return 0;
}

s32 dbgRunPadMenu(s32 page) {
    DbgPadMenu s;

    s.state = 0;
    s.page = page;
    frameInit(0);
    frameLoopBegin();
    sysWork.result = 0;
    sysWork.unk50 = 0;
    while (sysWork.result >= 0) {
        sysWork.padCount = frameWait();
        while (sysWork.padCount != 0) {
            padUpdate();
            dbgPadMenu(&s, 0);
            taskRunLists(0, 5);
            HSD_GObj_RunProcs();
            taskRunLists(5, 0x19);
            sysWork.padCount = sysWork.padCount - 1;
        }
        frameDraw();
    }
    frameLoopEnd();
    frameExit();
    return sysWork.result;
}

s32 dbgPadMenu(DbgPadMenu *p, u32 msg) {
    f32 f;
    DbgMenu *menu = &p->menu;
    if (msg != 0) {
        return 0;
    }
    switch (p->state) {
    case 0:
        p->result = 0;
        dbgMenuInit(menu, (void *) ((s32)dbgPadMenuItem), 0xF);
        p->repeatStart = padConfig.repeatStart;
        p->repeatInterval = padConfig.repeatInterval;
        p->adcType = padConfig.adcType;
        p->adcTh = padConfig.adcTh;
        f = 57.295776f * padConfig.adcAngle;
        p->adcAngle = (f > 0.0f) ? (s32)(f + 0.5f) : (s32)(f - 0.5f);
        p->stickType = padConfig.stickType;
        p->stickShift = padConfig.stickShift;
        p->stickMax = (s8)padConfig.stickMax;
        p->stickMin = (s8)padConfig.stickMin;
        p->stickScale = (s8)padConfig.scaleStick;
        p->unk3C = padConfig.unk15;
        p->unk3E = padConfig.unk16;
        p->unk40 = padConfig.unk17;
        p->unk42 = padConfig.unk18;
        p->lrShift = padConfig.triggerShift;
        p->lrMax = padConfig.triggerMax;
        p->lrMin = padConfig.triggerMin;
        p->lrScale = padConfig.scaleTrigger;
        p->crossDir = padConfig.crossDir;
        p->state += 1;
        break;
    case 1:
        dbgMenuRun(menu);
        if (padAll.pressed & 0x1000) {
            sndRequest(0x300, 6, 0x7F00, 0);
            p->state = 0xF0;
            p->result = 0;
        }
        break;
    case 0xF0:
        padSetDefaultConfig(&padConfig);
        p->state += 1;
    case 0xF1:
        p->state = -1;
        sysWork.menuResult = p->result;
        sysWork.result = -1;
        break;
    }
    return 0;
}

s32 dbgPadMenuItem(DbgPadMenu *menu, u16 item) {
    u8 *p;
    s32 i;
    u8 e, a, b, c, d;
    switch (item) {
    case 0x100:
        dbgPrintf("    PADCONFIG MENU\n\n");
        break;
    case 1:
        if (menuAdjustValue(&menu->repeatStart, 0, 0xFF, 1)) {
            padConfig.repeatStart = menu->repeatStart;
            padSetConfig(&padConfig);
        }
        break;
    case 0x101:
        dbgPrintf("REPEAT_START    %d\n", menu->repeatStart);
        break;
    case 2:
        if (menuAdjustValue(&menu->repeatInterval, 0, 0xFF, 1)) {
            padConfig.repeatInterval = menu->repeatInterval;
            padSetConfig(&padConfig);
        }
        break;
    case 0x102:
        dbgPrintf("REPEAT_INTERVAL %d\n", menu->repeatInterval);
        dbgPrintf("\n");
        break;
    case 3:
        if (menuAdjustValue(&menu->adcType, 0, 0xFF, 1)) {
            padConfig.adcType = menu->adcType;
            padSetConfig(&padConfig);
        }
        break;
    case 0x103:
        dbgPrintf("ADC_TYPE        %d\n", menu->adcType);
        break;
    case 4:
        if (menuAdjustValue(&menu->adcTh, 0, 0xFF, 1)) {
            padConfig.adcTh = menu->adcTh;
            padSetConfig(&padConfig);
        }
        break;
    case 0x104:
        dbgPrintf("ADC_TH          %d\n", menu->adcTh);
        break;
    case 5:
        if (menuAdjustValue(&menu->adcAngle, 0, 0xFF, 1)) {
            f32 t = menu->adcAngle;
            padConfig.adcAngle = 0.017453292f * t;
            padSetConfig(&padConfig);
        }
        break;
    case 0x105:
        dbgPrintf("ADC_ANGLE       %d\n", menu->adcAngle);
        dbgPrintf("\n");
        break;
    case 6:
        if (menuAdjustValue(&menu->stickType, 0, 0xFF, 1)) {
            padConfig.stickType = menu->stickType;
            padSetConfig(&padConfig);
        }
        break;
    case 0x106:
        dbgPrintf("STICK_TYPE      %d\n", menu->stickType);
        break;
    case 7:
        if (menuAdjustValue(&menu->stickShift, 0, 0xFF, 1)) {
            padConfig.stickShift = menu->stickShift;
            padSetConfig(&padConfig);
        }
        break;
    case 0x107:
        dbgPrintf("STICK_SHIFT     %d\n", menu->stickShift);
        break;
    case 8:
        if (menuAdjustValue(&menu->stickMax, 0, 0xFF, 1)) {
            padConfig.stickMax = menu->stickMax;
            padSetConfig(&padConfig);
        }
        break;
    case 0x108:
        dbgPrintf("STICK_MAX       %d\n", menu->stickMax);
        break;
    case 9:
        if (menuAdjustValue(&menu->stickMin, 0, 0xFF, 1)) {
            padConfig.stickMin = menu->stickMin;
            padSetConfig(&padConfig);
        }
        break;
    case 0x109:
        dbgPrintf("STICK_MIN       %d\n", menu->stickMin);
        break;
    case 10:
        if (menuAdjustValue(&menu->stickScale, 0, 0xFF, 1)) {
            padConfig.scaleStick = menu->stickScale;
            padSetConfig(&padConfig);
        }
        break;
    case 0x10A:
        dbgPrintf("STICK_SCALE     %d\n", menu->stickScale);
        dbgPrintf("\n");
        break;
    case 11:
        if (menuAdjustValue(&menu->lrShift, 0, 0xFF, 1)) {
            padConfig.triggerShift = menu->lrShift;
            padSetConfig(&padConfig);
        }
        break;
    case 0x10B:
        dbgPrintf("LR_SHIFT        %d\n", menu->lrShift);
        break;
    case 12:
        if (menuAdjustValue(&menu->lrMax, 0, 0xFF, 1)) {
            padConfig.triggerMax = menu->lrMax;
            padSetConfig(&padConfig);
        }
        break;
    case 0x10C:
        dbgPrintf("LR_MAX          %d\n", menu->lrMax);
        break;
    case 13:
        if (menuAdjustValue(&menu->lrMin, 0, 0xFF, 1)) {
            padConfig.triggerMin = menu->lrMin;
            padSetConfig(&padConfig);
        }
        break;
    case 0x10D:
        dbgPrintf("LR_MIN          %d\n", menu->lrMin);
        break;
    case 14:
        if (menuAdjustValue(&menu->lrScale, 0, 0xFF, 1)) {
            padConfig.scaleTrigger = menu->lrScale;
            padSetConfig(&padConfig);
        }
        break;
    case 0x10E:
        dbgPrintf("LR_SCALE        %d\n", menu->lrScale);
        dbgPrintf("\n");
        break;
    case 15:
        if (menuAdjustValue(&menu->crossDir, 0, 0xFF, 1)) {
            padConfig.crossDir = menu->crossDir;
            padSetConfig(&padConfig);
        }
        break;
    case 0x10F:
        dbgPrintf("CROSS_DIR       %d\n", menu->crossDir);
        break;
    case 0x1FF:
        dbgPrintf("\n");
        for (i = 0; i < 4; i++) {
            dbgPrintPad(&padStates[i]);
            p = (u8 *) &HSD_PadCopyStatus[(u8)i];
            e = p[0x18];
            a = p[0x1A];
            b = p[0x1B];
            c = p[0x1C];
            d = p[0x1D];
            dbgPrintf("(%+3d %+3d) ", (s8)e, (s8)p[0x19]);
            dbgPrintf("(%+3d %+3d) ", (s8)a, (s8)b);
            dbgPrintf("%3d %3d\n", c, d);
        }
        break;
    default:
        return 1;
    }
    return 0;
}
