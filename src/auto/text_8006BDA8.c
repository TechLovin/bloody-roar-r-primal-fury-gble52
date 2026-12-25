/* 0x8005C244-0x8006BEF8. Original file name unknown; boundaries from constant pools. */
#include "common.h"
#include "auto/text_8000709C.h"
#include "auto/text_8000984C.h"
#include "auto/text_8000C85C.h"
#include "auto/text_8000DDBC.h"
#include "auto/text_80017E34.h"
#include "auto/text_80022F58.h"
#include "auto/text_8004A6F8.h"
#include "auto/text_8005C244.h"
#include "auto/text_8006BDA8.h"
#include "auto/text_8006BEF8.h"
#include "auto/text_8008DFB4.h"
#include "auto/text_800E7A18.h"
#include "game/d_put.h"
#include "game/mc_main.h"
#include "stdio.h"
#include "string.h"

/* per-character record: wins[n] counts the wins against character n */
/* one row of a ranking table (rankingGetEntry) */
/* text at lbl_80181170: line buffers, then the character names */

static inline void cp8003F018(u32 n, void *src, void *dst) {
    memcpy(dst, src, n);
}

/* one entry per player */
/* two-player menu: same object as SelMenuB, one item list and cursor per player */

/* slot 5 is never listed; 4, 7, 9 and 14 only once their bit is set */

#define memcpy(d, s, n) cp8003F018(n, s, d)

#undef memcpy


void *rankViewCreate(s32 arg0) {
    s32 t;
    u8 *p;

    aramFileSetCacheFlags(0x2000);
    t = packOpen("fpack/game0003.fpk", 0);
    texIdSet(txgLoad((s32)"game/0150.txg", 0x800), 0x6E);
    packClose(t);
    aramFileSetCacheFlags(0);
    p = scrCreate((s32)"cmn/m_rank", 5, 0);
    if (p != NULL) {
        *(s32 *)(*(u8 **)(p + 0x18) + 0x68) = arg0;
    }
    return p;
}

s32 rankViewInit(s32 arg0, s32 unused1) {
    M2C_FIELD(arg0, s32 *, 0x7C) = 0;
    M2C_FIELD(arg0, s32 *, 0x80) = 0;
    M2C_FIELD(arg0, s32 *, 0x84) = 0;
    M2C_FIELD(arg0, s32 *, 0x88) = 0;
    return 0;
}

s32 rankViewUpdate(s32 a, s32 unused1) {
    extern s32 rankViewPage;
    if (!(*(u32 *)&gameWork & 0x81)) {
        rankViewStart((void *) a, rankViewPage);
        rankViewPage += 1;
        return 0;
    }
    return 1;
}

s32 fn_8006BEAC(s32 unused0, s32 unused1) {
    return 0;
}

s32 fn_8006BEB4(s32 unused0, s32 unused1) {
    return 0;
}

s32 rankViewStart(void *arg0, s32 arg1) {
    *(s32 *)((u8 *)arg0 + 0x88) = 0;
    sysWork.msgArgs[0] = 0;
    taskSendAll(0x10000);
    return 0;
}
