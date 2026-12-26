/* 0x8005A7A4-0x8005AD58. Original file name unknown; boundaries from constant pools. */
#include "common.h"
#include "auto/text_80006680.h"
#include "auto/text_80006718.h"
#include "auto/text_80007778.h"
#include "auto/text_8000984C.h"
#include "auto/text_8000A300.h"
#include "auto/text_8000B108.h"
#include "auto/text_8000B850.h"
#include "auto/text_8000C1BC.h"
#include "auto/text_8000C85C.h"
#include "auto/text_8000D294.h"
#include "auto/text_8000DDBC.h"
#include "auto/text_8000EBC4.h"
#include "auto/text_80010120.h"
#include "auto/text_80013F24.h"
#include "auto/text_80022F58.h"
#include "auto/text_80036D40.h"
#include "auto/text_8003A81C.h"
#include "auto/text_8003DD68.h"
#include "auto/text_8005A7A4.h"
#include "auto/text_8005AD58.h"
#include "auto/text_8008DFB4.h"
#include "auto/text_80096D34.h"
#include "auto/text_800E7A18.h"
#include "auto/text_800E8D34.h"
#include "game/d_put.h"
#include "game/ochi_put.h"
#include "dolphin/os.h"

static s32 attractMovieToggle;

void main(void) {
    extern s32 fxViewRun(); /* used differently here than in its header */
    extern s32 menuTestRun(); /* used differently here than in its header */
    extern s32 movieMenuRun(); /* used differently here than in its header */
    extern s32 sndMenuRun(); /* used differently here than in its header */
    extern void dbgInitViewerMenu(); /* used differently here than in its header */
    extern void fileInit(); /* used differently here than in its header */
    s32 *state;
    SysWork *g;
    s16 *p;
    s32 v;
    sysInitOS();
    padInit();
    sysHeapInit(0xE00000);
    sysInitHSD();
    randSeed(OSGetTick());
    sysClearState();
    mathInitTables();
    taskInit();
    fileInit(0);
    fcacheInit(0, 0);
    packInit(8);
    aramFileInit(200);
    fileReqInit(0x10);
    sndSystemInit(1, 100, 100, 0);
    assetInit(200);
    modelListInit();
    colListInit(btlHitWork, 8);
    optionsInit(&optionData);
    saveDataInitHeader(dbgOptions);
    dbgInitViewerMenu(0);
    dbgInitGameMenu(4, 0x11, 0xB);
    replayInit(0, 0);
    sndFlagsSet(0x13);
    romFontLoad(0);
    textRomSetFlags(0x100);
    p = dbgOptions;
    p[0] = 0;
    p[0x12] = 0;
    p[0x13] = 0;
    p[6] = 1;
    p[7] = 1;
    bootRun(0);
    moviePlay(0x17, 1, 0);
    moviePlay(0, 1, 0);
    gameInit(0);
    gameInit(1);
    g = &sysWork;
    state = &g->sysMode;
    *state = 2;
    g->menuResult = 0;
    while ((v = *state) != 10) {
        switch (v) {
        case 0:
            gameInit(1);
            *state = 1;
            break;
        case 1:
            *state = 2;
            break;
        case 2:
            attractMovieToggle ^= 1;
            if (attractMovieToggle != 0) {
                if (moviePlay(0x12, 2, 0) > 0) {
                    *state = 3;
                    break;
                }
            } else {
                if (moviePlay(0x13, 2, 0) > 0) {
                    *state = 3;
                    break;
                }
            }
            *state = 3;
            break;
        case 3:
            titleRun(0);
            break;
        case 4:
            titleRun(1);
            break;
        case 5:
        case 6:
            gameRun(-1);
            if (g->flags & 0x20) {
                *state = 3;
            }
            break;
        case 9:
            gameInit(1);
            switch (g->testMode) {
            case 0:
                dbgRunGameMenu(0);
                dbgRunGameMenu(1);
                fightTestRun(0);
                padSetConfig(0);
                break;
            case 1:
                testRun(0);
                break;
            case 2:
                fxViewRun(0);
                break;
            case 4:
                menuTestRun(0);
                break;
            case 6:
                dbgRunViewerMenu(0);
                viewRun(0);
                break;
            case 7:
                dbgRunViewerMenu(1);
                viewRun(1);
                break;
            case 8:
                dbgRunViewerMenu(2);
                viewRun(3);
                break;
            case 9:
                dbgRunGameMenu(0);
                dbgRunGameMenu(1);
                fightTestRun(0x10);
                padSetConfig(0);
                break;
            case 10:
                sndMenuRun(0);
                movieMenuRun(0);
                break;
            }
            *state = 0;
            break;
        }
    }
    mainReset();
    exit(0);
}

