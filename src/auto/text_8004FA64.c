/* 0x8004FA64-0x80051E30. Original file name unknown; boundaries from constant pools. */
#include "common.h"
#include "auto/text_80006680.h"
#include "auto/text_80007778.h"
#include "auto/text_800086DC.h"
#include "auto/text_8000984C.h"
#include "auto/text_8000A300.h"
#include "auto/text_8000EBC4.h"
#include "auto/text_80010120.h"
#include "auto/text_80013358.h"
#include "auto/text_80021D60.h"
#include "auto/text_80022F58.h"
#include "auto/text_8003CC08.h"
#include "auto/text_8004FA64.h"
#include "auto/text_8005C244.h"
#include "auto/text_8006BEF8.h"
#include "auto/text_8008DFB4.h"
#include "auto/text_800B083C.h"
#include "game/d_put.h"
#include "game/ochi_put.h"
#include "sysdolphin/baselib/class.h"
#include "sysdolphin/baselib/debug.h"
#include "sysdolphin/baselib/gobj.h"
#include "sysdolphin/baselib/initialize.h"
#include "sysdolphin/baselib/video.h"
#include "stdio.h"
#include "string.h"

#include <dolphin/gx.h>

typedef struct {
    char gpr;
    char fpr;
    char reserved[2];
    char *input_arg_area;
    char *reg_save_area;
} VaList[1];

#define va_start_(ap, fmt) __builtin_va_info(&ap)

static s32 dbgSelectStages[11] = {
    0, 0x1001, 0x1002, 0x1003, 4, 5, 6, 0x1007, 8, 0x1009, 0,
};
static s32 dbgSelectChars[18] = {
    0, 1, 2, 3, 4, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 0,
};
static s16 dbgSelectVoices[18] = {
    -1, 0x501, 0x502, 0x508, -1, 0x504, -1, 0x50a, -1, 0x506, 0x503, 0x507, 0x509, 0x505, -1, 0x50b, 0x500, 0x0,
};
char *chrNames[18] = {
    "COMMON", "ALICE", "BAKURYU", "BUSUZIMA", "CRONOS", "FANG", "GADO", "GANESHA", "JENNY",
    "KOHRYU", "LONG", "SHINA", "SHENLONG", "STUN", "URIKO", "URANUS", "XION", "YUGO",
};
static char *stageNames[11] = {
    "COMMON", "STAGE 1", "STAGE 2", "STAGE 3", "STAGE 4", "STAGE 5", "STAGE 6", "STAGE 7",
    "STAGE 8", "STAGE 9", NULL,
};
static s32 dbgSelectStage = -1;

/* not in the game, but its string is; GUESS: name and code */
void dbgSelectLoad(void) {
    scrCreate((s32) "game/select00", 0xB, 0);
}

