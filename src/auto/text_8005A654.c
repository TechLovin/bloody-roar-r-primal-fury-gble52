/* 0x8005A654-0x8005A7A4. Original file name unknown; boundaries from constant pools. */
#include "common.h"
#include "auto/text_80006680.h"
#include "auto/text_80007778.h"
#include "auto/text_8000984C.h"
#include "auto/text_8000A300.h"
#include "auto/text_8000C85C.h"
#include "auto/text_8000DDBC.h"
#include "auto/text_8000EBC4.h"
#include "auto/text_80010120.h"
#include "auto/text_80013358.h"
#include "auto/text_80017E34.h"
#include "auto/text_80022F58.h"
#include "auto/text_8003CC08.h"
#include "auto/text_8003DD68.h"
#include "auto/text_8005A654.h"
#include "auto/text_8006BEF8.h"
#include "auto/text_80087A28.h"
#include "auto/text_8008DFB4.h"
#include "game/d_put.h"
#include "sysdolphin/baselib/cobj.h"
#include "sysdolphin/baselib/gobj.h"
#include "sysdolphin/baselib/gobjgxlink.h"
#include "sysdolphin/baselib/gobjobject.h"
#include "sysdolphin/baselib/gobjplink.h"
#include "sysdolphin/baselib/lobj.h"
#include "string.h"

static s32 howToTexture;

s32 howToLoad(void) {
    s32 h;
    s32 pad[2];
    if (gameWork.mode != 1) {
        aramFileSetCacheFlags(0x2000);
        h = packOpen("fpack/game0003.fpk", 0);
        howToTexture = txgLoad((s32)"game/0150.txg", 0x800);
        texIdSet(howToTexture, 0x6e);
        packClose(h);
        aramFileSetCacheFlags(0);
    }
    return 0;
}

s32 howToInit(s32 arg0, s32 unused1) {
    M2C_FIELD(arg0, s32 *, 0) = 0;
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, s32 *, 8) = 0;
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
    fn_8005A768((void *) arg0);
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

s32 fn_8005A768(void *arg0) {
    *(s32 *)((char *)arg0 + 0xC) = 0;
    sysWork.msgArgs[0] = 0;
    taskSendAll(0x20000);
    return 0;
}
