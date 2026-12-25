#ifndef AUTO_TEXT_80013F24_H
#define AUTO_TEXT_80013F24_H

#include "common.h"

void motFree(s32 arg0);
s32 motApplyFlip(s32 *arg0);
void motCopy(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
s32 motExists(s32 *arg0, s32 arg1);
u32 motBankGet(s32 *arg0, s32 arg1);
s32 motBindTracks(void *arg);
void motLerpKey(f32 *out, void *arg1, s32 idx, f32 t);
void fn_800160D0(void);
void motEvalTrack(void *arg0, f32 t, f32 t1, f32 t0);
void motDebugPrint(void *arg0);
void motPrintFlags(u32 *p);
s32 motRelocate(u8 *arg0);

#endif
