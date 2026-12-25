#ifndef AUTO_TEXT_8000984C_H
#define AUTO_TEXT_8000984C_H

#include "common.h"
#include "dolphin/mtx.h"

/* One controller after padUpdate; padAll combines all of them. */
typedef struct PadInput {
    u32 flags;
    f32 stickX;
    f32 stickY;
    f32 subStickX;
    f32 subStickY;
    f32 analogL;
    f32 analogR;
    u32 last;
    u32 repeat;
    u32 held;
    u32 pressed;
    u32 released;
    s32 stickLen;
    s32 unk34;
    s32 err;
    s32 resetTimer;
} PadInput;

typedef struct Vec4 {
    f32 x, y, z, w;
} Vec4;

/* Work shared by the whole game: frame counters, the current message and its arguments, scratch space.
   The arguments are arrays by type; each message uses the entries it needs. */
typedef struct SysWork {
    /* 0x0000 */ Mtx identityMtx;
    /* 0x0030 */ s32 retraceCount;
    /* 0x0034 */ u32 frame;
    /* 0x0038 */ s32 renderCount;
    /* 0x003C */ u32 padCount;
    /* 0x0040 */ u8 pad40[4];
    /* 0x0044 */ s32 sysMode; /* what gameMain runs: 2 movie, 3 and 4 title, 5 and 6 game, 9 debug tests, 10 end */
    /* 0x0048 */ s32 testMode; /* 0 fight, 1 test menu, 2 effects, 4 menus, 6 viewer */
    /* 0x004C */ s32 result;
    /* 0x0050 */ s32 unk50;
    /* 0x0054 */ s32 msgTarget; /* player whose tasks the message is for, 0 for all */
    /* 0x0058 */ s32 msg;
    /* 0x005C */ s32 menuResult;
    /* 0x0060 */ s32 msgArgs[256];
    /* 0x0460 */ f32 msgFloats[256];
    /* 0x0860 */ void *msgPtrs[256];
    /* 0x0C60 */ Mtx workMtx[16];
    /* 0x0F60 */ Vec4 workVec[64];
    /* 0x1360 */ s32 unk1360;
    /* 0x1364 */ s32 country;
    /* 0x1368 */ s32 language;
    /* 0x136C */ s32 discError;
    /* 0x1370 */ u32 flags;
} SysWork; /* 0x1374 */

extern PadInput padAll;
extern PadInput padStates[4];
extern SysWork sysWork;
extern u8 videoConfig[];
extern u8 padConfig[0x20];

/* A menu of the debug screens and the pause menus. */
typedef struct DbgMenu {
    s16 unk0;
    u8 state;
    u8 locked;
    u8 cursorKind;
    u8 moveKind; /* 0: up and down, 1: only half of the bits for up and down, 2: left and right */
    u8 itemCount;
    u8 cursor;
    void (*drawItem)(void *, s32);
    u8 padC[4];
    void *arg;
    s16 unk14;
    s16 unk16;
    PadInput *pad; /* NULL: padAll */
} DbgMenu;

/* The options, and what has been unlocked. The names follow the texts of the option, cheat and
   debug menus. saveData.options is a copy. */
typedef struct Options {
    /* 0x00 */ s8 initials[3];    /* the last name entered in the ranking */
    /* 0x03 */ s8 unk3;
    /* 0x04 */ s16 comStrength;
    /* 0x06 */ s16 stereo;
    /* 0x08 */ s16 masterVolume;
    /* 0x0A */ s16 seVolume;
    /* 0x0C */ s16 bgmVolume;
    /* 0x0E */ s16 unkE;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ s16 unk12;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ s16 unk16;
    /* 0x18 */ s16 pauseOn;
    /* 0x1A */ s16 unk1A;
    /* 0x1C */ s16 autoSave;
    /* 0x20 */ u32 moviesSeen;     /* bit n: the movie of character n */
    /* 0x24 */ u32 unlockedChrs;   /* 1: character 9, 2: 14, 4: 7, 8: 4, 0x10: 5 */
    /* 0x28 */ u32 unlockedCheats; /* same bits as cheats */
    /* 0x2C */ u32 unlockedModes;  /* 1: movie player, 2: COM battle */
    /* 0x30 */ s16 life;           /* "PLAYER STRENGTH" */
    /* 0x32 */ s16 winsNeeded;
    /* 0x34 */ s16 teamSize;
    /* 0x36 */ s16 roundTime;      /* 0-4: 20, 40, 60, 90 seconds, no limit */
    /* 0x38 */ s16 sound;          /* 0: none, 1: effects, 2: music, 3: both */
    /* 0x3A */ s16 walls;          /* 7: they do not break */
    /* 0x3C */ s16 blood;          /* 0: none, 0x80 from the option menu */
    /* 0x3E */ s16 chrFlags[4];
    /* 0x46 */ s16 unk46;
    /* 0x48 */ s16 rumble[4];
    /* 0x50 */ s16 unk50;
    /* 0x52 */ s16 unk52;
    /* 0x54 */ u32 cheats;         /* count only while gameWork.cheatsOn is set */
    /* 0x58 */ s16 nextUnlock;     /* what the next "You've unlocked" message gives, -1: all given */
    /* 0x5A */ s16 unk5A;
} Options;                         /* size: 0x5C */

extern Options optionData;
extern s16 dbgOptions[56];
extern s16 pauseState[12];

void padInit(void);
void padRetraceCallback(s32 unused0);
void padSetDefaultConfig(u8 *arg0);
u8 *padSetConfig(); /* no parameter list: callers pass different arguments */
void padFlush(void);
void padClear(void);
void padUpdate(void);
void dbgPrintPad(PadInput *pad);
void padRumbleSet(u8 arg0, s32 arg1);
void padRumbleStopAll(void);
void padRumblePlay(s32 a, s32 b, s32 unused2);
void dbgMenuInit(DbgMenu *menu, void *drawItem, s8 itemCount);
void dbgMenuRun(DbgMenu *o);
s32 menuAdjustValue(s16 *arg0, s16 arg1, s16 arg2, s32 arg3);
s32 menuAdjustNumber(s16 *arg0, s16 arg1, s16 arg2, s32 arg3);
s32 menuAdjustValueDir(s16 *arg0, s16 arg1, s16 arg2, s32 arg3);
void dbgPrintOnOff(s32 unused, s32 a);
void sysClearState(void);
s16 fn_8000ABE8(s32 a);
void pauseHold(); /* no parameter list: callers pass different arguments */
void pauseInit(); /* no parameter list: callers pass different arguments */
void pauseExit(void);
s32 pauseUpdate(PadInput *pad);
void sysInitHSD(void);

#endif