s32 dbgSelectPreviewTask(s32 *self, u32 ev) {
    extern void viewCamCreate();
    extern void viewLightCreate();
    SelectLoader *loader = (SelectLoader *)self;
    s32 i;

    if (ev != 0) {
        if (ev & 1) {
            loader->state = 0xF0;
            return 1;
        }
        return 0;
    }
    switch (loader->state) {
    case 0xF1:
        break;
    case 0: {
        ScrTask *r;
        viewCamCreate();
        viewLightCreate(0, 0, 0);
        gameWork.fight = (FightWork *)heapAlloc((Blk **) mainHeap, sizeof(FightWork));
        memset(gameWork.fight, 0, sizeof(FightWork));
        r = scrCreate((s32)"game/player00", 0xC, 0);
        if (r != 0) {
            r->script.threads[1].regs[0] = (s32)gameWork.fight;
        }
        for (i = 0; i < gameWork.playerMax; i++) {
            loader->chr[i] = -1;
            loader->color[i] = -1;
            loader->unk_34[i] = 0;
            loader->step[i] = 0;
            loader->script[i] = 0;
        }
        loader->state++;
        break;
    }
    case 1:
    case 0xF0:
        loader->flags |= 0x20;
        if (sysWork.msgTarget == 0 && sysWork.msg == 0) {
            loader->flags &= ~0x20;
            for (i = 0; i < gameWork.playerMax; i++) {
                s32 status = loader->source->playerFlags[i];
                s32 a;
                s32 b;
                if (status == 0 || loader->source->decided[i] < 0) continue;
                switch (loader->step[i]) {
                case 0:
                    a = loader->source->chars[loader->source->cursor[i]] & 0xFF;
                    b = loader->source->color[i];
                    if (status & 0x20) break;
                    if (loader->chr[i] == a && loader->color[i] == b) break;
                    loader->unk_34[i] = 0;
                    loader->chr[i] = a;
                    loader->color[i] = b;
                    loader->step[i]++;
                    break;
                case 1:
                    gameWork.fight->msg = 0x17;
                    gameWork.fight->msgArg = i;
                    taskSendAll(0x100);
                    loader->step[i]++;
                    break;
                case 2:
                    loader->step[i]++;
                    break;
                case 3:
                    switch (i) {
                    case 0: assetFreeByFlags(0x4000000, 0x30000); break;
                    case 1: assetFreeByFlags(0x8000000, 0x30000); break;
                    case 2: assetFreeByFlags(0x10000000, 0x30000); break;
                    case 3: assetFreeByFlags(0x20000000, 0x30000); break;
                    }
                    loader->script[i] = 0;
                    loader->step[i]++;
                    if (loader->chr[i] == 0) loader->step[i] = 0;
                    break;
                case 4:
                    switch (i) {
                    case 2:
                        break;
                    case 0: gamePreload(-1, loader->chr[i], loader->color[i], -1, -1, 1); break;
                    case 1: gamePreload(-1, -1, -1, loader->chr[i], loader->color[i], 1); break;
                    }
                    loader->step[i]++;
                    break;
                case 5:
                    loader->script[i] = (s32) chrCreate(i, 0, loader->chr[i], loader->color[i], 0, 0x64, 2);
                    loader->step[i]++;
                    break;
                case 6:
                    loader->step[i]++;
                    break;
                case 7:
                    loader->step[i] = 0;
                    break;
                }
                if (loader->step[i] != 0) loader->flags |= 0x20;
            }
        }
        break;
    }
    switch (loader->state) {
    case 0:
    case 1:
        break;
    case 0xF0:
        if (!(loader->flags & 0x20)) loader->state = 0xF1;
    case 0xF1:
        viewCamFree();
        viewLightFree();
        heapFree((Blk **) mainHeap, (Blk *) ((s32)gameWork.fight));
        taskDelete(self);
        break;
    }
    return 0;
}

static inline s32 SelectFindStage(SelectWork *obj, s32 id) {
    s32 i;
    for (i = 0; i < 11; i++) {
        if (id != (obj->stages[i] & 0xFF)) continue;
        return i;
    }
    return 0;
}

static inline s32 SelectFindChara(SelectWork *obj, s32 id) {
    s32 i;
    for (i = 0; i < 18; i++) {
        s32 entry = obj->chars[i];
        s32 chara = entry & 0xFF;
        if (id != chara) continue;
        return i;
    }
    return 0;
}

static s32 dbgSelectChrs[4];
static s32 dbgSelectColors[4];
static s32 dbgSelectMembers[4][9];
static s32 dbgSelectMemberColors[4][9];

s32 dbgSelectInit(SelectWork *obj) {
    int i;
    int j;

    if (dbgSelectStage < 0) {
        for (i = 0; i < 4; i++) {
            dbgSelectChrs[i] = 0;
            dbgSelectColors[i] = 1;
            for (j = 0; j < 9; j++) {
                dbgSelectMembers[i][j] = 0;
                dbgSelectMemberColors[i][j] = 1;
            }
        }
        dbgSelectStage = 0;
        dbgSelectChrs[0] = 0x11;
        dbgSelectColors[0] = 0;
        dbgSelectChrs[1] = 0xB;
        for (j = 0; j < 9; j++) {
            dbgSelectMemberColors[0][j] = 0;
        }
    }
    obj->workFlags = 0;
    obj->state = 0;
    obj->unk4 = 0;
    obj->stages = dbgSelectStages;
    obj->chars = dbgSelectChars;
    obj->stageCount = 11;
    obj->charCount = 18;
    obj->stage = SelectFindStage(obj, dbgSelectStage);
    obj->stageDecided = 0;
    obj->decider = -1;
    for (i = 0; i < gameWork.playerMax; i++) {
        obj->playerFlags[i] = 0;
        obj->decided[i] = -1;
        if (!(gameWork.players[i].flags & 1)) continue;
        for (j = 0; j < 9; j++) {
            obj->memberCount[i] = 0;
            obj->members[i][j] = -1;
            obj->memberColors[i][j] = -1;
        }
        if (gameWork.players[i].state == 2) {
            obj->playerFlags[i] = 1;
            obj->decided[i] = 0;
            obj->cursor[i] = SelectFindChara(obj, dbgSelectChrs[i]);
            obj->color[i] = dbgSelectColors[i];
            if (gameWork.players[i].flags & 0x40) {
                obj->decided[i] = 1;
                obj->decider = i;
            }
            if (gameWork.mode == 8) {
                obj->playerFlags[i] = 0x10;
                obj->cursor[i] = SelectFindChara(obj, dbgSelectMembers[i][0]);
                obj->color[i] = dbgSelectMemberColors[i][0];
            }
        } else {
            obj->playerFlags[i] = 2;
            obj->decided[i] = -1;
            obj->cursor[i] = SelectFindChara(obj, gameWork.cpuChr);
            obj->color[i] = gameWork.cpuColor;
            if (gameWork.mode == 4) {
                obj->playerFlags[i] = 4;
                obj->cursor[i] = SelectFindChara(obj, dbgSelectChrs[i]);
                obj->color[i] = dbgSelectColors[i];
            }
            if (gameWork.mode == 7) {
                obj->playerFlags[i] = 8;
                obj->cursor[i] = SelectFindChara(obj, dbgSelectChrs[i]);
                obj->color[i] = dbgSelectColors[i];
            }
        }
    }
    sysWork.msgTarget = 0;
    sysWork.msg = 0;
    obj->workFlags |= 0x10;
    return 0;
}

