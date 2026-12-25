#ifndef AUTO_TEXT_800415EC_H
#define AUTO_TEXT_800415EC_H

#include "common.h"

typedef struct CmdState {
    /* 0x0 */ s16 step;
    /* 0x2 */ s16 held;
    /* 0x4 */ s16 missed;
    /* 0x6 */ s16 total;
} CmdState;
typedef struct CmdEntry {
    /* 0x00 */ u32 flags;
    /* 0x04 */ s16 priority;
    /* 0x06 */ s16 time;
    /* 0x08 */ s16 limit;
    /* 0x0C */ f32 dist;
    /* 0x10 */ s32 steps;
} CmdEntry;
typedef struct CmdData {
    /* 0x00 */ u8 pad0[0x5C];
    /* 0x5C */ s32 base;
} CmdData;
typedef struct CmdVm {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ CmdData *data;
} CmdVm;
typedef struct CmdOwner {
    /* 0x00 */ u8 pad0[8];
    /* 0x08 */ CmdVm vm;
} CmdOwner;
typedef struct CmdPlayer {
    /* 0x000 */ u8 pad0[0x20];
    /* 0x020 */ u32 form;
    /* 0x024 */ u8 pad24[0xC];
    /* 0x030 */ CmdOwner *script;
    /* 0x034 */ u8 pad34[4];
    /* 0x038 */ struct CmdPlayer *enemy;
    /* 0x03C */ u8 pad3C[0xE0];
    /* 0x11C */ u32 chrFlags;
    /* 0x120 */ u32 actionFlags;
    /* 0x124 */ u32 stateFlags;
    /* 0x128 */ u8 pad128[0x246];
    /* 0x36E */ u16 padHeld;
    /* 0x370 */ u16 padPressed;
    /* 0x372 */ u8 pad372[4];
    /* 0x376 */ u16 padRecent;
    /* 0x378 */ u16 padRepeat;
    /* 0x37A */ u16 padHolding;
    /* 0x37C */ CmdState cmdStates[48];
    /* 0x4FC */ CmdEntry *cmds;
    /* 0x500 */ u32 spAtkFlags;
    /* 0x504 */ s16 spAtkPriority;
    /* 0x506 */ s16 spAtkTime;
    /* 0x508 */ u8 pad508[0x2D0];
    /* 0x7D8 */ u32 throwFlags;
    /* 0x7DC */ s16 throwPriority;
    /* 0x7DE */ s16 throwInputTime;
    /* 0x7E0 */ f32 throwDist;
    /* 0x7E4 */ s16 throwIndex;
    /* 0x7E8 */ u32 jpAtkFlags;
    /* 0x7EC */ s16 jpAtkPriority;
    /* 0x7EE */ s16 jpAtkTime;
    /* 0x7F0 */ f32 jpAtkDist;
} CmdPlayer;

void spAtkUpdate(CmdPlayer *p, int arg1);
void chrPrintSpAtk(char *arg0, s32 unused1);
void chrPrintJpAtk(char *arg0, s32 unused1);
void chrPrintThrow(char *arg0, s32 unused1);

#endif
