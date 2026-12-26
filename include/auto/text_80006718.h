#ifndef AUTO_TEXT_80006718_H
#define AUTO_TEXT_80006718_H

#include "dolphin/mtx.h"

#include "common.h"

void mathInitTables(void);
s32 mathAtan2(f32 x, f32 y);
s32 vecGetYaw(Vec *v);
s32 vecGetPitch(Vec *v);
void vecFromAngles(f32 *out, s32 x, s32 y);
void vecFromAnglesScaled(f32 *out, s32 x, s32 y, f32 scale);
void vecBounce(f32 *v, f32 *w, f32 k);
void axisToEuler(f32 *euler, f32 *axis);
void mathAxisToRot(f32 *rot, f32 *axis);
void mathRotToAxis(f32 *out, f32 *in);

#endif
