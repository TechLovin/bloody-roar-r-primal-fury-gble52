/* 0x8008FAB4-0x80090D44. Original file name unknown; boundaries from constant pools. */
#include "common.h"

s32 sndBankUnload(void);
typedef struct Unk911F8 { struct Unk911F8 *prev; struct Unk911F8 *next; s32 a; u32 flags; s32 (*cb)(void); } Unk911F8;
s32 sndRequest(s32, s32, s32, s32);
s32 sndMenuRun();
extern u32 lbl_801A8C34[];
typedef struct ObjA3 {
    u8 pad0[2];
    u8 f2;
    u8 f3;
    u8 f4;
    u8 pad5;
    u8 f6;
    u8 f7;
    void (*f8)(void *, s32);
    u8 padC[4];
    void *f10;
} ObjA3;
extern u8 lbl_801A8D78[];
extern s16 lbl_801AA12C[];
void frameLoopBegin(void);
void frameLoopEnd(void);
u8 frameWait(void);
void frameDraw(void);
void frameInit(void);
void frameExit(void);
void taskRunLists(s32 a, s32 b);
void padUpdate(void);
void fn_8000A300(void *arg0, s32 arg1, s8 arg2);
void fn_8000A33C(ObjA3 *o);
void bgmCheckDiscError(void);
s32 fileUpdate(void);
u32 discErrorCheck(s32 arg0);
extern s16 lbl_801AA12C[];
s32 sndBankUnload(void);
void sndReverbOff(void);
extern s32 DTKGetState(void);
extern s32 DTKQueueTrack(s32 arg0, Unk911F8 *arg1, u32 arg2, s32 (*arg3)(void));
s32 sndBankUnload(void);
int bgmStop(void);
extern s32 DTKGetState(void);
extern s32 DTKGetCurrentTrack(void);
extern s32 DVDGetDriveStatus(void);
s32 sndRequest(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void bgmCheckDiscError(void) {
    if (DTKGetState() != 0U) {
        DTKGetCurrentTrack();
        discErrorCheck(DVDGetDriveStatus());
    }
}

s32 sndMenuRun() {
    extern s32 frameWait();
    extern void frameInit(s32);
    extern void frameLoopBegin(void);
    extern void frameDraw(void);
    extern void frameLoopEnd(void);
    extern void frameExit(void);
    extern void taskRunLists(s32, s32);
    extern void padUpdate(void);
    extern void fileUpdate(s32);
    extern void sndMenuUpdate(void *, s32);
    extern void fn_800A3C58(s32, s32);
    extern void drawExit(void);
    extern void HSD_GObj_RunProcs(void);
    struct { s32 w[7]; s32 a; s32 tail[10]; } s;
    s32 pad;

    pad = 0;
    s.a = 0;
    fn_800A3C58(0x100, 0);
    frameInit(0);
    frameLoopBegin();
    *(s32 *)(lbl_801A8D78 + 0x4C) = 0;
    *(s32 *)(lbl_801A8D78 + 0x50) = 0;
    while (*(s32 *)(lbl_801A8D78 + 0x4C) >= 0) {
        *(s32 *)(lbl_801A8D78 + 0x3C) = frameWait();
        fileUpdate(0);
        while (*(u32 *)(lbl_801A8D78 + 0x3C) != 0) {
            padUpdate();
            sndMenuUpdate(&s, 0);
            taskRunLists(0, 5);
            HSD_GObj_RunProcs();
            taskRunLists(5, 0x19);
            *(s32 *)(lbl_801A8D78 + 0x3C) = *(s32 *)(lbl_801A8D78 + 0x3C) - 1;
        }
        frameDraw();
    }
    frameLoopEnd();
    frameExit();
    drawExit();
    return *(s32 *)(lbl_801A8D78 + 0x4C);
}

/* The sound test's menu object; sndMenuUpdate runs it, sndMenuProc handles its items. */
typedef struct SoundMenu {
    u8 pad0[0x1C];
    s32 state;       /* 0x1C */
    s32 result;      /* 0x20 */
    s16 stereo;      /* 0x24 */
    s16 bgmPaused;   /* 0x26 */
    s16 bank;        /* 0x28 */
    s16 sound;       /* 0x2A */
    s16 revMode;     /* 0x2C */
    s16 revVol[3];   /* 0x2E */
    s16 bgm;         /* 0x34 */
    s16 unk36;       /* 0x36 */
    s16 unk38;       /* 0x38 */
    s16 masterVol;   /* 0x3A */
    s16 bgmVol;      /* 0x3C */
    s16 seVol;       /* 0x3E */
    s16 unk40;       /* 0x40 */
    s16 movieVol;    /* 0x42 */
    s16 group;       /* 0x44 */
    s16 loadedBanks; /* 0x46 */
} SoundMenu;
s32 sndMenuProc(SoundMenu *menu, u16 msg);

s32 packLoad(void *arg0, s32 flags);
s32 packClose(s32 arg0);
s32 sndBankLoad(s32 arg0, s32 arg1, s32 arg2);

/* Load a sound bank from a pack file and count it as loaded. */
static inline void loadBank(SoundMenu *menu, char *name, s32 bankNo, s32 kind) {
    s32 file = packLoad(name, 0);

    menu->group = sndBankLoad(bankNo, kind, 0);
    menu->loadedBanks++;
    packClose(file);
}


extern s32 lbl_801FEEE0;

static inline void setMovieVolume(s32 volume) {
    lbl_801FEEE0 = volume;
}

s32 sndMenuUpdate(u8 *arg0, u32 arg1) {
    if (arg1 != 0) {
        return 0;
    }
    switch (*(s32 *)(arg0 + 0x1C)) {
    case 0:
        *(s32 *)(arg0 + 0x20) = 0;
        bgmStop();
        fn_8000A300(arg0, (s32)sndMenuProc, 0xE);
        *(s16 *)(arg0 + 0x24) = 0;
        *(s16 *)(arg0 + 0x26) = 0;
        *(s16 *)(arg0 + 0x28) = 0;
        *(s16 *)(arg0 + 0x2A) = 0;
        *(s16 *)(arg0 + 0x2C) = 0;
        *(s16 *)(arg0 + 0x2E) = 0x40;
        *(s16 *)(arg0 + 0x30) = 0x40;
        *(s16 *)(arg0 + 0x32) = 0x40;
        *(s16 *)(arg0 + 0x34) = 0;
        *(s16 *)(arg0 + 0x36) = 0;
        *(s16 *)(arg0 + 0x38) = 0;
        *(s16 *)(arg0 + 0x3A) = lbl_801AA12C[4];
        *(s16 *)(arg0 + 0x3C) = lbl_801AA12C[6];
        *(s16 *)(arg0 + 0x3E) = lbl_801AA12C[5];
        *(s16 *)(arg0 + 0x44) = 0;
        *(s16 *)(arg0 + 0x46) = 0;
        *(s16 *)(arg0 + 0x42) = lbl_801FEEE0;
        *(s32 *)(arg0 + 0x1C) = *(s32 *)(arg0 + 0x1C) + 1;
        break;
    case 1:
        if (lbl_801A8C34[10] & 0x1000) {
            sndRequest(0x300, 6, 0x7F00, 0);
            *(s32 *)(arg0 + 0x1C) = 0xF0;
            *(s32 *)(arg0 + 0x20) = 0;
        }
        fn_8000A33C((ObjA3 *)arg0);
        break;
    case 0xF0:
        sndReverbOff();
        while (*(s16 *)(arg0 + 0x46)) {
            (*(s16 *)(arg0 + 0x46))--;
            sndBankUnload();
        }
        lbl_801AA12C[4] = *(s16 *)(arg0 + 0x3A);
        lbl_801AA12C[6] = *(s16 *)(arg0 + 0x3C);
        lbl_801AA12C[5] = *(s16 *)(arg0 + 0x3E);
        *(s32 *)(arg0 + 0x1C) = -1;
        *(s32 *)(lbl_801A8D78 + 0x5C) = *(s32 *)(arg0 + 0x20);
        *(s32 *)(lbl_801A8D78 + 0x4C) = -1;
        break;
    }
    return 0;
}

extern s32 dbgPrintf(const char *fmt, ...);
extern s32 menuAdjustValue(s16 *arg0, s16 arg1, s16 arg2, s32 arg3);
extern s32 packLoad(void *arg0, s32 flags);
extern s32 packClose(s32 arg0);
extern void sndReverbSetMode(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern int bgmSetVolume(int v);
extern int seSetVolume(int v);
extern void sndSetStereo(s32 arg0);
extern s32 sndBankLoad(s32 arg0, s32 arg1, s32 arg2);
extern s32 bgmPause(void);
extern s32 bgmResume(void);
extern s32 bgmFadeOut(void);
s32 sndMenuProc(SoundMenu *menu, u16 msg) {
    switch (msg) {
    case 0x100:
        dbgPrintf("    SOUND MENU\n\n");
        break;
    case 0x1FF:
        break;
    case 1:
        break;
    case 0x101:
        dbgPrintf("MST  VOL   %d\n", menu->masterVol);
        break;
    case 2:
        if (menuAdjustValue(&menu->bgmVol, 0, 100, 1)) {
            bgmSetVolume(menu->bgmVol);
        }
        break;
    case 0x102:
        dbgPrintf("BGM  VOL   %d\n", menu->bgmVol);
        break;
    case 3:
        if (menuAdjustValue(&menu->seVol, 0, 100, 1)) {
            seSetVolume(menu->seVol);
        }
        break;
    case 0x103:
        dbgPrintf("SE   VOL   %d\n", menu->seVol);
        break;
    case 4:
        if (menuAdjustValue(&menu->stereo, 0, 1, 1)) {
            sndSetStereo(menu->stereo);
        }
        break;
    case 0x104:
        dbgPrintf("STEREO     %d\n", menu->stereo);
        break;
    case 5:
        menuAdjustValue(&menu->bgm, 0, 0xFF, 1);
        if (lbl_801A8C34[10] & 0x100) {
            sndRequest(0x203, menu->bgm, 0, 0);
            sndRequest(0x200, menu->bgm, 0, 0);
            menu->bgmPaused = 0;
        }
        if (lbl_801A8C34[10] & 0x200) {
            bgmStop();
            menu->bgmPaused = 0;
        }
        break;
    case 0x105:
        dbgPrintf("BGM  PLAY  %02X\n", menu->bgm);
        break;
    case 6:
        if (lbl_801A8C34[10] & 0x100) {
            switch (menu->bgmPaused) {
            case 0:
                menu->bgmPaused = 1;
                bgmPause();
                break;
            case 1:
                menu->bgmPaused = 0;
                bgmResume();
                break;
            }
        }
        break;
    case 0x106:
        switch (menu->bgmPaused) {
        case 0:
            dbgPrintf("BGM  PAUSE\n");
            break;
        case 1:
            dbgPrintf("BGM  CONTINUE\n");
            break;
        }
        break;
    case 7:
        if (lbl_801A8C34[10] & 0x100) {
            bgmFadeOut();
        }
        break;
    case 0x107:
        dbgPrintf("BGM  FADE  OUT\n");
        break;
    case 8:
        menuAdjustValue(&menu->bank, 0, 30, 0);
        if (lbl_801A8C34[10] & 0x100) {
            while (menu->loadedBanks) {
                menu->loadedBanks--;
                sndBankUnload();
            }
            switch (menu->bank) {
            case 0: menu->group = 0; break;
            case 1: loadBank(menu, "fpack/game3000.fpk", 0, 1); break;
            case 2: loadBank(menu, "fpack/game3001.fpk", 0, 5); break;
            case 3: break;
            case 4: break;
            case 5: loadBank(menu, "fpack/stg/0010000.fpk", 1, 4); break;
            case 6: loadBank(menu, "fpack/stg/0020000.fpk", 2, 4); break;
            case 7: loadBank(menu, "fpack/stg/0030000.fpk", 3, 4); break;
            case 8: loadBank(menu, "fpack/stg/0040000.fpk", 4, 4); break;
            case 9: loadBank(menu, "fpack/stg/0050000.fpk", 5, 4); break;
            case 10: loadBank(menu, "fpack/stg/0060000.fpk", 6, 4); break;
            case 11: loadBank(menu, "fpack/stg/0070000.fpk", 7, 4); break;
            case 12: loadBank(menu, "fpack/stg/0080000.fpk", 8, 4); break;
            case 13: loadBank(menu, "fpack/stg/0090000.fpk", 9, 4); break;
            case 14: loadBank(menu, "fpack/chr/ali3000.fpk", 1, 2); break;
            case 15: loadBank(menu, "fpack/chr/bak3000.fpk", 2, 2); break;
            case 16: loadBank(menu, "fpack/chr/bus3000.fpk", 3, 2); break;
            case 17: loadBank(menu, "fpack/chr/gad3000.fpk", 6, 2); break;
            case 18: loadBank(menu, "fpack/chr/jen3000.fpk", 8, 2); break;
            case 19: loadBank(menu, "fpack/chr/lon3000.fpk", 10, 2); break;
            case 20: loadBank(menu, "fpack/chr/mar3000.fpk", 11, 2); break;
            case 21: loadBank(menu, "fpack/chr/she3000.fpk", 12, 2); break;
            case 22: loadBank(menu, "fpack/chr/yug3000.fpk", 17, 2); break;
            case 23: loadBank(menu, "fpack/chr/xio3000.fpk", 16, 2); break;
            case 24: loadBank(menu, "fpack/chr/stu3000.fpk", 13, 2); break;
            case 25: loadBank(menu, "fpack/chr/uli3000.fpk", 14, 2); break;
            case 26: loadBank(menu, "fpack/chr/koh3000.fpk", 9, 2); break;
            case 27: loadBank(menu, "fpack/chr/ura3000.fpk", 15, 2); break;
            case 28: loadBank(menu, "fpack/chr/gan3000.fpk", 7, 2); break;
            case 29: loadBank(menu, "fpack/chr/chr3000.fpk", 4, 2); break;
            case 30: loadBank(menu, "fpack/chr/fan3000.fpk", 5, 2); break;
            }
        }
        break;
    case 0x108:
        dbgPrintf("SE   MODE  ");
        switch (menu->bank) {
        case 0: dbgPrintf("[CMN     ]\n"); break;
        case 1: dbgPrintf("[GAME    ]\n"); break;
        case 2: dbgPrintf("[VOICE   ]\n"); break;
        case 3: dbgPrintf("[--------]\n"); break;
        case 4: dbgPrintf("[--------]\n"); break;
        case 5: dbgPrintf("[STG01   ]\n"); break;
        case 6: dbgPrintf("[STG02   ]\n"); break;
        case 7: dbgPrintf("[STG03   ]\n"); break;
        case 8: dbgPrintf("[STG04   ]\n"); break;
        case 9: dbgPrintf("[STG05   ]\n"); break;
        case 10: dbgPrintf("[STG06   ]\n"); break;
        case 11: dbgPrintf("[STG07   ]\n"); break;
        case 12: dbgPrintf("[STG08   ]\n"); break;
        case 13: dbgPrintf("[STG09   ]\n"); break;
        case 14: dbgPrintf("[ALI00   ]\n"); break;
        case 15: dbgPrintf("[BAK00   ]\n"); break;
        case 16: dbgPrintf("[BUS00   ]\n"); break;
        case 17: dbgPrintf("[GAD00   ]\n"); break;
        case 18: dbgPrintf("[JEN00   ]\n"); break;
        case 19: dbgPrintf("[LON00   ]\n"); break;
        case 20: dbgPrintf("[MAR00   ]\n"); break;
        case 21: dbgPrintf("[SHE00   ]\n"); break;
        case 22: dbgPrintf("[YUG00   ]\n"); break;
        case 23: dbgPrintf("[XIO00   ]\n"); break;
        case 24: dbgPrintf("[STU00   ]\n"); break;
        case 25: dbgPrintf("[ULI00   ]\n"); break;
        case 26: dbgPrintf("[KOH00   ]\n"); break;
        case 27: dbgPrintf("[URA00   ]\n"); break;
        case 28: dbgPrintf("[GAN00   ]\n"); break;
        case 29: dbgPrintf("[CHR00   ]\n"); break;
        case 30: dbgPrintf("[FAN00   ]\n"); break;
        }
        break;
    case 9:
        menuAdjustValue(&menu->sound, 0, 0xFF, 0);
        if (lbl_801A8C34[8] & 0x100) {
            sndRequest(0x308, menu->sound + (menu->group << 8), 0x7F00, 0);
        }
        if (lbl_801A8C34[10] & 0x200) {
            sndRequest(0x303, menu->sound + (menu->group << 8), 0x7F00, 0);
        }
        break;
    case 0x109:
        dbgPrintf("SE   PLAY  BANK%d %d(%02X)\n", menu->group, menu->sound, menu->sound);
        break;
    case 10:
        menuAdjustValue(&menu->sound, 0, 0xFF, 0);
        if (lbl_801A8C34[10] & 0x100) {
            sndRequest(0x306, menu->sound + (menu->group << 8), 0x7F00, 0);
        }
        if (lbl_801A8C34[11] & 0x100) {
            sndRequest(0x307, menu->sound + (menu->group << 8), 0x7F00, 0);
        }
        if (lbl_801A8C34[10] & 0x200) {
            sndRequest(0x303, -1, 0x7F00, 0);
        }
        break;
    case 0x10A:
        dbgPrintf("SE   KEYON BANK%d %d(%02X)\n", menu->group, menu->sound, menu->sound);
        break;
    case 11:
        if (menuAdjustValue(&menu->revMode, 0, 4, 1)) {
            sndReverbSetMode(menu->revMode, menu->revVol[0], menu->revVol[1], menu->revVol[2]);
        }
        break;
    case 0x10B:
        dbgPrintf("REV. MODE  ");
        switch (menu->revMode) {
        case 0: dbgPrintf("OFF\n"); break;
        case 1: dbgPrintf("small\n"); break;
        case 2: dbgPrintf("mid1\n"); break;
        case 3: dbgPrintf("mid2\n"); break;
        case 4: dbgPrintf("long\n"); break;
        }
        break;
    case 12:
        if (menuAdjustValue(&menu->revVol[0], 0, 0x7F, 1)) {
            sndReverbSetMode(menu->revMode, menu->revVol[0], menu->revVol[1], menu->revVol[2]);
        }
        break;
    case 0x10C:
        dbgPrintf("REV. VOL_A %d\n", menu->revVol[0]);
        break;
    case 13:
        if (menuAdjustValue(&menu->revVol[1], 0, 0x7F, 1)) {
            sndReverbSetMode(menu->revMode, menu->revVol[0], menu->revVol[1], menu->revVol[2]);
        }
        break;
    case 0x10D:
        dbgPrintf("REV. VOL_B %d\n", menu->revVol[1]);
        break;
    case 14:
        if (menuAdjustValue(&menu->movieVol, 0, 200, 1)) {
            setMovieVolume(menu->movieVol);
        }
        break;
    case 0x10E:
        dbgPrintf("MOVIE VOL  %d\n", menu->movieVol);
        break;
    default:
        return 1;
    }
    return 0;
}

