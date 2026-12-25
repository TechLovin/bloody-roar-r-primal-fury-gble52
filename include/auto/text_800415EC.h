#ifndef AUTO_TEXT_800415EC_H
#define AUTO_TEXT_800415EC_H

#include "common.h"
#include "auto/text_8003B800.h"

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

void spAtkUpdate(Chr *p, int arg1);
void chrPrintSpAtk(Chr *arg0, s32 unused1);
void chrPrintJpAtk(Chr *arg0, s32 unused1);
void chrPrintThrow(Chr *arg0, s32 unused1);

#endif
