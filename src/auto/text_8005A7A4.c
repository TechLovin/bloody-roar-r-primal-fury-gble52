/* 0x8005A7A4-0x8005AD58. Original file name unknown; boundaries from constant pools. */
#include "common.h"
#include "auto/text_80006680.h"
#include "auto/text_8000709C.h"
#include "auto/text_8000984C.h"
#include "auto/text_8000B108.h"
#include "auto/text_8000C1BC.h"
#include "auto/text_8000C85C.h"
#include "auto/text_8000D294.h"
#include "auto/text_8000DDBC.h"
#include "auto/text_8000EBC4.h"
#include "auto/text_80010120.h"
#include "auto/text_80022F58.h"
#include "auto/text_80036D40.h"
#include "auto/text_800393D8.h"
#include "auto/text_8003DD68.h"
#include "auto/text_8005A7A4.h"
#include "auto/text_8005AD58.h"
#include "auto/text_8008DFB4.h"
#include "auto/text_80096D34.h"
#include "auto/text_800E7A18.h"
#include "game/d_put.h"
#include "game/ochi_put.h"

typedef struct Fn8005AB14Obj {
    u8 unk0, unk1, unk2, unk3;
    s16 unk4, stereo, unk8, seVolume, bgmVolume, unkE, unk10, unk12, unk14, unk16, unk18, unk1A, unk1C;
    s32 moviesSeen, unlockedChrs, unlocks2, unk2C;
    s16 life, winsNeeded, unk34, roundTime, unk38, unk3A, unk3C, chrFlags0, chrFlags1, chrFlags2, chrFlags3, unk46;
    s16 rumble0, rumble1, rumble2, rumble3, unk50, unk52;
    s32 debugFlags;
    s16 unk58, unk5A;
} Fn8005AB14Obj;
s32 OSGetSoundMode(void);
typedef struct Node24 { s32 a; struct Node24 *b; struct Node24 *c; s32 d; s32 e; s32 f; } Node24;
void optionsInit(Fn8005AB14Obj *arg0);
extern char btlHitWork[];
extern s32 attractMovieToggle;
extern u8 sysWork[];
extern s16 optionData[];
extern s16 dbgOptions[];
void colListInit(Node24 *p, int n);
extern s16 optionData[];
extern s16 dbgOptions[];
extern u32 OSGetTick();
void main(void) {
    extern s32 fxViewRun(); /* used differently here than in its header */
    extern s32 menuTestRun(); /* used differently here than in its header */
    extern s32 movieMenuRun(); /* used differently here than in its header */
    extern s32 sndMenuRun(); /* used differently here than in its header */
    extern void dbgInitViewerMenu(); /* used differently here than in its header */
    extern void fileInit(); /* used differently here than in its header */
    s32 *state;
    u8 *g;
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
    colListInit((void *)btlHitWork, 8);
    optionsInit((void *)optionData);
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
    g = sysWork;
    state = (s32 *)(g + 0x44);
    *state = 2;
    *(s32 *)(g + 0x5C) = 0;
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
            if (*(u32 *)(g + 0x1370) & 0x20) {
                *state = 3;
            }
            break;
        case 9:
            gameInit(1);
            switch (*(u32 *)(g + 0x48)) {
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

void optionsInit(Fn8005AB14Obj *arg0) {
    arg0->unk0 = 0;
    arg0->unk1 = 0;
    arg0->unk2 = 0;
    arg0->unk3 = 0;
    arg0->unk4 = 3;
    arg0->stereo = 1;
    arg0->unk8 = 0x64;
    arg0->seVolume = 0x64;
    arg0->bgmVolume = 0x64;
    arg0->unkE = 1;
    arg0->unk10 = 1;
    arg0->unk12 = 1;
    arg0->unk14 = 1;
    arg0->unk16 = 1;
    arg0->unk18 = 1;
    arg0->unk1A = 1;
    arg0->unk1C = 0;
    arg0->moviesSeen = 0;
    arg0->unlockedChrs = 0;
    arg0->unlocks2 = 0;
    arg0->unk2C = 0;
    arg0->life = 3;
    arg0->winsNeeded = 2;
    arg0->unk34 = 3;
    arg0->roundTime = 2;
    arg0->unk38 = 3;
    arg0->unk3A = 1;
    arg0->unk3C = 0x80;
    arg0->chrFlags0 = 1;
    arg0->chrFlags1 = 1;
    arg0->chrFlags2 = 1;
    arg0->chrFlags3 = 1;
    arg0->unk46 = 1;
    arg0->rumble0 = 0;
    arg0->rumble1 = 0;
    arg0->rumble2 = 0;
    arg0->rumble3 = 0;
    arg0->unk50 = 0;
    arg0->unk52 = 0;
    arg0->debugFlags = 0;
    arg0->unk58 = 0;
    arg0->unk5A = 0;
    inputResetConfig(0);
    rankingInit(0);
    arg0->stereo = (s16)OSGetSoundMode();
    switch (arg0->stereo) {
    case 0:
        arg0->stereo = 0;
        break;
    case 1:
        arg0->stereo = 1;
        break;
    }
    sndSetStereo(arg0->stereo);
}

void optionsApply(u8 *arg0) {
    s32 OSGetSoundMode(void);
    gameApplyOptions(arg0);
    padRumbleSet(0, *(s16 *)(arg0 + 0x48));
    padRumbleSet(1, *(s16 *)(arg0 + 0x4A));
    bgmSetVolume(*(s16 *)(arg0 + 0xC));
    seSetVolume(*(s16 *)(arg0 + 0xA));
    *(s16 *)(arg0 + 6) = OSGetSoundMode();
    switch (*(s16 *)(arg0 + 6)) {
    case 0:
        *(s16 *)(arg0 + 6) = 0;
        break;
    case 1:
        *(s16 *)(arg0 + 6) = 1;
        break;
    }
    sndSetStereo(*(s16 *)(arg0 + 6));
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
