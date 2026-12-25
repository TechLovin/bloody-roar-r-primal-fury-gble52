#ifndef AUTO_TEXT_801710F0_H
#define AUTO_TEXT_801710F0_H

#include "common.h"

void setHVQPlaneDesc(void **arg0, s32 arg1, u8 arg2, u8 arg3);
s32 getBit(void *arg0);
void IpicLineDec(void *a, u8 *dst, s32 stride, void *p, s32 w);
void BpicPlaneDec(void *arg0, s32 arg1, s32 arg2, s32 arg3);
void HVQM4InitDecoder(void);
void HVQM4InitSeqObj(void *arg0, void *arg1);
s32 HVQM4BuffSize(void *arg0);
void HVQM4DecodeIpic(u8 **arg0, u8 *arg1, u8 *arg2);
void HVQM4DecodePpic(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void HVQM4DecodeBpic(u8 **arg0, u8 *arg1, s32 arg2, s32 arg3, s32 arg4);

#endif