s32 fn_8005082C(s32 unused0, s32 unused1) {
    return 0;
}

s32 dbgSelectHasStage(void) {
    switch (gameWork.mode) {
    case 2:
    case 5:
    case 6:
        if (gameCountActive(0)) {
            return 0;
        }
        return 1;
    case 0:
    case 1:
    case 3:
    case 4:
    case 7:
    case 8:
    case 10:
    case 11:
    case 12:
    case 13:
    default:
        return 1;
    }
}

void dbgSelectFixColors(SelectWork *obj) {
    s32 flags;
    s32 count;
    s32 i;
    s32 j;

    count = gameWork.playerMax;
    for (i = 0; i < count; i++) {
        flags = obj->playerFlags[i];
        if (flags != 0 && obj->decided[i] < 0) {
            if (flags & 2) {
                for (j = 0; j < count; j++) {
                    if (obj->playerFlags[j] != 0 && obj->decided[j] > 0
                        && (obj->chars[obj->cursor[j]] & 0xFF) == (obj->chars[obj->cursor[i]] & 0xFF)
                        && obj->color[j] == obj->color[i]) {
                        if (obj->color[i] == 0) {
                            obj->color[i]++;
                        } else {
                            obj->color[i] = 0;
                        }
                        gameWork.cpuColor = obj->color[i];
                        break;
                    }
                }
                obj->decided[i] = 1;
                if (!(obj->workFlags & 8)) {
                    sndRequest(0x300, dbgSelectVoices[obj->chars[obj->cursor[i]] & 0xFF], 0x7F00, 0xF);
                }
                return;
            }
            if (flags & 4) {
                obj->decided[i] = 0;
                return;
            }
            if (flags & 8) {
                obj->decided[i] = 0;
                return;
            }
        }
    }
}

static inline s32 SelectIsTaken(SelectWork *obj, s32 idx, s32 cursor) {
    s32 i;
    for (i = 0; i < obj->memberCount[idx]; i++) {
        if (obj->members[idx][i] == cursor) {
            return 1;
        }
    }
    return 0;
}

static inline s32 SelectFindCursor(SelectWork *obj, s32 id) {
    s32 i;
    for (i = 0; i < 18; i++) {
        if (id == (obj->chars[i] & 0xFF)) {
            return i;
        }
    }
    return 0;
}

