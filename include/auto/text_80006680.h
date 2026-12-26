#ifndef AUTO_TEXT_80006680_H
#define AUTO_TEXT_80006680_H

#include "common.h"

extern char mainHeap[24];
extern f32 *sinTable;

void sysInitOS(void);
void mainReset(void);
void sysHeapInit(s32 arg0);

#endif
