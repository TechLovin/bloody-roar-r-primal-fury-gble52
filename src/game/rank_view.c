/* 0x8005C244-0x8006BEF8. GUESS: file name from the content, the original is unknown; boundaries from constant pools. */
#include "common.h"
#include "game/heap_task.h"
#include "game/dbg_menu.h"
#include "game/aram_file.h"
#include "game/pack.h"
#include "game/col_test.h"
#include "game/game.h"
#include "game/pause_menu.h"
#include "game/title.h"
#include "game/rank_view.h"
#include "game/script.h"
#include "game/sound.h"
#include "game/movie_audio.h"
#include "game/d_put.h"
#include "game/mc_main.h"
#include "stdio.h"
#include "string.h"


static s32 rankViewPage;

/* per-character record: wins[n] counts the wins against character n */
/* one row of a ranking table (rankingGetEntry) */
/* text at lbl_80181170: line buffers, then the character names */

static inline void copyTo(u32 n, void *src, void *dst) {
    memcpy(dst, src, n);
}

/* one entry per player */
/* two-player menu: same object as SelMenuB, one item list and cursor per player */

/* slot 5 is never listed; 4, 7, 9 and 14 only once their bit is set */

#define memcpy(d, s, n) copyTo(n, s, d)

#undef memcpy

void *rankViewCreate(s32 scriptArg) {
    s32 t;
    ScrTask *p;

    aramFileSetCacheFlags(0x2000);
    t = packOpen("fpack/game0003.fpk", 0);
    texIdSet(txgLoad("game/0150.txg", 0x800), 0x6E);
    packClose(t);
    aramFileSetCacheFlags(0);
    p = scrCreate("cmn/m_rank", 5, 0);
    if (p != NULL) {
        p->script.threads[1].regs[0] = scriptArg;
    }
    return p;
}

s32 rankViewInit(s32 arg0, s32 unused1) {
    RankView *view = (RankView *) arg0;
    view->unk7C = 0;
    view->unk80 = 0;
    view->unk84 = 0;
    view->unk88 = 0;
    return 0;
}

s32 rankViewUpdate(RankView *view, s32 unused1) {
    if (!(*(u32 *)&gameWork & 0x81)) {
        rankViewStart(view, rankViewPage);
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

s32 rankViewStart(RankView *view, s32 unused1) {
    view->unk88 = 0;
    sysWork.msgArgs[0] = 0;
    taskSendAll(0x10000);
    return 0;
}