s32 dbgSelectDecide(SelectWork *obj, s32 idx, s32 color) {
    extern u16 HSD_Rand();
    s32 id = -1;
    s32 i, cnt, target;
    s32 chr;

    if (obj->chars[obj->cursor[idx]] & 0x1000) {
        sndRequest(0x300, 3, 0x7F00, 0);
        return 0;
    }
    if (obj->playerFlags[idx] & 0x10) {
        if (SelectIsTaken(obj, idx, obj->cursor[idx])) {
            sndRequest(0x300, 3, 0x7F00, 0);
            return 0;
        }
    }
    sndRequest(0x300, 1, 0x7F00, 0);
    if (!(obj->workFlags & 8)) {
        sndRequest(0x300, dbgSelectVoices[id], 0x7F00, 5);
    }
    if ((obj->chars[obj->cursor[idx]] & 0xFF) == 0) {
        target = ((obj->charCount - 1) * (s32)HSD_Rand()) / 65536 + 1;
        id = 0;
        cnt = 0;
        i = 0;
        for (;;) {
            if (i >= obj->charCount) i = 0;
            if ((obj->chars[i] & 0xFF) != 0 && !(obj->chars[i] & 0x1000)) {
                if (!SelectIsTaken(obj, idx, i)) {
                    if (cnt == target) {
                        obj->cursor[idx] = i;
                        break;
                    }
                    cnt++;
                }
            }
            i++;
        }
    }
    if (id < 0) {
        id = obj->chars[obj->cursor[idx]] & 0xFF;
    }
    if (obj->playerFlags[idx] & 0x10) {
        dbgSelectMembers[idx][obj->memberCount[idx]] = id;
        chr = obj->chars[obj->cursor[idx]] & 0xFF;
        obj->members[idx][obj->memberCount[idx]] = chr;
        obj->memberColors[idx][obj->memberCount[idx]] = color;
        gameWork.players[idx].members[obj->memberCount[idx]] = chr;
        gameWork.players[idx].memberColors[obj->memberCount[idx]] = color;
        obj->memberCount[idx]++;
        if (obj->memberCount[idx] >= gameWork.winsNeeded) {
            gameWork.players[idx].flags |= 0x40;
            if (obj->decider < 0) {
                obj->decider = idx;
            }
            obj->decided[idx] = 1;
        } else {
            obj->cursor[idx] = SelectFindCursor(obj, dbgSelectMembers[idx][obj->memberCount[idx]]);
            obj->color[idx] = dbgSelectMemberColors[idx][obj->memberCount[idx]];
            obj->busyCount++;
        }
        return 1;
    }
    dbgSelectChrs[idx] = id;
    chr = obj->chars[obj->cursor[idx]] & 0xFF;
    for (i = 0; i < gameWork.playerMax; i++) {
        if (obj->playerFlags[i] != 0 && obj->decided[i] > 0 && chr == (obj->chars[obj->cursor[i]] & 0xFF) && obj->color[i] == color) {
            if (color == 0) {
                color++;
            } else {
                color = 0;
            }
            break;
        }
    }
    if (obj->decider < 0) {
        obj->decider = idx;
    }
    obj->color[idx] = color;
    obj->decided[idx] = 1;
    if (obj->playerFlags[idx] & 4) {
        gameWork.cpuChr = chr;
        gameWork.cpuColor = color;
    } else {
        gameWork.players[idx].flags |= 0x40;
        recordAddUse(&gameWork.players[idx], 0);
        gameWork.players[idx].chr = chr;
        gameWork.players[idx].color = color;
    }
    return 1;
}

s32 dbgSelectPlayer(SelectWork *obj, s32 idx, s32 unused) {
    s32 i = idx;
    if ((s32)obj->playerFlags[idx] == 0) {
        return -1;
    }
    obj->playerFlags[idx] &= ~0x20;
    if (obj->decided[idx] < 0) {
        obj->busyCount++;
        return 0;
    }
    if (obj->decided[idx] != 0) {
        return 0;
    }
    if (obj->playerFlags[idx] & 0xC) {
        i = obj->decider;
    }
    if (padStates[i].repeat & 0x10008) {
        sndRequest(0x300, 0, 0x7F00, 0);
        obj->cursor[idx]--;
    }
    if (padStates[i].repeat & 0x20004) {
        sndRequest(0x300, 0, 0x7F00, 0);
        obj->cursor[idx]++;
    }
    if (obj->cursor[idx] < 0) {
        obj->cursor[idx] = obj->charCount - 1;
    }
    if (obj->cursor[idx] >= obj->charCount) {
        obj->cursor[idx] = 0;
    }
    if ((padStates[i].pressed & 0x100) && dbgSelectDecide(obj, idx, 0) != 0) {
        return 1;
    }
    if ((padStates[i].pressed & 0x200) && dbgSelectDecide(obj, idx, 1) != 0) {
        return 1;
    }
    if (padStates[i].held & 0xF000F) {
        obj->playerFlags[idx] |= 0x20;
    }
    obj->busyCount++;
    return 0;
}

