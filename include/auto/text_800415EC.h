#ifndef AUTO_TEXT_800415EC_H
#define AUTO_TEXT_800415EC_H

#include "common.h"
#include "auto/text_8003B800.h"
#include "auto/text_8003CC08.h"

typedef struct CmdEntry {
    /* 0x00 */ u32 flags;
    /* 0x04 */ s16 priority;
    /* 0x06 */ s16 time;
    /* 0x08 */ s16 limit;
    /* 0x0C */ f32 dist;
    /* 0x10 */ s32 steps;
} CmdEntry;
void spAtkUpdate(Chr *p, int arg1);
void chrPrintSpAtk(Chr *arg0, s32 unused1);
void chrPrintJpAtk(Chr *arg0, s32 unused1);
void chrPrintThrow(Chr *arg0, s32 unused1);

#endif
