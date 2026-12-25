#ifndef AUTO_TEXT_8000984C_H
#define AUTO_TEXT_8000984C_H

#include "common.h"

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

/* Work shared by the whole game: frame counters, the current message, scratch space. */
typedef struct SysWork {
    u8 identityMtx[0x30]; /* a Mtx, set by sysClearState; bytes, as the base of raw offsets where &sysWork gives other registers */
    s32 unk30;
    u32 frame;
    s32 unk38;
    u32 padCount;
    u8 pad40[4];
    s32 unk44;
    u8 pad48[4];
    s32 result;
    s32 unk50;
    s32 msgTarget; /* player whose tasks the message is for, 0 for all */
    s32 msg;
    s32 unk5C;
    s32 msgArg0;
    s32 msgArg1;
    s32 msgArg2;
    s32 msgArg3;
    s32 unk70;
    u8 pad74[0x3EC];
    f32 msgArgF0;
    f32 msgArgF1;
    f32 msgArgF2;
    f32 msgArgF3;
    f32 unk470;
    u8 pad474[0xAEC];
    f32 unkF60[4];
    f32 unkF70[4];
    u8 padF80[0x3E4];
    s32 unk1364;
    s32 unk1368;
    s32 unk136C;
    u32 flags;
} SysWork;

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

extern s16 optionData[46];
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
