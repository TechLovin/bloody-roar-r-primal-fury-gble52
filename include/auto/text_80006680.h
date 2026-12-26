#ifndef AUTO_TEXT_80006680_H
#define AUTO_TEXT_80006680_H

#include "common.h"
#include "auto/text_80007778.h"

extern Heap mainHeap;
extern f32 *sinTable;

void sysInitOS(void);
void mainReset(void);
void sysHeapInit(s32 size);

#endif
