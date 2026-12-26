#ifndef AUTO_TEXT_8006BDA8_H
#define AUTO_TEXT_8006BDA8_H

#include "common.h"

/* The memory of the script cmn/m_rank. */
typedef struct RankView {
    u8 pad0[0x7C];
    s32 unk7C;
    s32 unk80;
    s32 unk84;
    s32 unk88;
} RankView;


void *rankViewCreate(s32 arg0);
s32 rankViewInit(s32 arg0, s32 unused1);
s32 rankViewUpdate(RankView *view, s32 unused1);
s32 fn_8006BEAC(s32 unused0, s32 unused1);
s32 fn_8006BEB4(s32 unused0, s32 unused1);
s32 rankViewStart(RankView *view, s32 arg1);

#endif
