#ifndef AUTO_TEXT_800813F0_H
#define AUTO_TEXT_800813F0_H

#include "common.h"
#include "auto/text_800B083C.h"

/* State of a fighter's computer opponent: the global variables of its script. */
typedef struct Cpu {
    /* 0x00 */ u32 cpuFlags;
    /* 0x04 */ u32 autoFlags;
    /* 0x08 */ s16 state;
    /* 0x0A */ u8 guardCount;
    /* 0x0B */ u8 escapeCount;
    /* 0x0C */ u8 padC[4];
    /* 0x10 */ s32 seed; /* of lcgNext */
    /* 0x14 */ u32 keys;
    /* 0x18 */ s16 keyTime;
    /* 0x1A */ s16 frames;
    /* 0x1C */ s16 waitTime;
    /* 0x1E */ s16 waitHalf;
    /* 0x20 */ s16 enemyAct;
    /* 0x22 */ s16 rangeKind;
    /* 0x24 */ u16 tableFlags;
    /* 0x26 */ u8 pad26[0xA];
    /* 0x30 */ f32 *range;
    /* 0x34 */ s16 *waitTable;
    /* 0x38 */ u8 *reactTable;
    /* 0x3C */ u8 *guardTable;
    /* 0x40 */ u8 *hguardTable;
    /* 0x44 */ u8 *ukemiTable;
    /* 0x48 */ u8 *escapeTable;
    /* 0x4C */ u8 *fescapeTable;
    /* 0x50 */ u8 *leverTable;
    /* 0x54 */ u8 *throwTable;
    /* 0x58 */ u8 *ukemiAtkTable;
    /* 0x5C */ KeyRec keyRec;
} Cpu;

void cpuInitTask(void *a, char *p);
void cpuInitTables(void *unused, void **p);

#endif
