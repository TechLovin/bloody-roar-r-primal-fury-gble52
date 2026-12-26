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


typedef struct { u8 pad[0x1C]; s32 state; s32 f20; s32 f24; } Fn37358Obj;

#define O_(o) (*(s16 *)((u8 *)arg0 + (o)))

#define A_(o) (dbgOptions[(o) / 2])

typedef struct { s32 w[7]; s32 a; s32 b; s32 tail[3]; } S384B0;
typedef struct { s32 w[7]; s32 a; s32 b; s32 tail[11]; } S38A74;
typedef struct Obj38B48 {
    u8 pad0[0x1C];
    s32 state;
    s32 pad20;
    s32 f24;
    s16 repeatStart, repeatInterval, adcType, adcTh, adcAngle, stickType, stickShift, stickMax, stickMin, stickScale, h3C, h3E, h40, h42, lrShift, lrMax, lrMin, lrScale, crossDir;
} Obj38B48;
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

void assetMakePath(char *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, char *arg5) {
    switch (arg1) {
    case 0:
        sprintf(arg0, "cmn/%02d%02d", (arg3 + (arg4 / 100)) % 100, arg4 % 100);
        break;
    case 4:
        sprintf(arg0, "game/%02d%02d", (arg3 + (arg4 / 100)) % 100, arg4 % 100);
        break;
    case 1:
        if (arg2 < 0x12) {
            sprintf(arg0, "chr/%s", assetChrNames[arg2]);
        } else {
            sprintf(arg0, "chr/%03d");
        }
        break;
    case 2:
        if (arg2 == 0) {
            sprintf(arg0, "stg/cmn");
        } else {
            sprintf(arg0, "stg/%03d");
        }
        break;
    case 3:
        if (arg2 < 0x12) {
            sprintf(arg0, "chr/%s", assetChrNames[arg2]);
        } else {
            sprintf(arg0, "chr/%03d");
        }
        break;
    }
    if (arg1 != 0 && arg1 != 4) {
        sprintf(arg0 + 7, "/%02d%02d", (arg3 + (arg4 / 100)) % 100, arg4 % 100);
    }
    if (arg5 != 0) {
        strcat(arg0, arg5);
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

void dbgInitGameMenu(s32 arg0, s32 arg1, s32 arg2) {
    dbgOptions[0x36 / 2] = arg1;
    dbgOptions[0x3E / 2] = 0;
    dbgOptions[0x46 / 2] = 0x64;
    dbgOptions[0x4E / 2] = 0;
    dbgOptions[0xC / 2] = 1;
    dbgOptions[0x38 / 2] = arg2;
    dbgOptions[0x40 / 2] = 0;
    dbgOptions[0x48 / 2] = 0x64;
    dbgOptions[0x50 / 2] = 0;
    dbgOptions[0xE / 2] = 0;
    dbgOptions[0x3A / 2] = 0;
    dbgOptions[0x42 / 2] = 0;
    dbgOptions[0x4A / 2] = 0x64;
    dbgOptions[0x52 / 2] = 0;
    dbgOptions[0x10 / 2] = 1;
    dbgOptions[0x3C / 2] = 0;
    dbgOptions[0x44 / 2] = 0;
    dbgOptions[0x4C / 2] = 0x64;
    dbgOptions[0x54 / 2] = 0;
    dbgOptions[0x12 / 2] = 1;
    dbgOptions[0x2C / 2] = 0;
    dbgOptions[0x30 / 2] = 0;
    dbgOptions[0x32 / 2] = arg0;
    dbgOptions[0x34 / 2] = 0x80;
    dbgOptions[0x60 / 2] = 0xD;
    dbgOptions[0x62 / 2] = 0xA;
    dbgOptions[0x64 / 2] = 0xC;
    dbgOptions[0x66 / 2] = 8;
    dbgOptions[0x68 / 2] = 0xA;
}

s32 dbgRunGameMenu(s32 arg0) {
    extern void dbgGameMenu(void *, s32);
    struct { s32 w[7]; s32 a; s32 b; s32 tail[21]; } s;

    s.a = 0;
    s.b = arg0;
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

s32 dbgGameMenu(Fn37358Obj *arg0, u32 arg1) {
    void *p = arg0;
    if (arg1 != 0) {
        return 0;
    }
    switch (arg0->state) {
    case 0:
        arg0->f24 = 0;
        if (arg0->f20 == 0) {
            dbgMenuInit(p, (void *) ((s32)dbgGameMenu0), 0xC);
        } else {
            dbgMenuInit(p, (void *) ((s32)dbgGameMenu1), 0x10);
        }
        O_(0x28) = A_(0x36);
        O_(0x2A) = A_(0x3E);
        O_(0x2C) = A_(0x46);
        O_(0x2E) = A_(0x4E);
        O_(0x30) = A_(0xC) & 7;
        O_(0x32) = (A_(0xC) >> 4) & 7;
        O_(0x34) = A_(0x38);
        O_(0x36) = A_(0x40);
        O_(0x38) = A_(0x48);
        O_(0x3A) = A_(0x50);
        O_(0x3C) = A_(0xE) & 7;
        O_(0x3E) = (A_(0xE) >> 4) & 7;
        O_(0x40) = A_(0x3A);
        O_(0x42) = A_(0x42);
        O_(0x44) = A_(0x4A);
        O_(0x46) = A_(0x52);
        O_(0x48) = A_(0x10) & 7;
        O_(0x4A) = (A_(0x10) >> 4) & 7;
        O_(0x4C) = A_(0x3C);
        O_(0x4E) = A_(0x44);
        O_(0x50) = A_(0x4C);
        O_(0x52) = A_(0x54);
        O_(0x54) = A_(0x12) & 7;
        O_(0x56) = (A_(0x12) >> 4) & 7;
        O_(0x58) = A_(0x32);
        O_(0x5A) = A_(0x34);
        O_(0x5C) = optionData.roundTime;
        O_(0x5E) = optionData.winsNeeded;
        O_(0x60) = optionData.sound;
        O_(0x62) = optionData.walls;
        O_(0x64) = optionData.blood;
        O_(0x66) = A_(0x60);
        O_(0x68) = A_(0x62);
        O_(0x6A) = A_(0x64);
        O_(0x6C) = A_(0x66);
        O_(0x6E) = A_(0x68);
        O_(0x70) = optionData.teamSize;
        O_(0x72) = optionData.rumble[0];
        O_(0x74) = (s16)M2C_FIELD(&gameWork, s32 *, 0x40);
        O_(0x76) = A_(0x0);
        optionData.pauseOn = 1;
        arg0->state = arg0->state + 1;
        break;
    case 1:
        if (arg0->f20 == 0) {
            dbgMenuRun(p);
        } else {
            dbgMenuRun(p);
        }
        if (padAll.pressed & 0x1000) {
            sndRequest(0x300, 6, 0x7F00, 0);
            arg0->state = 0xF0;
            arg0->f24 = 0;
        }
        break;
    case 0xF0:
        if (arg0->f24 == 0) {
            A_(0x36) = O_(0x28);
            A_(0x3E) = O_(0x2A);
            A_(0x46) = O_(0x2C);
            A_(0x4E) = O_(0x2E);
            A_(0xC) = O_(0x30) | (O_(0x32) << 4);
            A_(0x38) = O_(0x34);
            A_(0x40) = O_(0x36);
            A_(0x48) = O_(0x38);
            A_(0x50) = O_(0x3A);
            A_(0xE) = O_(0x3C) | (O_(0x3E) << 4);
            A_(0x3A) = O_(0x40);
            A_(0x42) = O_(0x42);
            A_(0x4A) = O_(0x44);
            A_(0x52) = O_(0x46);
            A_(0x10) = O_(0x48) | (O_(0x4A) << 4);
            A_(0x3C) = O_(0x4C);
            A_(0x44) = O_(0x4E);
            A_(0x4C) = O_(0x50);
            A_(0x54) = O_(0x52);
            A_(0x12) = O_(0x54) | (O_(0x56) << 4);
            A_(0x32) = O_(0x58);
            A_(0x34) = O_(0x5A);
            optionData.roundTime = O_(0x5C);
            optionData.winsNeeded = O_(0x5E);
            optionData.sound = O_(0x60);
            optionData.walls = O_(0x62);
            optionData.blood = O_(0x64);
            A_(0x60) = O_(0x66);
            A_(0x62) = O_(0x68);
            A_(0x64) = O_(0x6A);
            A_(0x66) = O_(0x6C);
            A_(0x68) = O_(0x6E);
            optionData.teamSize = O_(0x70);
            optionData.rumble[0] = O_(0x72);
            M2C_FIELD(&gameWork, s32 *, 0x40) = O_(0x74);
            gameApplyOptions(&optionData);
            gameApplyDebugMenu((u8 *)dbgOptions);
        }
        arg0->state = arg0->state + 1;
    case 0xF1:
        arg0->state = -1;
        sysWork.menuResult = arg0->f24;
        sysWork.result = -1;
        break;
    }
    return 0;
}

s32 dbgGameMenu0(void *arg0, u16 arg1) {
    char *p = (char *)arg0;
    switch (arg1) {
    case 0x100: dbgPrintf("    GAME MENU 0\n\n"); break;
    case 0x1FF: break;
    case 0x01: menuAdjustValue((s16 *)(p + 0x28), 0, 0x11, 1); break;
    case 0x101: dbgPrintf("1PTYPE %s\n", assetChrNames[*(s16 *)(p + 0x28)]); break;
    case 0x02: menuAdjustValue((s16 *)(p + 0x2A), 0, 0xA, 1); break;
    case 0x102: dbgPrintf("1PBODY %s\n", dbgBodyNames[*(s16 *)(p + 0x2A)]); break;
    case 0x03: menuAdjustValue((s16 *)(p + 0x2C), 0, 0xC8, 1); break;
    case 0x103: dbgPrintf("1PLIFE %3d\n", *(s16 *)(p + 0x2C)); break;
    case 0x04: menuAdjustValue((s16 *)(p + 0x2E), 0, 0x63, 1); break;
    case 0x104: dbgPrintf("1P CPU %3x\n", *(s16 *)(p + 0x2E)); break;
    case 0x05: menuAdjustValue((s16 *)(p + 0x30), 0, 7, 1); break;
    case 0x105: dbgPrintf("1PMODE %s\n", dbgModeNames[*(s16 *)(p + 0x30)]); break;
    case 0x06: menuAdjustValue((s16 *)(p + 0x32), 0, 7, 1); break;
    case 0x106: dbgPrintf("1PKIDS %s\n", dbgKidsNames[*(s16 *)(p + 0x32)]); dbgPrintf("\n"); break;
    case 0x07: menuAdjustValue((s16 *)(p + 0x34), 0, 0x11, 1); break;
    case 0x107: dbgPrintf("2PTYPE %s\n", assetChrNames[*(s16 *)(p + 0x34)]); break;
    case 0x08: menuAdjustValue((s16 *)(p + 0x36), 0, 0xA, 1); break;
    case 0x108: dbgPrintf("2PBODY %s\n", dbgBodyNames[*(s16 *)(p + 0x36)]); break;
    case 0x09: menuAdjustValue((s16 *)(p + 0x38), 0, 0xC8, 1); break;
    case 0x109: dbgPrintf("2PLIFE %3d\n", *(s16 *)(p + 0x38)); break;
    case 0x0A: menuAdjustValue((s16 *)(p + 0x3A), 0, 0x63, 1); break;
    case 0x10A: dbgPrintf("2P CPU %3x\n", *(s16 *)(p + 0x3A)); break;
    case 0x0B: menuAdjustValue((s16 *)(p + 0x3C), 0, 7, 1); break;
    case 0x10B: dbgPrintf("2PMODE %s\n", dbgModeNames[*(s16 *)(p + 0x3C)]); break;
    case 0x0C: menuAdjustValue((s16 *)(p + 0x3E), 0, 7, 1); break;
    case 0x10C: dbgPrintf("2PKIDS %s\n", dbgKidsNames[*(s16 *)(p + 0x3E)]); dbgPrintf("\n"); break;
    case 0x0D: menuAdjustValue((s16 *)(p + 0x40), 0, 0x11, 1); break;
    case 0x10D: dbgPrintf("3PTYPE %s\n", assetChrNames[*(s16 *)(p + 0x40)]); break;
    case 0x0E: menuAdjustValue((s16 *)(p + 0x42), 0, 0xA, 1); break;
    case 0x10E: dbgPrintf("3PBODY %s\n", dbgBodyNames[*(s16 *)(p + 0x42)]); break;
    case 0x0F: menuAdjustValue((s16 *)(p + 0x44), 0, 0xC8, 1); break;
    case 0x10F: dbgPrintf("3PLIFE %3d\n", *(s16 *)(p + 0x44)); break;
    case 0x10: menuAdjustValue((s16 *)(p + 0x46), 0, 0x63, 1); break;
    case 0x110: dbgPrintf("3P CPU %3x\n", *(s16 *)(p + 0x46)); break;
    case 0x11: menuAdjustValue((s16 *)(p + 0x48), 0, 7, 1); break;
    case 0x111: dbgPrintf("3PMODE %s\n", dbgModeNames[*(s16 *)(p + 0x48)]); break;
    case 0x12: menuAdjustValue((s16 *)(p + 0x4A), 0, 7, 1); break;
    case 0x112: dbgPrintf("3PKIDS %s\n", dbgKidsNames[*(s16 *)(p + 0x4A)]); dbgPrintf("\n"); break;
    case 0x13: menuAdjustValue((s16 *)(p + 0x4C), 0, 0x11, 1); break;
    case 0x113: dbgPrintf("4PTYPE %s\n", assetChrNames[*(s16 *)(p + 0x4C)]); break;
    case 0x14: menuAdjustValue((s16 *)(p + 0x4E), 0, 0xA, 1); break;
    case 0x114: dbgPrintf("4PBODY %s\n", dbgBodyNames[*(s16 *)(p + 0x4E)]); break;
    case 0x15: menuAdjustValue((s16 *)(p + 0x50), 0, 0xC8, 1); break;
    case 0x115: dbgPrintf("4PLIFE %3d\n", *(s16 *)(p + 0x50)); break;
    case 0x16: menuAdjustValue((s16 *)(p + 0x52), 0, 0x63, 1); break;
    case 0x116: dbgPrintf("4P CPU %3x\n", *(s16 *)(p + 0x52)); break;
    case 0x17: menuAdjustValue((s16 *)(p + 0x54), 0, 7, 1); break;
    case 0x117: dbgPrintf("4PMODE %s\n", dbgModeNames[*(s16 *)(p + 0x54)]); break;
    case 0x18: menuAdjustValue((s16 *)(p + 0x56), 0, 7, 1); break;
    case 0x118: dbgPrintf("4PKIDS %s\n", dbgKidsNames[*(s16 *)(p + 0x56)]); dbgPrintf("\n"); break;
    default: return 1;
    }
    return 0;
}

s32 dbgGameMenu1(u8 *arg0, u16 arg1) {
    s16 *p = (s16 *)arg0;
    s32 pad[2];
    switch (arg1) {
    case 0x100:
        dbgPrintf("    GAME MENU 1\n\n");
        break;
    case 1:
        menuAdjustValue(&p[0x58 / 2], 0, 99, 1);
        break;
    case 0x101:
        dbgPrintf("STAGE  %3d\n", p[0x58 / 2]);
        break;
    case 2:
        menuAdjustValue(&p[0x5a / 2], 0, 255, 1);
        break;
    case 0x102:
        dbgPrintf("DIFFIC  %2x\n", p[0x5a / 2]);
        break;
    case 3:
        menuAdjustValue(&p[0x5c / 2], 0, 6, 1);
        break;
    case 0x103:
        dbgPrintf("TIME    ");
        switch (p[0x5c / 2]) {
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
        menuAdjustValue(&p[0x5e / 2], 0, 99, 1);
        break;
    case 0x104:
        dbgPrintf("ROUND  %3d\n", p[0x5e / 2]);
        break;
    case 5:
        menuAdjustValue(&p[0x60 / 2], 0, 3, 1);
        break;
    case 0x105:
        dbgPrintf("SOUND   ");
        switch (p[0x60 / 2]) {
        case 0: dbgPrintf("SE:OFF BGM:OFF\n"); break;
        case 1: dbgPrintf("SE: ON BGM:OFF\n"); break;
        case 2: dbgPrintf("SE:OFF BGM: ON\n"); break;
        case 3: dbgPrintf("SE: ON BGM: ON\n"); break;
        }
        break;
    case 6:
        menuAdjustValue(&p[0x62 / 2], 0, 7, 1);
        break;
    case 0x106:
        dbgPrintf("WALL    ");
        switch (p[0x62 / 2]) {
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
        menuAdjustValue(&p[0x64 / 2], 0, 255, 1);
        break;
    case 0x107:
        dbgPrintf("BLOOD   %02x\n", p[0x64 / 2]);
        dbgPrintf("\n", p[0x64 / 2]);
        break;
    case 8:
        menuAdjustValue(&p[0x66 / 2], 0, 255, 1);
        break;
    case 0x108:
        dbgPrintf("ESCAPE KEY    %d\n", p[0x66 / 2]);
        break;
    case 9:
        menuAdjustValue(&p[0x68 / 2], 0, 255, 1);
        break;
    case 0x109:
        dbgPrintf("ESCAPE TIME   %d\n", p[0x68 / 2]);
        break;
    case 10:
        menuAdjustValue(&p[0x6a / 2], 0, 255, 1);
        break;
    case 0x10a:
        dbgPrintf("ESCAPE AUTO   %d\n", p[0x6a / 2]);
        break;
    case 11:
        menuAdjustValue(&p[0x6c / 2], 0, 255, 1);
        break;
    case 0x10b:
        dbgPrintf("ESCAPE CANCEL %d\n", p[0x6c / 2]);
        break;
    case 12:
        menuAdjustValue(&p[0x6e / 2], 0, 255, 1);
        break;
    case 0x10c:
        dbgPrintf("HYPER CANCEL  %d\n", p[0x6e / 2]);
        dbgPrintf("\n");
        break;
    case 13:
        menuAdjustValue(&p[0x70 / 2], 0, 99, 1);
        break;
    case 0x10d:
        dbgPrintf("TEAM ROUND    %d\n", p[0x70 / 2]);
        break;
    case 14:
        if (menuAdjustValue(&p[0x72 / 2], 0, 1, 1) != 0) {
            if (p[0x72 / 2] == 0) {
                padRumbleSet(0, 0);
            } else {
                padRumbleSet(0, 3);
            }
        }
        break;
    case 0x10e:
        dbgPrintf("VIBRATION     %d\n", p[0x72 / 2]);
        dbgPrintf("\n");
        break;
    case 15:
        menuAdjustValue(&p[0x74 / 2], 0, 99, 1);
        break;
    case 0x10f:
        dbgPrintf("STG MAX       %d\n", p[0x74 / 2]);
        break;
    case 16:
        if (menuAdjustValue(&p[0x76 / 2], 0, 99, 1) != 0) {
            dbgOptions[0] = p[0x76 / 2];
        }
        break;
    case 0x110:
        dbgPrintf("DEBUG         %d\n", p[0x76 / 2]);
        break;
    case 0x1ff:
        break;
    default:
        return 1;
    }
    return 0;
}

void dbgInitViewerMenu(s32 unused0) {
    dbgOptions[0x2B] = 1;
    dbgOptions[0x2C] = 1;
    dbgOptions[0x2D] = 0;
    dbgOptions[0x2E] = 0;
    dbgOptions[0x2F] = 1;
}

s32 dbgRunViewerMenu(s32 arg0) {
    S384B0 s;

    s.a = 0;
    s.b = arg0;
    frameInit(0);
    frameLoopBegin();
    sysWork.result = 0;
    sysWork.unk50 = 0;
    while (sysWork.result >= 0) {
        sysWork.padCount = frameWait();
        while (sysWork.padCount != 0) {
            padUpdate();
            dbgViewerMenu((u8 *) &s, 0);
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

s32 dbgViewerMenu(u8 *arg0, u32 arg1) {
    void *p = arg0;
    if (arg1 != 0) {
        return 0;
    }
    switch (*(s32 *)(arg0 + 0x1C)) {
    case 0:
        *(s32 *)(arg0 + 0x24) = 0;
        switch (*(s32 *)(arg0 + 0x20)) {
        case 0:
            dbgMenuInit(p, (void *) ((s32)dbgViewerMenuItem), 4);
            break;
        case 1:
            dbgMenuInit(p, (void *) ((s32)dbgViewerMenuItem), 5);
            break;
        case 2:
            dbgMenuInit(p, (void *) ((s32)dbgViewerMenuItem), 4);
            break;
        }
        *(s16 *)(arg0 + 0x28) = dbgOptions[0x2B];
        *(s16 *)(arg0 + 0x2A) = dbgOptions[0x2C];
        *(s16 *)(arg0 + 0x2C) = dbgOptions[0x2D];
        *(s16 *)(arg0 + 0x2E) = dbgOptions[0x2E];
        *(s16 *)(arg0 + 0x30) = dbgOptions[0x2F];
        *(s32 *)(arg0 + 0x1C) = *(s32 *)(arg0 + 0x1C) + 1;
        break;
    case 1:
        dbgMenuRun(p);
        if (padAll.pressed & 0x1000) {
            sndRequest(0x300, 6, 0x7F00, 0);
            *(s32 *)(arg0 + 0x1C) = 0xF0;
            *(s32 *)(arg0 + 0x24) = 0;
        }
        break;
    case 0xF0:
        if (*(s32 *)(arg0 + 0x24) == 0) {
            dbgOptions[0x2B] = *(s16 *)(arg0 + 0x28);
            dbgOptions[0x2C] = *(s16 *)(arg0 + 0x2A);
            dbgOptions[0x2D] = *(s16 *)(arg0 + 0x2C);
            dbgOptions[0x2E] = *(s16 *)(arg0 + 0x2E);
            dbgOptions[0x2F] = *(s16 *)(arg0 + 0x30);
        }
        *(s32 *)(arg0 + 0x1C) = *(s32 *)(arg0 + 0x1C) + 1;
    case 0xF1:
        *(s32 *)(arg0 + 0x1C) = -1;
        sysWork.menuResult = *(s32 *)(arg0 + 0x24);
        sysWork.result = -1;
        break;
    }
    return 0;
}

s32 dbgViewerMenuItem(char *p, u16 cmd) {
    char buf[264];
    s32 v;
    switch (cmd) {
    case 0x100:
        dbgPrintf("    VIEWER MENU\n\n");
        break;
    case 1:
        menuAdjustValue((s16 *)(p + 0x28), 0, 4, 1);
        break;
    case 0x101:
        dbgPrintf("CLASS %s\n", assetDirNames[*(s16 *)(p + 0x28)]);
        break;
    case 2:
        if (menuAdjustValue((s16 *)(p + 0x2a), 0, 0x63, 1)) {
            *(s16 *)(p + 0x30) = *(s16 *)(p + 0x2a);
        }
        break;
    case 0x102:
        dbgPrintf("TYPE  ");
        switch (*(s16 *)(p + 0x28)) {
        case 0:
        case 4:
            v = *(s16 *)(p + 0x2a);
            dbgPrintf("%03d\n", v);
            break;
        case 1:
            v = *(s16 *)(p + 0x2a);
            if (v < 0x12) {
                dbgPrintf("%s\n", assetChrNames[v]);
            } else {
                dbgPrintf("%03d\n", v);
            }
            break;
        case 2:
            v = *(s16 *)(p + 0x2a);
            if ((s16)v == 0) {
                dbgPrintf("CMN\n");
            } else {
                dbgPrintf("%03d\n", v);
            }
            break;
        case 3:
            v = *(s16 *)(p + 0x2a);
            if (v < 0x12) {
                dbgPrintf("%s\n", assetChrNames[v]);
            } else {
                dbgPrintf("%03d\n", v);
            }
            break;
        }
        break;
    case 3:
        menuAdjustValue((s16 *)(p + 0x2e), 0, 0x63, 1);
        break;
    case 0x103:
        switch (*(s16 *)(p + 0x28)) {
        case 1:
            dbgPrintf("BODY  %s\n", dbgBodyNames[*(s16 *)(p + 0x2e)]);
            break;
        case 0:
        case 2:
        case 3:
        case 4:
        default:
            dbgPrintf("BODY   %02d\n", *(s16 *)(p + 0x2e));
            break;
        }
        break;
    case 4:
        menuAdjustNumber((s16 *)(p + 0x2c), 0, 0x3e7, 1);
        break;
    case 0x104:
        dbgPrintf("NO    %03d\n", *(s16 *)(p + 0x2c));
        dbgPrintf("\n");
        break;
    case 5:
        menuAdjustValue((s16 *)(p + 0x30), 0, 0x63, 1);
        break;
    case 0x105:
        dbgPrintf("MTYPE ");
        v = *(s16 *)(p + 0x30);
        if (v < 0x12) {
            dbgPrintf("%s\n", assetChrNames[v]);
        } else {
            dbgPrintf("%03d\n", v);
        }
        break;
    case 0x1ff:
        assetMakePath(buf, *(s16 *)(p + 0x28), *(s16 *)(p + 0x2a), *(s16 *)(p + 0x2e), *(s16 *)(p + 0x2c), "");
        dbgPrintf("\n    FILE NAME : %s\n\n", buf);
        break;
    default:
        return 1;
    }
    return 0;
}

s32 dbgPadMenu(Obj38B48 *arg0, u32 arg1);
s32 dbgRunPadMenu(s32 arg0) {
    S38A74 s;

    s.a = 0;
    s.b = arg0;
    frameInit(0);
    frameLoopBegin();
    sysWork.result = 0;
    sysWork.unk50 = 0;
    while (sysWork.result >= 0) {
        sysWork.padCount = frameWait();
        while (sysWork.padCount != 0) {
            padUpdate();
            dbgPadMenu((Obj38B48 *) &s, 0);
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

s32 dbgPadMenu(Obj38B48 *arg0, u32 arg1) {
    f32 f;
    void *p = arg0;
    if (arg1 != 0) {
        return 0;
    }
    switch (arg0->state) {
    case 0:
        arg0->f24 = 0;
        dbgMenuInit(p, (void *) ((s32)dbgPadMenuItem), 0xF);
        arg0->repeatStart = padConfig.repeatStart;
        arg0->repeatInterval = padConfig.repeatInterval;
        arg0->adcType = padConfig.adcType;
        arg0->adcTh = padConfig.adcTh;
        f = 57.295776f * padConfig.adcAngle;
        arg0->adcAngle = (f > 0.0f) ? (s32)(f + 0.5f) : (s32)(f - 0.5f);
        arg0->stickType = padConfig.stickType;
        arg0->stickShift = padConfig.stickShift;
        arg0->stickMax = (s8)padConfig.stickMax;
        arg0->stickMin = (s8)padConfig.stickMin;
        arg0->stickScale = (s8)padConfig.scaleStick;
        arg0->h3C = padConfig.unk15;
        arg0->h3E = padConfig.unk16;
        arg0->h40 = padConfig.unk17;
        arg0->h42 = padConfig.unk18;
        arg0->lrShift = padConfig.triggerShift;
        arg0->lrMax = padConfig.triggerMax;
        arg0->lrMin = padConfig.triggerMin;
        arg0->lrScale = padConfig.scaleTrigger;
        arg0->crossDir = padConfig.crossDir;
        arg0->state += 1;
        break;
    case 1:
        dbgMenuRun(p);
        if (padAll.pressed & 0x1000) {
            sndRequest(0x300, 6, 0x7F00, 0);
            arg0->state = 0xF0;
            arg0->f24 = 0;
        }
        break;
    case 0xF0:
        padSetDefaultConfig(&padConfig);
        arg0->state += 1;
    case 0xF1:
        arg0->state = -1;
        sysWork.menuResult = arg0->f24;
        sysWork.result = -1;
        break;
    }
    return 0;
}

s32 dbgPadMenuItem(u8 *arg0, u16 arg1) {
    u8 *p;
    s32 i;
    u8 e, a, b, c, d;
    switch (arg1) {
    case 0x100:
        dbgPrintf("    PADCONFIG MENU\n\n");
        break;
    case 1:
        if (menuAdjustValue((s16 *)(arg0 + 0x28), 0, 0xFF, 1)) {
            padConfig.repeatStart = *(s16 *)(arg0 + 0x28);
            padSetConfig(&padConfig);
        }
        break;
    case 0x101:
        dbgPrintf("REPEAT_START    %d\n", *(s16 *)(arg0 + 0x28));
        break;
    case 2:
        if (menuAdjustValue((s16 *)(arg0 + 0x2A), 0, 0xFF, 1)) {
            padConfig.repeatInterval = *(s16 *)(arg0 + 0x2A);
            padSetConfig(&padConfig);
        }
        break;
    case 0x102:
        dbgPrintf("REPEAT_INTERVAL %d\n", *(s16 *)(arg0 + 0x2A));
        dbgPrintf("\n");
        break;
    case 3:
        if (menuAdjustValue((s16 *)(arg0 + 0x2C), 0, 0xFF, 1)) {
            padConfig.adcType = *(s16 *)(arg0 + 0x2C);
            padSetConfig(&padConfig);
        }
        break;
    case 0x103:
        dbgPrintf("ADC_TYPE        %d\n", *(s16 *)(arg0 + 0x2C));
        break;
    case 4:
        if (menuAdjustValue((s16 *)(arg0 + 0x2E), 0, 0xFF, 1)) {
            padConfig.adcTh = *(s16 *)(arg0 + 0x2E);
            padSetConfig(&padConfig);
        }
        break;
    case 0x104:
        dbgPrintf("ADC_TH          %d\n", *(s16 *)(arg0 + 0x2E));
        break;
    case 5:
        if (menuAdjustValue((s16 *)(arg0 + 0x30), 0, 0xFF, 1)) {
            f32 t = *(s16 *)(arg0 + 0x30);
            padConfig.adcAngle = 0.017453292f * t;
            padSetConfig(&padConfig);
        }
        break;
    case 0x105:
        dbgPrintf("ADC_ANGLE       %d\n", *(s16 *)(arg0 + 0x30));
        dbgPrintf("\n");
        break;
    case 6:
        if (menuAdjustValue((s16 *)(arg0 + 0x32), 0, 0xFF, 1)) {
            padConfig.stickType = *(s16 *)(arg0 + 0x32);
            padSetConfig(&padConfig);
        }
        break;
    case 0x106:
        dbgPrintf("STICK_TYPE      %d\n", *(s16 *)(arg0 + 0x32));
        break;
    case 7:
        if (menuAdjustValue((s16 *)(arg0 + 0x34), 0, 0xFF, 1)) {
            padConfig.stickShift = *(s16 *)(arg0 + 0x34);
            padSetConfig(&padConfig);
        }
        break;
    case 0x107:
        dbgPrintf("STICK_SHIFT     %d\n", *(s16 *)(arg0 + 0x34));
        break;
    case 8:
        if (menuAdjustValue((s16 *)(arg0 + 0x36), 0, 0xFF, 1)) {
            padConfig.stickMax = *(s16 *)(arg0 + 0x36);
            padSetConfig(&padConfig);
        }
        break;
    case 0x108:
        dbgPrintf("STICK_MAX       %d\n", *(s16 *)(arg0 + 0x36));
        break;
    case 9:
        if (menuAdjustValue((s16 *)(arg0 + 0x38), 0, 0xFF, 1)) {
            padConfig.stickMin = *(s16 *)(arg0 + 0x38);
            padSetConfig(&padConfig);
        }
        break;
    case 0x109:
        dbgPrintf("STICK_MIN       %d\n", *(s16 *)(arg0 + 0x38));
        break;
    case 10:
        if (menuAdjustValue((s16 *)(arg0 + 0x3A), 0, 0xFF, 1)) {
            padConfig.scaleStick = *(s16 *)(arg0 + 0x3A);
            padSetConfig(&padConfig);
        }
        break;
    case 0x10A:
        dbgPrintf("STICK_SCALE     %d\n", *(s16 *)(arg0 + 0x3A));
        dbgPrintf("\n");
        break;
    case 11:
        if (menuAdjustValue((s16 *)(arg0 + 0x44), 0, 0xFF, 1)) {
            padConfig.triggerShift = *(s16 *)(arg0 + 0x44);
            padSetConfig(&padConfig);
        }
        break;
    case 0x10B:
        dbgPrintf("LR_SHIFT        %d\n", *(s16 *)(arg0 + 0x44));
        break;
    case 12:
        if (menuAdjustValue((s16 *)(arg0 + 0x46), 0, 0xFF, 1)) {
            padConfig.triggerMax = *(s16 *)(arg0 + 0x46);
            padSetConfig(&padConfig);
        }
        break;
    case 0x10C:
        dbgPrintf("LR_MAX          %d\n", *(s16 *)(arg0 + 0x46));
        break;
    case 13:
        if (menuAdjustValue((s16 *)(arg0 + 0x48), 0, 0xFF, 1)) {
            padConfig.triggerMin = *(s16 *)(arg0 + 0x48);
            padSetConfig(&padConfig);
        }
        break;
    case 0x10D:
        dbgPrintf("LR_MIN          %d\n", *(s16 *)(arg0 + 0x48));
        break;
    case 14:
        if (menuAdjustValue((s16 *)(arg0 + 0x4A), 0, 0xFF, 1)) {
            padConfig.scaleTrigger = *(s16 *)(arg0 + 0x4A);
            padSetConfig(&padConfig);
        }
        break;
    case 0x10E:
        dbgPrintf("LR_SCALE        %d\n", *(s16 *)(arg0 + 0x4A));
        dbgPrintf("\n");
        break;
    case 15:
        if (menuAdjustValue((s16 *)(arg0 + 0x4C), 0, 0xFF, 1)) {
            padConfig.crossDir = *(s16 *)(arg0 + 0x4C);
            padSetConfig(&padConfig);
        }
        break;
    case 0x10F:
        dbgPrintf("CROSS_DIR       %d\n", *(s16 *)(arg0 + 0x4C));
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