s32 dbgSelectDecideStage(SelectWork *obj) {
    extern u16 HSD_Rand();
    s32 n;
    s32 *tbl;
    s32 i, cnt, target;
    u32 v;
    if (obj->stages[obj->stage] & 0x1000) {
        sndRequest(0x300, 3, 0x7F00, 0);
        return 0;
    }
    dbgSelectStage = -1;
    if ((u8)obj->stages[obj->stage] == 0) {
        target = ((obj->stageCount - 1) * (s32)HSD_Rand()) / 65536;
        dbgSelectStage = 0;
        n = obj->stageCount;
        tbl = obj->stages;
        cnt = 0;
        i = 0;
        for (;;) {
            if (i >= n) i = 0;
            v = tbl[i];
            if ((u8)v != 0 && !(v & 0x1000)) {
                if (cnt == target) {
                    obj->stage = i;
                    break;
                }
                cnt++;
            }
            i++;
        }
    }
    gameWork.stage = (u8)obj->stages[obj->stage];
    if (dbgSelectStage < 0) {
        dbgSelectStage = gameWork.stage;
    }
    sndRequest(0x300, 1, 0x7F00, 0);
    obj->stageDecided = obj->stageDecided + 1;
    return 1;
}

static inline s32 checkCancel_800512BC(SelectWork *obj) {
    obj->workFlags &= ~1;
    if (gameWork.mode == 2 && gameWork.fightNo != 0) {
        return 0;
    }
    obj->workFlags |= 1;
    if (padAll.pressed & 0x10) {
        sndRequest(0x300, 5, 0x7F00, 0);
        obj->workFlags |= 2;
        return -1;
    }
    return 0;
}

static inline void SelectJoinPlayers(SelectWork *obj) {
    s32 i;
    for (i = 0; i < gameWork.playerMax; i++) {
        if ((gameWork.players[i].flags & 1) && (obj->playerFlags[i] & 2) && gameWork.players[i].state == 2) {
            obj->playerFlags[i] = 1;
            obj->decided[i] = 0;
            obj->cursor[i] = SelectFindCursor(obj, dbgSelectChrs[i]);
            obj->color[i] = dbgSelectColors[i];
        }
    }
}


s32 dbgSelectUpdate(SelectWork *obj, s32 arg1) {
    s32 i;
    s32 cnt;
    s32 done;
    if (checkCancel_800512BC(obj) != 0) {
        return -1;
    }
    SelectJoinPlayers(obj);
    switch (obj->state) {
    case 0:
        obj->busyCount = 0;
        cnt = 0;
        for (i = 0; i < gameWork.playerMax; i++) {
            if (dbgSelectPlayer(obj, i, arg1) > 0) {
                cnt++;
            }
        }
        if (cnt != 0) {
            dbgSelectFixColors(obj);
        }
        if (obj->busyCount == 0) {
            *(u32 *)&gameWork |= 1;
            if (dbgSelectHasStage()) {
                obj->state++;
            } else {
                obj->state = 0xF0;
            }
        }
        break;
    case 1:
        if (padStates[obj->decider].repeat & 0x10008) {
            sndRequest(0x300, 0, 0x7F00, 0);
            obj->stage--;
        }
        if (padStates[obj->decider].repeat & 0x20004) {
            sndRequest(0x300, 0, 0x7F00, 0);
            obj->stage++;
        }
        if (obj->stage < 0) {
            obj->stage = obj->stageCount - 1;
        }
        if (obj->stage >= obj->stageCount) {
            obj->stage = 0;
        }
        if ((padStates[obj->decider].pressed & 0x300) && dbgSelectDecideStage(obj) != 0) {
            done = 1;
        } else {
            done = 0;
        }
        if (done > 0) {
            obj->state = 0xF0;
        }
        break;
    case 0xF0:
        return 0;
    }
    return 1;
}

void textPrintf(u32 a, u32 b, s32 c, s32 fmt, ...) {
    extern void vsprintf(void *, s32, void *);
    struct { char b[0x100]; } buf;
    struct { VaList ap; } v;
    va_start_(v.ap, fmt);
    vsprintf(&buf, fmt, v.ap);
    textPutColor(c);
    textPutSize(a, b);
    textPutFlagsOr(1);
    textPutString((const char *) &buf);
    textPutFlagsAnd(-2);
}

