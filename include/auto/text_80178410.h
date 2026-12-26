#ifndef AUTO_TEXT_80178410_H
#define AUTO_TEXT_80178410_H

#include "common.h"

/* State of one sound channel (IMA ADPCM). */
typedef struct AdpcmState {
    /* 0x00 */ u8 *src;
    /* 0x04 */ s16 *dst;
    /* 0x08 */ s16 pred;
    /* 0x0A */ u8 padA;
    /* 0x0B */ u8 index;
    /* 0x0C */ u8 padC[4];
    /* 0x10 */ s16 *buf;
    /* 0x14 */ s16 *end;
} AdpcmState;
void hvqm4DecodeAudio(u8 *src, s16 *dst, s32 channels, u32 first, u32 count, AdpcmState *st);

#endif
