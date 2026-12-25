#ifndef AUTO_TEXT_80006680_H
#define AUTO_TEXT_80006680_H

#include "common.h"

extern char mainHeap[24];
extern f32 *sinTable;

void sysInitOS(void);
void mainReset(void);
void sysHeapInit(s32 arg0);
void mathInitTables(void);
s32 mathAtan2(f32 x, f32 y);
s32 vecGetYaw(void *arg0);
s32 vecGetPitch(void *arg0);
void vecFromAngles(f32 *out, s32 x, s32 y);
void vecFromAnglesScaled(f32 *out, s32 x, s32 y, f32 scale);
void vecBounce(f32 *v, f32 *w, f32 k);
void axisToEuler(f32 *arg0, f32 *arg1);
void mathAxisToRot(f32 *arg0, f32 *arg1);
void mathRotToAxis(f32 *out, f32 *in);

#endif
