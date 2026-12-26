/* 0x8005A654-0x8005A7A4. GUESS: file name from the content, the original is unknown; boundaries from constant pools. */
#include "common.h"
#include "game/sys_init.h"
#include "game/heap_task.h"
#include "game/pad_input.h"
#include "game/dbg_menu.h"
#include "game/aram_file.h"
#include "game/pack.h"
#include "game/asset.h"
#include "game/model.h"
#include "game/light_fog.h"
#include "game/col_test.h"
#include "game/game.h"
#include "game/chr.h"
#include "game/replay_ranking.h"
#include "game/how_to.h"
#include "game/script.h"
#include "game/draw_test.h"
#include "game/sound.h"
#include "game/d_put.h"
#include "sysdolphin/baselib/cobj.h"
#include "sysdolphin/baselib/gobj.h"
#include "sysdolphin/baselib/gobjgxlink.h"
#include "sysdolphin/baselib/gobjobject.h"
#include "sysdolphin/baselib/gobjplink.h"
#include "sysdolphin/baselib/lobj.h"
#include "string.h"

static Txg *howToTexture;

s32 howToLoad(s32 unused) {
    s32 h;
    if (gameWork.mode != 1) {
        aramFileSetCacheFlags(0x2000);
        h = packOpen("fpack/game0003.fpk", 0);
        howToTexture = txgLoad("game/0150.txg", 0x800);
        texIdSet(howToTexture, 0x6e);
        packClose(h);
        aramFileSetCacheFlags(0);
    }
    return 0;
}

s32 howToInit(s32 workAddr, s32 unused1) {
    s32 *work = (s32 *) workAddr;
    work[0] = 0;
    work[1] = 0;
    work[2] = 0;
    work[3] = 0;
    fn_8005A768(work);
    return 0;
}

s32 fn_8005A718(s32 unused0, s32 unused1) {
    return 0;
}

s32 fn_8005A720(s32 unused0, s32 unused1) {
    return 0;
}

s32 howToFree(s32 unused0, s32 unused1) {
    if (gameWork.mode != 1) {
        assetFreeByData(howToTexture, 8);
    }
    return 0;
}

s32 fn_8005A768(s32 *work) {
    work[3] = 0;
    sysWork.msgArgs[0] = 0;
    taskSendAll(0x20000);
    return 0;
}