void optionsInit(Options *options) {
    options->initials[0] = 0;
    options->initials[1] = 0;
    options->initials[2] = 0;
    options->unk3 = 0;
    options->comStrength = 3;
    options->stereo = 1;
    options->masterVolume = 0x64;
    options->seVolume = 0x64;
    options->bgmVolume = 0x64;
    options->unkE = 1;
    options->unk10 = 1;
    options->unk12 = 1;
    options->unk14 = 1;
    options->unk16 = 1;
    options->pauseOn = 1;
    options->unk1A = 1;
    options->autoSave = 0;
    options->moviesSeen = 0;
    options->unlockedChrs = 0;
    options->unlockedCheats = 0;
    options->unlockedModes = 0;
    options->life = 3;
    options->winsNeeded = 2;
    options->teamSize = 3;
    options->roundTime = 2;
    options->sound = 3;
    options->walls = 1;
    options->blood = 0x80;
    options->chrFlags[0] = 1;
    options->chrFlags[1] = 1;
    options->chrFlags[2] = 1;
    options->chrFlags[3] = 1;
    options->unk46 = 1;
    options->rumble[0] = 0;
    options->rumble[1] = 0;
    options->rumble[2] = 0;
    options->rumble[3] = 0;
    options->unk50 = 0;
    options->unk52 = 0;
    options->cheats = 0;
    options->nextUnlock = 0;
    options->unk5A = 0;
    inputResetConfig(0);
    rankingInit(0);
    options->stereo = (s16)OSGetSoundMode();
    switch (options->stereo) {
    case 0:
        options->stereo = 0;
        break;
    case 1:
        options->stereo = 1;
        break;
    }
    sndSetStereo(options->stereo);
}

void optionsApply(Options *options) {
    gameApplyOptions(options);
    padRumbleSet(0, options->rumble[0]);
    padRumbleSet(1, options->rumble[1]);
    bgmSetVolume(options->bgmVolume);
    seSetVolume(options->seVolume);
    options->stereo = OSGetSoundMode();
    switch (options->stereo) {
    case 0:
        options->stereo = 0;
        break;
    case 1:
        options->stereo = 1;
        break;
    }
    sndSetStereo(options->stereo);
}

void saveDataInitHeader(void *arg0) {
    M2C_FIELD(arg0, s16 *, 0) = 2;
    M2C_FIELD(arg0, s8 *, 2) = 9;
    M2C_FIELD(arg0, s8 *, 3) = 0;
    M2C_FIELD(arg0, s32 *, 4) = 0x1FC;
    M2C_FIELD(arg0, s16 *, 8) = 0;
    M2C_FIELD(arg0, s16 *, 0xA) = 0xA;
    M2C_FIELD(arg0, s16 *, 0x24) = 0;
    M2C_FIELD(arg0, s16 *, 0x26) = 0;
    M2C_FIELD(arg0, s16 *, 0x28) = 0;
    M2C_FIELD(arg0, s16 *, 0x2A) = 0;
    M2C_FIELD(arg0, s16 *, 0x1C) = 0;
    M2C_FIELD(arg0, s16 *, 0x1E) = 0;
    M2C_FIELD(arg0, s16 *, 0x20) = 0;
    M2C_FIELD(arg0, s16 *, 0x22) = 0;
    M2C_FIELD(arg0, s16 *, 0x14) = 1;
    M2C_FIELD(arg0, s16 *, 0x16) = 1;
    M2C_FIELD(arg0, s16 *, 0x18) = 1;
    M2C_FIELD(arg0, s16 *, 0x1A) = 1;
    M2C_FIELD(arg0, s16 *, 0x2E) = 1;
}
