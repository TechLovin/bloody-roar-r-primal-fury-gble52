#ifndef AUTO_TEXT_801710F0_H
#define AUTO_TEXT_801710F0_H

#include "common.h"

/* Picture format in the movie file's header. */
typedef struct SeqInfo {
    /* 0x0 */ u16 width;
    /* 0x2 */ u16 height;
    /* 0x4 */ u8 hSamp;
    /* 0x5 */ u8 vSamp;
    /* 0x6 */ u8 pad6[2];
} SeqInfo;

/* The decoder's sequence object. */
typedef struct SeqObj {
    /* 0x0 */ void *work;
    /* 0x4 */ u16 width;
    /* 0x6 */ u16 height;
    /* 0x8 */ u8 hSamp;
    /* 0x9 */ u8 vSamp;
} SeqObj;

void setHVQPlaneDesc(void **arg0, s32 arg1, u8 arg2, u8 arg3);
s32 getBit(void *arg0);
void IpicLineDec(void *a, u8 *dst, s32 stride, void *p, s32 w);
void BpicPlaneDec(void *arg0, s32 arg1, s32 arg2, s32 arg3);
void HVQM4InitDecoder(void);
void HVQM4InitSeqObj(SeqObj *obj, SeqInfo *info);
s32 HVQM4BuffSize(SeqObj *obj);
void HVQM4SetBuffer(SeqObj *obj, u8 *work);
void HVQM4DecodeIpic(SeqObj *obj, u8 *arg1, u8 *arg2);
void HVQM4DecodePpic(SeqObj *obj, u8 *arg1, s32 arg2, s32 arg3);
void HVQM4DecodeBpic(SeqObj *obj, u8 *arg1, s32 arg2, s32 arg3, s32 arg4);

#endif
