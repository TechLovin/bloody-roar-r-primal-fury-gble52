#ifndef AUTO_TEXT_8003D61C_H
#define AUTO_TEXT_8003D61C_H

#include "common.h"

typedef struct D8A4_Sub { u8 pad0[0x28]; u32 unk28; } D8A4_Sub;
typedef struct D8A4_Part { u32 model; u8 pad4[4]; void *formData; u8 *hitSetA; u8 *hitSetB; u8 *bodySet; u8 pad18[0x18]; } D8A4_Part;
typedef struct D8A4_Work { u8 pad0[4]; s32 index; u8 pad8[0x24]; D8A4_Sub *unk2C; u8 pad30[0x18]; D8A4_Part parts[4]; u8 pad108[0x40]; u8 *hitSetA; } D8A4_Work;

void chrDebugPrint(); /* no parameter list: callers pass different arguments */
void chrFree(D8A4_Work *obj);
s32 chrFindOther(s32 a0, s32 arg1);
s32 chrFindAttacker(u32 arg0, s32 arg1);
void chrSetEnemy(void *arg0, void *arg1);
s32 chrCount(s32 unused);

#endif
