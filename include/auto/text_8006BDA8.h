#ifndef AUTO_TEXT_8006BDA8_H
#define AUTO_TEXT_8006BDA8_H

#include "common.h"

/* The memory of the script cmn/m_rank. */
typedef struct RankView {
    /* 0x00 */ u8 pad0[0x7C];
    /* 0x7C */ s32 unk7C;
    /* 0x80 */ s32 unk80;
    /* 0x84 */ s32 unk84;
    /* 0x88 */ s32 unk88;
} RankView;


void *rankViewCreate(s32 scriptArg);
s32 rankViewInit(s32 arg0, s32 unused1);
s32 rankViewUpdate(RankView *view, s32 unused1);
s32 fn_8006BEAC(s32 unused0, s32 unused1);
s32 fn_8006BEB4(s32 unused0, s32 unused1);
s32 rankViewStart(RankView *view, s32 unused1);

#endif