static inline void dbgSelectDrawChars(SelectWork *obj, s32 unused1) {
    int i;
    textPutPos(0x32, 0x64);
    textPrintf(12, 12, -1, (s32) "SELECT CHARACTER\n");
    textPutPos(0x32, 0x96);
    for (i = 0; i < obj->charCount; i++) {
        u32 f = obj->chars[i];
        if (f & 0x1000) {
            textPrintf(12, 12, -1, (s32) "-\n", i);
        } else if ((f & 0xFF) == 0) {
            textPrintf(12, 12, -1, (s32) "RANDAM\n", i);
        } else {
            textPrintf(12, 12, -1, (s32) "%s\n", chrNames[f & 0xFF]);
        }
    }
}

static inline void dbgSelectDrawStages(SelectWork *obj, s32 unused1) {
    int i;
    textPutPos(0x190, 0x64);
    textPrintf(12, 12, -1, (s32) "SELECT STAGE\n");
    textPutPos(0x190, 0x96);
    for (i = 0; i < obj->stageCount; i++) {
        u32 f = obj->stages[i];
        if (f & 0x1000) {
            textPrintf(12, 12, -1, (s32) "-\n", i);
        } else if ((f & 0xFF) == 0) {
            textPrintf(12, 12, -1, (s32) "RANDAM\n", i);
        } else {
            textPrintf(12, 12, -1, (s32) "%s\n", stageNames[f & 0xFF]);
        }
    }
}

/* not in the game, but its strings are; GUESS: name and code */
void dbgSelectDrawLists(SelectWork *obj, s32 unused1) {
    dbgSelectDrawChars(obj, unused1);
    dbgSelectDrawStages(obj, unused1);
}

void dbgSelectDrawCursor(SelectWork *obj, int n, s32 unused) {
    int i;
    if (obj->playerFlags[n] == 0) return;
    textPutPos(n * 0x32 + 0x96, 0x96);
    for (i = 0; i < obj->charCount; i++) {
        if (i == obj->cursor[n]) {
            if (obj->playerFlags[n] & 9) {
                switch (obj->decided[n]) {
                case -1: break;
                case 0: textPrintf(12, 12, -1, (s32)"<%dP> ", n + 1); break;
                case 1: textPrintf(12, 12, -1, (s32)"%dP", n + 1); break;
                }
            }
            if (obj->playerFlags[n] & 6) {
                switch (obj->decided[n]) {
                case -1: break;
                case 0: textPrintf(12, 12, -1, (s32)"<CPU>"); break;
                case 1: textPrintf(12, 12, -1, (s32)"CPU"); break;
                }
            }
            if (obj->playerFlags[n] & 0x10) {
                switch (obj->decided[n]) {
                case -1: break;
                case 0:
                    textPrintf(12, 12, -1, (s32)"<%dP>\n", n + 1);
                    continue;
                }
            }
        }
        {
            int j;
            for (j = 0; j < gameWork.winsNeeded; j++) {
                if (i == obj->members[n][j]) {
                    textPrintf(12, 12, -1, (s32)"%dP-%d", n + 1, j + 1);
                    break;
                }
            }
        }
        textPrintf(12, 12, -1, (s32)"\n");
    }
}

static inline void dbgSelectDrawStageCursor(SelectWork *obj, s32 unused1) {
    int j;
    textPutPos(0x1F4, 0x96);
    for (j = 0; j < obj->stageCount; j++) {
        if (j == obj->stage) {
            if (obj->stageDecided == 0) {
                textPrintf(12, 12, -1, (s32) "<%dP>", obj->decider + 1);
            } else {
                textPrintf(12, 12, -1, (s32) "%dP", obj->decider + 1);
            }
        }
        textPrintf(12, 12, -1, (s32) "\n");
    }
}

s32 dbgSelectDraw(SelectWork *obj, s32 arg1) {
    int i;

    if (obj->workFlags & 1) {
        textPutPos(0x190, 0x190);
        textPrintf(12, 12, -1, (s32)("Z BUTTON:QUIT\n"));
    }
    switch (obj->state) {
    case 0:
        dbgSelectDrawChars(obj, arg1);
        for (i = 0; i < gameWork.playerMax; i++) {
            dbgSelectDrawCursor(obj, i, arg1);
        }
        break;
    default:
        dbgSelectDrawChars(obj, arg1);
        for (i = 0; i < gameWork.playerMax; i++) {
            dbgSelectDrawCursor(obj, i, arg1);
        }
        if (dbgSelectHasStage()) {
            dbgSelectDrawStages(obj, arg1);
            dbgSelectDrawStageCursor(obj, arg1);
        }
        break;
    }
    return 1;
}
