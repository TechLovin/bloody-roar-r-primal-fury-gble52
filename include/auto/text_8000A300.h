#ifndef AUTO_TEXT_8000A300_H
#define AUTO_TEXT_8000A300_H

#include "common.h"
#include "dolphin/mtx.h"
#include "auto/text_8000984C.h"

typedef struct Vec4 {
    /* 0x00 */ f32 x, y, z, w;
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

/* A menu of the debug screens and the pause menus. */
typedef struct DbgMenu {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ u8 state;
    /* 0x03 */ u8 locked;
    /* 0x04 */ u8 cursorKind;
    /* 0x05 */ u8 moveKind; /* 0: up and down, 1: only half of the bits for up and down, 2: left and right */
    /* 0x06 */ u8 itemCount;
    /* 0x07 */ u8 cursor;
    /* 0x08 */ void (*drawItem)(void *, s32);
    /* 0x0C */ struct DbgMenu *parent; /* the menu that opened it, if it is a page */
    /* 0x10 */ void *arg;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ s16 unk16;
    /* 0x18 */ PadInput *pad; /* NULL: padAll */
} DbgMenu; /* size 0x1C; the menus have it at their start */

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
} Options; /* 0x5C */

/* The pause, and the page it shows. */
typedef struct PauseState {
    /* 0x00 */ s16 active; /* the fight stands still */
    /* 0x02 */ s16 state;  /* 0: running, 15: paused, negative: frames until it runs again */
    /* 0x04 */ s16 step;   /* runs one frame while paused; -1: no pause */
    /* 0x06 */ s16 hold;   /* frames left of a pause the game makes itself */
    /* 0x08 */ s32 (*update)(void *data, struct PadInput *pad);
    /* 0x0C */ void *data;
    /* 0x10 */ PadConfig *padConfig; /* to set again after the pause */
    /* 0x14 */ s32 unk14;
} PauseState;

/* What the debug menus set; saved with the options. */
typedef struct DbgOptions {
    /* 0x00 */ s16 debug; /* level: 0 is off */
    /* 0x02 */ s8 unk2;
    /* 0x03 */ s8 unk3;
    /* 0x04 */ u32 flags; /* DBG_ */
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ s16 chrFlags[4]; /* one per player, as in the arrays below */
    /* 0x14 */ s16 disp[4];
    /* 0x1C */ s16 touch[4]; /* which hit shapes to draw */
    /* 0x24 */ s16 mess[4];
    /* 0x2C */ s16 unk2C;
    /* 0x2E */ s16 stageDisp;
    /* 0x30 */ s16 stageTouch;
    /* 0x32 */ s16 stage;
    /* 0x34 */ s16 difficulty;
    /* 0x36 */ s16 type[4];
    /* 0x3E */ s16 body[4];
    /* 0x46 */ s16 life[4];
    /* 0x4E */ s16 cpu[4];
    /* 0x56 */ s16 viewDir; /* the model viewer */
    /* 0x58 */ s16 viewType;
    /* 0x5A */ s16 viewNo;
    /* 0x5C */ s16 viewBody;
    /* 0x5E */ s16 viewMotionType;
    /* 0x60 */ s16 escapeKey;
    /* 0x62 */ s16 escapeTime;
    /* 0x64 */ s16 escapeAuto;
    /* 0x66 */ s16 escapeCancel;
    /* 0x68 */ s16 hyperCancel;
    /* 0x6A */ s16 unk6A;
    /* 0x6C */ s32 unk6C; /* not saved */
} DbgOptions; /* size 0x70 */

/* flags of DbgOptions: what is drawn or runs, by the names in the pause menu */
#define DBG_GAUGE 0x4
#define DBG_EFFECT 0x8
#define DBG_MOJI 0x10
#define DBG_SHADOW 0x20
#define DBG_CPU 0x40
#define DBG_LIGHT 0x80
#define DBG_FOG 0x100

extern SysWork sysWork;
/* The settings of the screen, changed in a debug menu. */
typedef struct VideoConfig {
    /* 0x00 */ s32 resolution;
    /* 0x04 */ s32 buffer;
    /* 0x08 */ s32 gamma;
    /* 0x0C */ u8 padC[0x28];
    /* 0x34 */ s32 zList;
    /* 0x38 */ s32 zSort;
    /* 0x3C */ s32 xfb; /* the first frame buffer */
} VideoConfig;
extern VideoConfig videoConfig;
extern Options optionData;
extern DbgOptions dbgOptions;
extern PauseState pauseState;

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
