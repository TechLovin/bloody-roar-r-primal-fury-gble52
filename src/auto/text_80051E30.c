/* 0x80051E30-0x8005A654. Original file name unknown; boundaries from constant pools. */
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
#include "auto/text_80051E30.h"
#include "auto/text_8006BEF8.h"
#include "auto/text_80089318.h"
#include "auto/text_8008DFB4.h"
#include "game/d_put.h"
#include "sysdolphin/baselib/cobj.h"
#include "sysdolphin/baselib/gobj.h"
#include "sysdolphin/baselib/gobjgxlink.h"
#include "sysdolphin/baselib/gobjobject.h"
#include "sysdolphin/baselib/gobjplink.h"
#include "sysdolphin/baselib/lobj.h"
#include "string.h"
#include "sysdolphin/baselib/random.h"

static s32 selectChrs[4];
static s32 selectColors[4];
static s32 selectMembers[4][9];
static s32 selectMemberColors[4][9];
static s32 selectModelChrs[4];
static s32 selectRandomChrs[4];

/* row placement: the centred layout (flag 1) starts one line lower than the others */
#define MENU_SPRITE_ROW(p, row)                                       \
    if (view->flags & 1) {                                            \
        (p)->h = 0x14;                                                \
        (p)->y = (y + (p)->h * ((row) + 1) - 12 + gap * (row)) << 16; \
    } else {                                                          \
        (p)->h = 0x18;                                                \
        (p)->y = (y + (p)->h * (row) - 12 + gap * (row)) << 16;       \
    }



/* Sprite frames of each ring entry: ring icon, picked portrait and name. */
static const u8 charIcons[20] = {
    0x10, 0x01, 0x04, 0x05, 0x0D, 0x14, 0x08, 0x0C, 0x06, 0x0E,
    0x02, 0x0A, 0x09, 0x07, 0x0F, 0x03, 0x0B, 0x00, 0x11, 0x00,
};
static const u8 charPicks[20] = {
    0x10, 0x01, 0x04, 0x05, 0x0D, 0x12, 0x08, 0x0C, 0x06, 0x0E,
    0x02, 0x0A, 0x13, 0x07, 0x0F, 0x03, 0x0B, 0x00, 0x11, 0x00,
};
static const u8 charNames[20] = {
    0x10, 0x01, 0x04, 0x05, 0x0D, 0x00, 0x08, 0x0C, 0x06, 0x0E,
    0x02, 0x0A, 0x09, 0x07, 0x0F, 0x03, 0x0B, 0x00, 0x11, 0x00,
};

/* characters of the players and their teams at the start */
static const s32 selectDefaultChrs[4][9] = {
    { 17, 1, 2, 6, 11, 0, 0, 0, 0 },
    { 11, 6, 2, 1, 17, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
};
static const s16 selectDefaultColors[4] = { 0, 1, 0, 0 };

/* which options the menu shows: start, stage, handicap, time, rounds; by game mode */
static const s32 selectOptionsArcade[5] = { 1, 0, 0, 1, 1 };
static const s32 selectOptionsVersus[5] = { 1, 1, 1, 1, 1 };
static const s32 selectOptionsMode7[5] = { 1, 1, 0, 1, 1 };
static const s32 selectOptionsMode8[5] = { 1, 1, 1, 1, 0 };
static const s32 selectOptionsMode9[5] = { 1, 0, 0, 1, 0 };
static const s32 selectOptionsMode4[5] = { 1, 1, 0, 0, 0 };

/* places of the members of a team */
static const s32 selectTeamX[5] = { 260, 220, 260, 220, 260 };
static const s32 selectTeamY[5] = { 0x780000, 0xB80000, 0xF80000, 0x1380000, 0x1780000 };

/* picture of each stage */
static const u8 selectStagePics[11] = { 9, 0, 1, 2, 3, 4, 5, 6, 7, 8, 10 };

static s32 selectStages[11] = {
    0, 1, 2, 3, 4, 5, 6, 7, 0x1008, 0x1009, 0x100A,
};
static s32 selectChars[19] = {
    0, 1, 2, 3, 0x1004, 0x1005, 6, 0x1007, 8, 0x1009, 10, 12, 11, 13, 0x100F, 14, 16, 17, 0x1012,
};
static s16 selectVoices[19] = {
    -1, 0x501, 0x502, 0x508, 0x50D, 0x50F, 0x504, 0x50C, 0x50A, 0x50E, 0x506, 0x507, 0x503, 0x509, 0x510, 0x505, 0x50B, 0x500, -1,
};
static s32 selectStage = -1;
static s32 selectOption = 4; /* handicap */

ScrTask *selectCreate(s32 scriptArg) {
    s32 a;
    ScrTask *r;
    aramFileSetCacheFlags(0x2000);
    a = packOpen("fpack/game0000.fpk", 0);
    texIdSet(txgLoad((s32)("game/0010.txg"), 0x800), 0x6A);
    packClose(a);
    aramFileSetCacheFlags(0);
    aramFileSetCacheFlags(0x2000);
    a = packOpen("fpack/game0003.fpk", 0);
    texIdSet(txgLoad((s32)("game/0070.txg"), 0x800), 0x6B);
    texIdSet(txgLoad((s32)("game/0160.txg"), 0x800), 0x69);
    packClose(a);
    aramFileSetCacheFlags(0);
    r = scrCreate((s32)("game/select01"), 3, 0);
    if (r != 0) {
        r->script.threads[1].regs[0] = scriptArg;
    }
    return r;
}

s32 selectPreviewTask(SelectLoader *loader, u32 flag) {
    SelectView *parent = loader->parent;
    SelectWork *source = loader->source;
    s32 i;

    if (flag != 0) {
        if (flag & 1) {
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
        selectCamCreate();
        selectLightCreate(0, 0, 0);
        gameWork.fight = (FightWork *)heapAlloc(&mainHeap, sizeof(FightWork));
        memset(gameWork.fight, 0, sizeof(FightWork));
        r = scrCreate((s32) "game/player00", 0xC, 0);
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
        source->workFlags |= 0x20;
        if (sysWork.msgTarget == 0 && sysWork.msg == 0) {
            source->workFlags &= ~0x20;
            for (i = 0; i < gameWork.playerMax; i++) {
                s32 status = source->playerFlags[i];
                s32 a;
                s32 b;
                if (status == 0 || source->decided[i] < 0) continue;
                switch (gameWork.mode) {
                case 2:
                case 5:
                case 6:
                case 9:
                    if (status & 2) continue;
                    break;
                }
                switch (loader->step[i]) {
                case 0:
                    if (i == parent->players[0]) {
                        if (parent->previewWait[0] != 0) {
                            parent->previewWait[0]--;
                            break;
                        }
                        if (parent->flags & 0x1000000) {
                            loader->chr[i] = 0;
                            loader->step[i]++;
                            break;
                        }
                    } else if (i == parent->players[1]) {
                        if (parent->previewWait[1] != 0) {
                            parent->previewWait[1]--;
                            break;
                        }
                        if (parent->flags & 0x2000000) {
                            loader->chr[i] = 0;
                            loader->step[i]++;
                            break;
                        }
                    }
                    a = source->chars[source->cursor[i]] & 0xFF;
                    b = source->color[i];
                    if (status & 0x20) break;
                    if (loader->chr[i] != a || loader->color[i] != b) {
                        if (i == parent->players[0]) {
                            parent->flags |= 0x400;
                        } else if (i == parent->players[1]) {
                            parent->flags |= 0x800;
                        }
                        loader->unk_34[i] = 0;
                        loader->chr[i] = a;
                        loader->color[i] = b;
                        loader->step[i]++;
                        selectModelChrs[i] = a;
                    } else if (gameWork.chrs[i] != 0) {
                        gameWork.chrs[i]->moveSetFlags &= ~2;
                    }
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
                    if (loader->chr[i] == 0 || loader->chr[i] == 0x12 ||
                        (loader->chr[i] != 5 && (source->chars[source->cursor[i]] & 0x1000))) {
                        loader->step[i] = 0;
                        if (i == parent->players[0]) {
                            parent->flags &= ~0x400;
                            if (parent->flags & 0x1000000) loader->step[i] = -1;
                        } else if (i == parent->players[1]) {
                            parent->flags &= ~0x800;
                            if (parent->flags & 0x2000000) loader->step[i] = -1;
                        }
                    }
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
                    loader->script[i] = (s32)chrCreate(i, 0, loader->chr[i], loader->color[i],
                                                         gameWork.players[i].chrFlags, parent->flags, 2);
                    loader->step[i]++;
                    break;
                case 6:
                    loader->step[i]++;
                    break;
                case 7:
                    if (loader->chr[i] == (s32)(source->chars[source->cursor[i]] & 0xFF)) {
                        gameWork.chrs[i]->moveSetFlags &= ~2;
                    }
                    if (i == parent->players[0]) {
                        parent->flags &= ~0x400;
                    } else if (i == parent->players[1]) {
                        parent->flags &= ~0x800;
                    }
                    loader->step[i] = 0;
                    break;
                }
                if (loader->step[i] > 0) source->workFlags |= 0x20;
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
        selectCamFree();
        selectLightFree();
        heapFree(&mainHeap, (void *) ((s32)gameWork.fight));
        taskDelete(loader);
        break;
    }
    return 0;
}

int selectFindSlot(SelectWork *work, int chr) {
    int i;
    if (chr == 5) {
        return 5;
    }
    for (i = 0; i < 18; i++) {
        if (chr == work->chars[i]) {
            return i;
        }
    }
    for (i = 0; i < 18; i++) {
        if (!(work->chars[i] & 0x1000)) {
            return i;
        }
    }
    return 0;
}


/* Slot of a character in the character list, or the first one that isn't locked.
   Same search as selectFindSlot, expanded in place. */
static inline int findChara(SelectWork *obj, int id) {
    int i;
    if (id == 5) {
        return 5;
    }
    for (i = 0; i < 18; i++) {
        int chara = obj->chars[i];
        if (id == chara) {
            return i;
        }
    }
    for (i = 0; i < 18; i++) {
        if (!(obj->chars[i] & 0x1000)) {
            return i;
        }
    }
    return 0;
}

/* Slot of a stage in the stage list, or the first one that isn't locked. */
static inline int findStage(SelectWork *obj, int stage) {
    int i;
    for (i = 0; i < 11; i++) {
        int entry = obj->stages[i];
        if (stage == entry) {
            return i;
        }
    }
    for (i = 1; i < 11; i++) {
        if (!(obj->stages[i] & 0x1000)) {
            return i;
        }
    }
    return 0;
}

static s32 selectUnused;
static s32 selectCount; /* times this screen was opened */

s32 selectInit(SelectWork *obj, SelectView *par, s32 unused2) {
    s32 selectInitSprites(SelectWork *obj, SelectView *par, s32 unused2);
    int i, j;

    if (selectStage < 0) {
        for (i = 0; i < 4; i++) {
            selectChrs[i] = selectDefaultChrs[i][0];
            selectColors[i] = selectDefaultColors[i];
            selectRandomChrs[i] = 0;
            for (j = 0; j < 9; j++) {
                selectMembers[i][j] = selectDefaultChrs[i][j];
                selectMemberColors[i][j] = selectDefaultColors[i];
            }
        }
        selectStage = 0;
    } else {
        for (i = 0; i < 4; i++) {
            if (gameWork.players[i].flags & 0x40) {
                if (selectRandomChrs[i] != 0) {
                    selectChrs[i] = selectRandomChrs[i];
                }
            } else if (selectRandomChrs[i] != 0) {
                selectChrs[i] = 0;
            }
            if ((selectChrs[i] == 5 || selectChrs[i] == 0x1005) && !(gameWork.players[i].flags & 0x40)) {
                selectChrs[i] = 0x11;
                selectColors[i] = selectDefaultColors[i];
            }
            for (j = 0; j < 9; j++) {
                if (selectMembers[i][j] == 5 || selectMembers[i][j] == 0x1005) {
                    selectMembers[i][j] = 0x11;
                    selectMemberColors[i][j] = selectDefaultColors[i];
                }
            }
        }
    }
    obj->workFlags = 0;
    obj->state = 0;
    obj->unk4 = 0;
    obj->stages = selectStages;
    obj->chars = selectChars;
    obj->stageCount = 11;
    obj->charCount = 19;
    obj->stage = findStage(obj, selectStage);
    obj->stageDecided = 0;
    obj->decider = -1;
    for (i = 0; i < gameWork.playerMax; i++) {
        obj->playerFlags[i] = 0;
        obj->decided[i] = -1;
        if (gameWork.players[i].flags & 1) {
            for (j = 0; j < 9; j++) {
                obj->memberCount[i] = 0;
                obj->members[i][j] = -1;
                obj->memberColors[i][j] = -1;
            }
            if (gameWork.players[i].state == 2) {
                obj->playerFlags[i] = 1;
                obj->decided[i] = 0;
                obj->cursor[i] = findChara(obj, selectChrs[i]);
                obj->color[i] = selectColors[i];
                if (gameWork.players[i].flags & 0x40) {
                    obj->decided[i] = 1;
                    obj->decider = i;
                }
                if (gameWork.mode == 8) {
                    obj->playerFlags[i] |= 0x10;
                    obj->cursor[i] = findChara(obj, selectMembers[i][0]);
                    obj->color[i] = selectMemberColors[i][0];
                }
                if (gameWork.mode == 9) {
                    obj->playerFlags[i] |= 0x40;
                    obj->cursor[i] = findChara(obj, selectMembers[i][0]);
                    obj->color[i] = selectMemberColors[i][0];
                }
            } else {
                obj->playerFlags[i] = 2;
                obj->decided[i] = -1;
                obj->cursor[i] = findChara(obj, selectChrs[i]);
                obj->color[i] = gameWork.cpuColor;
                if (gameWork.mode == 4) {
                    obj->playerFlags[i] |= 4;
                    obj->cursor[i] = findChara(obj, selectChrs[i]);
                    obj->color[i] = selectColors[i];
                }
                if (gameWork.mode == 7) {
                    obj->playerFlags[i] |= 8;
                    obj->cursor[i] = findChara(obj, selectChrs[i]);
                    obj->color[i] = selectColors[i];
                }
                if (gameWork.mode == 9) {
                    obj->playerFlags[i] |= 0x40;
                    obj->cursor[i] = findChara(obj, selectMembers[i][0]);
                    obj->color[i] = selectMemberColors[i][0];
                }
            }
        }
    }
    sysWork.msgTarget = 0;
    sysWork.msg = 0;
    obj->workFlags |= 0x10;
    if (obj->workFlags & 0x10) {
        SelectLoader *loader = (SelectLoader *)taskCreate(5, selectPreviewTask, sizeof(SelectLoader));
        loader->state = 0;
        loader->source = obj;
        loader->parent = par;
    }
    selectClearWork(par);
    selectInitIcons(obj);
    selectInitSprites(obj, par, unused2);
    if (gameWork.mode == 2 && gameWork.fightNo != 0) {
        obj->workFlags |= 0x40;
        obj->workFlags &= ~1;
    } else {
        obj->workFlags |= 1;
    }
    selectUnused = 0;
    selectCount++;
    return 0;
}

s32 fn_80053D18(s32 unused0, s32 unused1, s32 unused2) {
    return 0;
}

s32 fn_80053D20(void) {
    switch (gameWork.mode) {
    case 5:
    case 6:
        gameCountActive(0);
        return 0;
    case 2:
        gameCountActive(0);
        return 1;
    case 9:
        gameCountActive(0);
        return 1;
    case 0:
    case 1:
    case 10:
    case 11:
    case 12:
    case 13:
        return 0;
    case 3:
    case 4:
    case 7:
    case 8:
        return 1;
    default:
        return 0;
    }
}

void selectMarkSame(SelectWork *a, SelectView *b, s32 c) {
    s32 r0 = a->chars[a->cursor[b->players[0]]];
    s32 r8 = a->chars[a->cursor[b->players[1]]];
    s32 r9 = a->color[b->players[0]];
    s32 r10 = a->color[b->players[1]];
    s32 i, j;
    if (a->playerFlags[c] & 0x50) {
        if (!(b->flags & 0x4000)) {
            Obj2d *p = b->sameMark[0];
            p->flags |= 0x10000;
            b->flags &= ~0x10000;
            for (i = 0; i < gameWork.playerMax; i++) {
                if (a->playerFlags[i] != 0) {
                    for (j = 0; j < a->memberCount[i]; j++) {
                        if (r0 == a->chars[a->members[i][j]]
                            && (i == b->players[0] || a->memberColors[i][j] == r9)) {
                            p->flags &= ~0x10000;
                            b->flags |= 0x10000;
                        }
                    }
                }
            }
        }
        if (!(b->flags & 0x8000)) {
            Obj2d *p = b->sameMark[1];
            p->flags |= 0x10000;
            b->flags &= ~0x20000;
            for (i = 0; i < gameWork.playerMax; i++) {
                if (a->playerFlags[i] != 0) {
                    for (j = 0; j < a->memberCount[i]; j++) {
                        if (r8 == a->chars[a->members[i][j]]
                            && (i == b->players[1] || a->memberColors[i][j] == r10)) {
                            p->flags &= ~0x10000;
                            b->flags |= 0x20000;
                        }
                    }
                }
            }
        }
        return;
    }
    if (b->flags & 0x8000) {
        Obj2d *p = b->sameMark[0];
        p->flags |= 0x10000;
        b->flags &= ~0x10000;
        if (r0 == r8 && r9 == r10) {
            p->flags &= ~0x10000;
            b->flags |= 0x10000;
        }
    }
    if (b->flags & 0x4000) {
        Obj2d *p = b->sameMark[1];
        p->flags |= 0x10000;
        b->flags &= ~0x20000;
        if (r0 == r8 && r9 == r10) {
            p->flags &= ~0x10000;
            b->flags |= 0x20000;
        }
    }
}

void selectNextPlayer(SelectWork *obj) {
    s32 i;
    s32 flags;
    for (i = 0; i < gameWork.playerMax; i++) {
        flags = obj->playerFlags[i];
        if (flags != 0 && obj->decided[i] < 0) {
            if (flags & 2) {
                obj->decided[i] = 1;
            }
            flags = obj->playerFlags[i];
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

static inline s32 isTeamPick(SelectWork *obj, s32 slot, s32 idx) {
    s32 j;
    for (j = 0; j < obj->memberCount[slot]; j++) {
        if (obj->members[slot][j] == idx) {
            return 1;
        }
    }
    return 0;
}

/* Character id of one entry in the select list. */
static inline s32 getCharaId(SelectWork *obj, s32 idx) {
    return obj->chars[idx] & 0xFF;
}

s32 selectDecide(SelectWork *obj, SelectView *par, s32 slot, s32 color) {
    s32 idx, i, j, v;
    s32 sp[2] = { 0x10000, 0x20000 };
    u32 random = 0;

    v = obj->chars[obj->cursor[slot]];
    if ((v & 0xFF) == 0) {
        random = 1;
        do {
            do {
                idx = ((obj->charCount - 2) * (u16) HSD_Rand()) / 65536 + 1;
                v = obj->chars[idx];
            } while ((v & 0xFF) == 0 || (v & 0xFF) == 0x12 || (v & 0x1000));
        } while (isTeamPick(obj, slot, idx));
        obj->cursor[slot] = idx;
        v = obj->chars[obj->cursor[slot]];
        if (obj->playerFlags[slot] & 0x50) {
            for (i = 0; i < gameWork.playerMax; i++) {
                if (obj->playerFlags[i] != 0 && i != slot) {
                    for (j = 0; j < obj->memberCount[i]; j++) {
                        if (v == (u8)obj->chars[obj->members[i][j]] && obj->memberColors[i][j] == color) {
                            if (color == 0) {
                                color++;
                            } else {
                                color = 0;
                            }
                            break;
                        }
                    }
                }
            }
        } else {
            for (i = 0; i < gameWork.playerMax; i++) {
                if (obj->playerFlags[i] != 0 && obj->decided[i] > 0 && v == (u8)obj->chars[obj->cursor[i]] && obj->color[i] == color) {
                    if (color == 0) {
                        color++;
                    } else {
                        color = 0;
                    }
                    break;
                }
            }
        }
    } else if (v == 0x12) {
        sndRequest(0x300, 3, 0x7F00, 0);
        return 0;
    } else if (par->flags & sp[slot]) {
        sndRequest(0x300, 3, 0x7F00, 0);
        return 0;
    }
    v = obj->chars[obj->cursor[slot]] & 0xFF;
    if (obj->playerFlags[slot] & 0x50) {
        sndRequest(0x300, 1, 0x7F00, 0);
        if (!(obj->workFlags & 8)) {
            if (slot == 0) {
                sndRequest(0x300, selectVoices[obj->cursor[slot]], 0x7F00, 5);
            } else if (slot == 1) {
                sndRequest(0x300, selectVoices[obj->cursor[slot]] + 0x30, 0x7F00, 5);
            }
        }
        if (random) {
            selectMembers[slot][obj->memberCount[slot]] = 0;
        } else {
            selectMembers[slot][obj->memberCount[slot]] = v;
        }
        selectMemberColors[slot][obj->memberCount[slot]] = color;
        gameWork.players[slot].members[obj->memberCount[slot]] = v;
        gameWork.players[slot].memberColors[obj->memberCount[slot]] = color;
        obj->members[slot][obj->memberCount[slot]] = obj->cursor[slot];
        obj->memberColors[slot][obj->memberCount[slot]] = color;
        obj->memberCount[slot]++;
        gameWork.players[slot].chr = v;
        opponentsForPlayer(&gameWork.players[slot], 0);
        if (obj->memberCount[slot] >= gameWork.winsNeeded) {
            if (obj->playerFlags[slot] & 0x10) {
                gameWork.players[slot].flags |= 0x40;
            }
            if (obj->decider < 0) {
                obj->decider = slot;
            }
            obj->cursor[slot] = v;
            obj->color[slot] = color;
            obj->decided[slot] = 1;
        } else {
            if (random) {
                obj->cursor[slot] = 0;
                selectMembers[slot][obj->memberCount[slot]] = 0;
            } else {
                selectMembers[slot][obj->memberCount[slot]] = v;
            }
            obj->busyCount++;
        }
    } else {
        if (random) {
            selectChrs[slot] = 0;
            selectRandomChrs[slot] = v;
        } else {
            selectChrs[slot] = v;
            selectRandomChrs[slot] = 0;
        }
        selectColors[slot] = color;
        sndRequest(0x300, 1, 0x7F00, 0);
        if (!(obj->workFlags & 8)) {
            if (slot == 0) {
                sndRequest(0x300, selectVoices[obj->cursor[slot]], 0x7F00, 5);
            } else if (slot == 1) {
                sndRequest(0x300, selectVoices[obj->cursor[slot]] + 0x30, 0x7F00, 5);
            }
        }
        if (obj->decider < 0) {
            obj->decider = slot;
        }
        obj->color[slot] = color;
        obj->decided[slot] = 1;
        if (obj->playerFlags[slot] & 4) {
            gameWork.cpuChr = v;
            gameWork.cpuColor = color;
            opponentsForPlayer(&gameWork.players[slot], 0);
        } else if (obj->playerFlags[slot] & 8) {
            gameWork.players[slot].chr = v;
            gameWork.players[slot].color = color;
            opponentsForPlayer(&gameWork.players[slot], 0);
        } else {
            gameWork.players[slot].flags |= 0x40;
            gameWork.players[slot].chr = v;
            gameWork.players[slot].color = color;
            opponentsForPlayer(&gameWork.players[slot], 0);
        }
    }
    return 1;
}

/* Input words of one entry in the pad table. */
static inline u32 padEntry_unk20(s32 i) {
    return padStates[i].repeat;
}

static inline u32 padEntry_unk24(s32 i) {
    return padStates[i].held;
}

static inline u32 padEntry_unk28(s32 i) {
    return padStates[i].pressed;
}

/* Moves unk58[idx] to the previous or next usable entry; the buttons depend on the side. */
static inline void moveCursor(SelectWork *obj, SelectView *par, s32 idx, s32 port) {
    s32 next, prev;
    u32 pressed;

    if (idx == par->players[0]) {
        if (par->flags & 1) {
            prev = 0x50009;
            next = 0xA0006;
        } else {
            prev = 0x60005;
            next = 0x9000A;
        }
    } else if (idx == par->players[1]) {
        if (par->flags & 1) {
            prev = 0x9000A;
            next = 0x60005;
        } else {
            prev = 0xA0006;
            next = 0x50009;
        }
    }
    pressed = padEntry_unk20(port);
    if (prev & pressed) {
        sndRequest(0x300, 0, 0x7F00, 0);
        do {
            obj->cursor[idx]--;
            if (obj->cursor[idx] < 0) {
                obj->cursor[idx] = obj->charCount - 1;
            }
        } while (obj->chars[obj->cursor[idx]] & 0x1000);
        selectMoveLeft(obj, par, idx, prev);
        selectMarkSame(obj, par, idx);
    } else if (next & pressed) {
        sndRequest(0x300, 0, 0x7F00, 0);
        do {
            obj->cursor[idx]++;
            if (obj->cursor[idx] >= obj->charCount) {
                obj->cursor[idx] = 0;
            }
        } while (obj->chars[obj->cursor[idx]] & 0x1000);
        selectMoveLeft(obj, par, idx, next);
        selectMarkSame(obj, par, idx);
    }
}

s32 selectPlayer(SelectWork *obj, SelectView *par, s32 idx, s32 unused) {
    s32 i = idx;
    if (obj->playerFlags[idx] == 0) {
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
    if (idx == par->players[0] && par->wait[0] != 0) {
        par->wait[0]--;
        obj->busyCount++;
        return 0;
    }
    if (idx == par->players[1] && par->wait[1] != 0) {
        par->wait[1]--;
        obj->busyCount++;
        return 0;
    }
    if (obj->playerFlags[idx] & 0xC) {
        i = obj->decider;
    }
    if (idx == par->players[0] && par->moveWait[0] != 0) {
        par->moveWait[0]--;
    } else if (idx == par->players[1] && par->moveWait[1] != 0) {
        par->moveWait[1]--;
    } else {
        moveCursor(obj, par, idx, i);
    }
    if (idx == par->players[0]) {
        if (par->flags & 0x400) {
            goto end;
        }
    } else if (idx == par->players[1]) {
        if (par->flags & 0x800) {
            goto end;
        }
    }
    if (padEntry_unk28(i) & 0x100) {
        if (selectDecide(obj, par, idx, obj->color[idx]) != 0) {
            selectNextMember(obj, par, idx);
            selectMarkSame(obj, par, idx);
            return 1;
        }
        selectMarkSame(obj, par, idx);
    }
    if (padEntry_unk28(i) & 0x800) {
        if (obj->color[idx] == 0) {
            obj->color[idx] = 1;
        } else if (obj->color[idx] == 1) {
            obj->color[idx] = 0;
        }
        selectMarkSame(obj, par, idx);
    }
end:
    if (padEntry_unk24(i) & 0xF000F) {
        obj->playerFlags[idx] |= 0x20;
    }
    obj->busyCount++;
    return 0;
}

s32 selectDecideStage(SelectWork *work) {
    s32 *tbl = work->stages;
    s32 idx;
    u32 v;
    if (tbl[work->stage] & 0x1000) {
        sndRequest(0x300, 3, 0x7F00, 0);
        return 0;
    }
    selectStage = -1;
    if ((u8)work->stages[work->stage] == 0) {
        selectStage = 0;
        do {
            do {
                idx = ((work->stageCount - 2) * (u16) HSD_Rand()) / 65536 + 1;
                v = work->stages[idx];
            } while ((u8)v == 0);
        } while (v & 0x1000);
        work->stage = idx;
    }
    gameWork.stage = (u8)work->stages[work->stage];
    if (selectStage < 0) {
        selectStage = gameWork.stage;
    }
    work->stageDecided = work->stageDecided + 1;
    return 1;
}

s32 selectOptionShown(SelectView *view, s32 idx) {
    switch (gameWork.mode) {
    case 2:
        if (view->flags & 1) {
            return selectOptionsVersus[idx];
        }
        return selectOptionsArcade[idx];
    case 3:
        return selectOptionsVersus[idx];
    case 7:
        return selectOptionsMode7[idx];
    case 8:
        return selectOptionsMode8[idx];
    case 9:
        return selectOptionsMode9[idx];
    case 4:
        return selectOptionsMode4[idx];
    case 5: return 0;
    case 6: return 0;
    case 10: return 0;
    case 11: return 0;
    case 12: return 0;
    case 13: return 0;
    default:
        return 0;
    }
}

/* texts of the options */
static char *selectStartText = "       START";
static char *selectStageTexts[11] = {
    "   STAGE   RANDOM", "   STAGE  STAGE 1", "   STAGE  STAGE 2", "   STAGE  STAGE 3",
    "   STAGE  STAGE 4", "   STAGE  STAGE 5", "   STAGE  STAGE 6", "   STAGE  STAGE 7",
    "   STAGE  STAGE 8", "   STAGE  STAGE 9", "   STAGE  STAGE 10",
};
static char *selectHandicapText = "HANDICAP";
static char *selectTimeTexts[5] = {
    "    TIME     20", "    TIME     40", "    TIME     60", "    TIME     90",
    "    TIME  INFINITE",
};
static char *selectRoundTexts[6] = {
    "  ROUNDS  ERROR", "   ROUND      1", "  ROUNDS      2", "  ROUNDS      3",
    "  ROUNDS      4", "  ROUNDS      5",
};

/* not in the game, but its string is; GUESS: name and code */
void selectSetCpuText(Obj2d *p) {
    p->text = "     CPU";
}

static char *selectGaugeTexts[9] = {
    "", "@", "@@", "@@@", "@@@@", "@@@@@", "@@@@@@", "@@@@@@@", "@@@@@@@@",
};
static char *selectArrowText = ">";

s32 selectSetOptions(SelectWork *work, SelectView *view, s32 op) {
    s32 x;
    s32 y;
    s32 gap;
    Obj2d *p;
    u32 color;
    u32 color1;
    u32 color2;
    s32 left;
    s32 right;

    if (view->flags & 1) {
        x = 0x140;
        y = 0x12C;
        gap = 0;
    } else if (view->flags & 2) {
        x = 0xA0;
        y = 0xC2;
        gap = 8;
    } else {
        x = 0x1D0;
        y = 0xC2;
        gap = 8;
    }
    switch (op) {
    case 10:
        p = view->label[0];
        p->x = (x - p->w * 9) << 16;
        MENU_SPRITE_ROW(p, 0);
        p->color = 0xFF802000;
        p->destColor = 0xFF8020FF;
        p->colorTime = 0x28;
        p->animFlags |= 4;
        p->text = selectStartText;

        p = view->arrow[0];
        p->x = (x + p->w) << 16;
        p->w = -p->w;
        if (view->flags & 1) {
            p->h = 0x14;
        } else {
            p->h = 0x18;
        }
        p->color = 0xFF8020FF;
        p->text = selectArrowText;
        p->flags |= 0x10000;

        p = view->arrow[1];
        p->x = (x + p->w * 9) << 16;
        if (view->flags & 1) {
            p->h = 0x14;
        } else {
            p->h = 0x18;
        }
        p->color = 0xFF8020FF;
        p->text = selectArrowText;
        p->flags |= 0x10000;
        break;
    case 20:
        p = view->label[0];
        p->color = 0xFFFFFFFF;
        p->destColor = 0x808080FF;
        p->colorTime = 0x1E;
        p->animFlags |= 4;
        break;
    case 11:
        if (selectOptionShown(view, 1)) {
            color = 0x808080FF;
        } else {
            color = 0x202020FF;
        }
        p = view->label[1];
        p->x = (x - p->w * 9) << 16;
        MENU_SPRITE_ROW(p, 1);
        p->color = color - 0xFF;
        p->destColor = color;
        p->colorTime = 0x28;
        p->animFlags |= 4;
        p->text = selectStageTexts[work->stage];
        break;
    case 1:
        p = view->label[1];
        p->text = selectStageTexts[work->stage];
        break;
    case 12:
        if (selectOptionShown(view, 2)) {
            color = 0x808080FF;
            color1 = 0xFF4040FF;
            color2 = 0x4040FFFF;
            switch (selectOption) {
            case 0: break;
            case 1: gameWork.players[0].life = 0x46; gameWork.players[1].life = 0x82; break;
            case 2: gameWork.players[0].life = 0x50; gameWork.players[1].life = 0x78; break;
            case 3: gameWork.players[0].life = 0x5a; gameWork.players[1].life = 0x6e; break;
            case 4: gameWork.players[0].life = 0x64; gameWork.players[1].life = 0x64; break;
            case 5: gameWork.players[0].life = 0x6e; gameWork.players[1].life = 0x5a; break;
            case 6: gameWork.players[0].life = 0x78; gameWork.players[1].life = 0x50; break;
            case 7: gameWork.players[0].life = 0x82; gameWork.players[1].life = 0x46; break;
            }
        } else {
            color = 0x202020FF;
            color1 = 0x202020FF;
            color2 = 0x202020FF;
        }
        p = view->label[2];
        p->x = (x - p->w * 9) << 16;
        MENU_SPRITE_ROW(p, 2);
        p->color = color - 0xFF;
        p->destColor = color;
        p->colorTime = 0x28;
        p->animFlags |= 4;
        p->text = selectHandicapText;

        left = selectOption;
        right = 8 - left;
        p = view->gauge[0];
        p->x = (x + p->w) << 16;
        MENU_SPRITE_ROW(p, 2);
        p->color = color1 - 0xFF;
        p->destColor = color1;
        p->colorTime = 0x28;
        p->animFlags |= 4;
        p->text = selectGaugeTexts[left];

        p = view->gauge[1];
        p->x = (x + p->w * left + p->w) << 16;
        MENU_SPRITE_ROW(p, 2);
        p->color = color2 - 0xFF;
        p->destColor = color2;
        p->colorTime = 0x28;
        p->animFlags |= 4;
        p->text = selectGaugeTexts[right];
        break;
    case 2:
        left = selectOption;
        right = 8 - left;
        p = view->gauge[0];
        p->text = selectGaugeTexts[left];
        p = view->gauge[1];
        p->x = (x + p->w * left + p->w) << 16;
        p->text = selectGaugeTexts[right];
        break;
    case 13:
        if (selectOptionShown(view, 3)) {
            color = 0x808080FF;
        } else {
            color = 0x202020FF;
        }
        p = view->label[3];
        p->x = (x - p->w * 9) << 16;
        MENU_SPRITE_ROW(p, 3);
        p->color = color - 0xFF;
        p->destColor = color;
        p->colorTime = 0x28;
        p->animFlags |= 4;
        p->text = selectTimeTexts[gameWork.roundTime];
        break;
    case 3:
        p = view->label[3];
        p->text = selectTimeTexts[gameWork.roundTime];
        break;
    case 14:
        if (selectOptionShown(view, 4)) {
            color = 0x808080FF;
        } else {
            color = 0x202020FF;
        }
        p = view->label[4];
        p->x = (x - p->w * 9) << 16;
        MENU_SPRITE_ROW(p, 4);
        p->color = color - 0xFF;
        p->destColor = color;
        p->colorTime = 0x28;
        p->animFlags |= 4;
        p->text = selectRoundTexts[gameWork.winsNeeded];
        break;
    case 4:
        p = view->label[4];
        p->text = selectRoundTexts[gameWork.winsNeeded];
        break;
    }
    return 0;
}

s32 selectChangeOption(SelectWork *work, SelectView *view, s32 delta) {
    Obj2d *p;
    if (delta < 0) {
        p = view->arrow[0];
        p->destW = p->w;
        p->w = p->w << 1;
        p->destH = p->h;
        p->destColor = 0xFF8020FF;
        p->color = -1;
        p->sizeTime = 4;
        p->colorTime = 4;
        p->animFlags |= 0x24;
    } else if (delta > 0) {
        p = view->arrow[1];
        p->destW = p->w;
        p->w = p->w << 1;
        p->destH = p->h;
        p->destColor = 0xFF8020FF;
        p->color = -1;
        p->sizeTime = 4;
        p->colorTime = 4;
        p->animFlags |= 0x24;
    }
    view->wait[0] = 4;
    switch (view->option) {
    case 0:
        break;
    case 1:
        sndRequest(0x300, 8, 0x7F00, 0);
        do {
            work->stage += delta;
            if (work->stage < 0) {
                work->stage = work->stageCount - 1;
            }
            if (work->stage >= work->stageCount) {
                work->stage = 0;
            }
        } while (work->stages[work->stage] & 0x1000);
        selectSetOptions(work, view, 1);
        selectSlideStage(work, view, delta);
        break;
    case 2:
        sndRequest(0x300, 8, 0x7F00, 0);
        selectOption += delta;
        if (selectOption < 1) {
            selectOption = 1;
        }
        if (selectOption >= 8) {
            selectOption = 7;
        }
        switch (selectOption) {
        case 0: break;
        case 1: gameWork.players[0].life = 0x46; gameWork.players[1].life = 0x82; break;
        case 2: gameWork.players[0].life = 0x50; gameWork.players[1].life = 0x78; break;
        case 3: gameWork.players[0].life = 0x5a; gameWork.players[1].life = 0x6e; break;
        case 4: gameWork.players[0].life = 0x64; gameWork.players[1].life = 0x64; break;
        case 5: gameWork.players[0].life = 0x6e; gameWork.players[1].life = 0x5a; break;
        case 6: gameWork.players[0].life = 0x78; gameWork.players[1].life = 0x50; break;
        case 7: gameWork.players[0].life = 0x82; gameWork.players[1].life = 0x46; break;
        }
        selectSetOptions(work, view, 2);
        break;
    case 3:
        sndRequest(0x300, 8, 0x7F00, 0);
        gameWork.roundTime += delta;
        if (gameWork.roundTime < 0) {
            gameWork.roundTime = 4;
        }
        if (gameWork.roundTime >= 5) {
            gameWork.roundTime = 0;
        }
        selectSetOptions(work, view, 3);
        break;
    case 4:
        sndRequest(0x300, 8, 0x7F00, 0);
        gameWork.winsNeeded += delta;
        if (gameWork.winsNeeded < 1) {
            gameWork.winsNeeded = 5;
        }
        if (gameWork.winsNeeded >= 6) {
            gameWork.winsNeeded = 1;
        }
        selectSetOptions(work, view, 4);
        break;
    }
    return 0;
}

s32 selectUpdateOptions(SelectWork *work, SelectView *view, s32 unused2) {
    u32 a = padStates[work->decider].repeat;
    u32 b;
    if ((a & 0x10008) && !(a & 0xC0003)) {
        sndRequest(0x300, 7, 0x7F00, 0);
        do {
            view->option = view->option - 1;
            if (view->option < 0) {
                view->option = 4;
            }
            if (view->option >= 5) {
                view->option = 0;
            }
        } while (selectOptionShown(view, view->option) == 0);
        selectMoveOption(work, view, unused2);
    } else if ((a & 0x20004) && !(a & 0xC0003)) {
        sndRequest(0x300, 7, 0x7F00, 0);
        do {
            view->option = view->option + 1;
            if (view->option < 0) {
                view->option = 4;
            }
            if (view->option >= 5) {
                view->option = 0;
            }
        } while (selectOptionShown(view, view->option) == 0);
        selectMoveOption(work, view, unused2);
    }
    b = padStates[work->decider].repeat;
    if ((b & 0x80002) && !(b & 0x3000C)) {
        if (selectChangeOption(work, view, 1) != 0) {
            return 1;
        }
        goto end;
    }
    if ((b & 0x40001) && !(b & 0x3000C)) {
        if (selectChangeOption(work, view, -1) != 0) {
            return 1;
        }
        goto end;
    }
    if (padStates[work->decider].pressed & 0x500) {
        if (view->flags & 1) {
            if (selectDecideStage(work) != 0) {
                sndRequest(0x300, 1, 0x7F00, 0);
                view->option = 0;
                selectMoveOption(work, view, unused2);
                selectSetOptions(work, view, 0x14);
                return 1;
            }
            sndRequest(0x300, 3, 0x7F00, 0);
            goto end;
        }
        sndRequest(0x300, 1, 0x7F00, 0);
        view->option = 0;
        selectMoveOption(work, view, unused2);
        selectSetOptions(work, view, 0x14);
        return 1;
    }
end:
    return 0;
}

s32 selectAnimRandom(SelectWork *obj, SelectView *par, s32 unused2);

static inline s32 checkAbort55BD0(SelectWork *work, SelectView *view) {
    if (work->workFlags & 0x20) {
        return 0;
    }
    if (gameWork.mode == 2 && view->fightNo != 0) {
        return 0;
    }
    if (padAll.pressed & 0x200) {
        sndRequest(0x300, 5, 0x7F00, 0);
        sysWork.flags |= 0x20;
        work->workFlags |= 2;
        return -1;
    }
    return 0;
}

static inline void updateEntries55BD0(SelectWork *work, SelectView *view) {
    s32 i;
    for (i = 0; i < gameWork.playerMax; i++) {
        if ((gameWork.players[i].flags & 1) && work->playerFlags[i] == 2 && gameWork.players[i].state == 2) {
            work->playerFlags[i] = 1;
            work->decided[i] = 0;
            work->cursor[i] = selectFindSlot(work, selectChrs[i]);
            work->color[i] = selectColors[i];
            selectMoveRight(work, view, i);
        }
    }
}

static inline s32 hasNextScene55BD0(void) {
    switch (gameWork.mode) {
    case 5:
    case 6:
        gameCountActive(0);
        return 0;
    case 2:
        gameCountActive(0);
        return 1;
    case 9:
        gameCountActive(0);
        return 1;
    case 0:
    case 1:
    case 10:
    case 11:
    case 12:
    case 13:
        return 0;
    case 3:
    case 4:
    case 7:
    case 8:
        return 1;
    default:
        return 0;
    }
}

s32 selectUpdate(SelectWork *work, SelectView *view, s32 unused2) {
    s32 j;
    s32 n;
    if (checkAbort55BD0(work, view) != 0) {
        return -1;
    }
    updateEntries55BD0(work, view);
    switch (work->state) {
    case 0:
        work->busyCount = 0;
        n = 0;
        for (j = 0; j < gameWork.playerMax; j++) {
            if (selectPlayer(work, view, j, unused2) > 0) {
                n++;
            }
        }
        if (n != 0) {
            selectNextPlayer(work);
        }
        if (work->busyCount == 0) {
            *(u32 *)&gameWork |= 1;
            work->state++;
        }
        if (view->flags & 0x30) {
            selectAnimRandom(work, view, unused2);
        }
        if (view->flags & 0xC000000) {
            selectAnimHidden(work, view, unused2);
        }
        break;
    case 1:
        if (view->previewWait[0] == 0 && view->previewWait[1] == 0) {
            work->state++;
        }
        break;
    case 2:
        if (!(view->flags & 0xC00)) {
            if (view->flags & 1) {
                view->wait[0] = 30;
                work->state = 3;
            } else if (hasNextScene55BD0()) {
                selectOpenOptions(work, view, unused2);
                work->state = 5;
            } else {
                work->state = 0xF0;
            }
        }
        break;
    case 3:
        if (view->wait[0] != 0) {
            view->wait[0] -= 1;
        } else {
            s32 *players = view->players;
            for (n = 0; n < 2; n++) {
                gameWork.fight->msg = 12;
                gameWork.fight->msgArg = players[n];
                gameWork.fight->unk44 = 0x10000000;
                taskSendAll(0x100);
                gameWork.fight->msg = 11;
                gameWork.fight->msgArg = players[n];
                gameWork.fight->unk44 = 0x20000000;
                taskSendAll(0x100);
                gameWork.fight->msg = 0x18;
                gameWork.fight->msgArg = players[n];
                gameWork.fight->unk3C = 0x26;
                taskSendAll(0x100);
            }
            if (hasNextScene55BD0()) {
                selectOpenOptions(work, view, unused2);
                work->state = 5;
            } else {
                work->state = 0xF0;
            }
        }
        break;
    case 4:
        break;
    case 5:
        if (view->wait[0] != 0) {
            view->wait[0] -= 1;
        } else if (selectUpdateOptions(work, view, unused2) > 0) {
            work->state++;
        }
        break;
    case 6:
        if (view->wait[0] != 0) {
            view->wait[0] -= 1;
        } else {
            work->state = 0xF0;
        }
        break;
    case 0xF0:
        return 0;
    }
    return 1;
}

s32 selectDrawHelp(SelectWork *work, SelectView *view, s32 unused2) {
    switch (work->state) {
    case 0:
        if (work->workFlags & 0x40) {
            spriteBegin(0x69, 4);
            spriteCurSetTex(0xB, 0, 0);
            spriteCurSetPos(0x60, 0x1AC);
            spriteCurSetSize(0x80, 0x10);
            spriteCurClear();
            spriteBegin(0x69, 4);
            spriteCurSetTex(0xD, 0, 0);
            spriteCurSetPos(0x110, 0x1AC);
            spriteCurSetSize(0x110, 0x10);
            spriteCurClear();
        } else {
            spriteBegin(0x69, 4);
            spriteCurSetTex(0xB, 0, 0);
            spriteCurSetPos(0x20, 0x1AC);
            spriteCurSetSize(0x80, 0x10);
            spriteCurClear();
            spriteBeginCentered(0x69, 4);
            spriteCurSetTex(0xD, 0, 0);
            spriteCurSetPos(0x134, 0x1B4);
            spriteCurSetSize(0x110, 0x10);
            spriteCurClear();
            if (work->workFlags & 1) {
                spriteBegin(0x69, 4);
                spriteCurSetTex(0xC, 0, 0);
                spriteCurSetPos(0x1C8, 0x1AC);
                spriteCurSetSize(0x98, 0x10);
                spriteCurClear();
            }
        }
        break;
    default:
        if (gameWork.mode != 5 && gameWork.mode != 6) {
            if (work->workFlags & 1) {
                spriteBegin(0x69, 4);
                spriteCurSetTex(0xB, 0, 0);
                spriteCurSetPos(0x80, 0x1AC);
                spriteCurSetSize(0x80, 0x10);
                spriteCurClear();
                spriteBegin(0x69, 4);
                spriteCurSetTex(0xC, 0, 0);
                spriteCurSetPos(0x168, 0x1AC);
                spriteCurSetSize(0x98, 0x10);
                spriteCurClear();
            } else {
                spriteBeginCentered(0x69, 4);
                spriteCurSetTex(0xB, 0, 0);
                spriteCurSetPos(0x140, 0x1B4);
                spriteCurSetSize(0x80, 0x10);
                spriteCurClear();
            }
        }
        break;
    }
    return 1;
}

static inline HSD_CObj *selectCamInit(void) {
    HSD_RectU16 scissor;
    HSD_RectF32 viewport;
    Vec v;
    Vec *p;
    HSD_CObj *o;

    o = HSD_CObjAlloc();
    HSD_CObjSetFlags(o, 0);
    HSD_CObjSetProjectionType(o, 1);
    HSD_CObjGetViewportf(o, &viewport);
    HSD_CObjGetScissor(o, &scissor);
    HSD_CObjSetViewportfx4(o, 0.0f, 640.0f, 0.0f, 480.0f);
    HSD_CObjSetScissorx4(o, 0, 0x280, 0, 0x1E0);
    p = &v;
    p->x = 0.0f;
    p->y = 10.0f;
    p->z = 40.0f;
    HSD_CObjSetEyePosition(o, p);
    p->x = 0.0f;
    p->y = 10.0f;
    p->z = 35.0f;
    HSD_CObjSetInterest(o, p);
    HSD_CObjSetRoll(o, 0.0f);
    HSD_CObjSetNear(o, 0.1f);
    HSD_CObjSetFar(o, 32768.0f);
    HSD_CObjSetOrtho(o, 0.0f, 480.0f, 0.0f, 640.0f);
    HSD_CObjSetPerspective(o, 25.0f, 1.27f);
    return o;
}

static inline void camInitGObj(HSD_GObj *gobj, HSD_CObj *cobj) {
    u8 kind = gobjKindCObj;
    gobjSetObj(gobj, kind, cobj);
    GObj_SetupGXLinkMax(gobj, camGXProc, 0xA);
    gobj->gxlink_prios = 0x40100401;
}

void selectCamCreate(void) {
    HSD_GObj *gobj = GObj_Create(0, 0, 0x80);
    HSD_CObj *cobj = selectCamInit();
    camInitGObj(gobj, cobj);
}

void selectCamFree(void) {
    HSD_GObj *gobj = gobjFind(0);
    if (gobj != NULL) {
        HSD_GObjFree(gobj);
    }
}

/* lights of the models; GUESS: the first two are not used */
static HSD_WObjDesc selectLightPos1 = { NULL, { 0.0f, -30.0f, -60.0f }, NULL };
static HSD_WObjDesc selectLightInterest1 = { NULL, { 0.0f, 0.0f, 0.0f }, NULL };
static HSD_LightSpot selectLightSpot1 = { 29.999956f, GX_SP_COS2, 0.99f, 10000.0f, GX_DA_STEEP };
static HSD_LObjDesc selectLight1 = {
    NULL, NULL, 0xE, 0, { 15, 255, 15, 0 }, &selectLightPos1, &selectLightInterest1, (HSD_LightAttn *) &selectLightSpot1,
};
static HSD_WObjDesc selectLightPos2 = { NULL, { 0.0f, -10.0f, 60.0f }, NULL };
static HSD_WObjDesc selectLightInterest2 = { NULL, { 0.0f, 0.0f, 0.0f }, NULL };
static HSD_LightSpot selectLightSpot2 = { 29.999956f, GX_SP_COS2, 0.99f, 10000.0f, GX_DA_STEEP };
static HSD_LObjDesc selectLight2 = {
    NULL, NULL, 0xE, 0, { 30, 30, 30, 0 }, &selectLightPos2, &selectLightInterest2, (HSD_LightAttn *) &selectLightSpot2,
};
static HSD_WObjDesc selectLightPos3 = { NULL, { 0.0f, 14.0f, 40.0f }, NULL };
static HSD_WObjDesc selectLightInterest3 = { NULL, { 0.0f, 0.0f, 0.0f }, NULL };
static HSD_LightSpot selectLightSpot3 = { 29.999956f, GX_SP_COS2, 0.99f, 10000.0f, GX_DA_STEEP };
static HSD_LObjDesc selectLight3 = {
    NULL, NULL, 0xE, 0, { 255, 255, 255, 0 }, &selectLightPos3, &selectLightInterest3, (HSD_LightAttn *) &selectLightSpot3,
};
static HSD_WObjDesc selectLightPos4 = { NULL, { 100.0f, 30.0f, -100.0f }, NULL };
static HSD_WObjDesc selectLightInterest4 = { NULL, { 0.0f, 0.0f, 0.0f }, NULL };
static HSD_LightSpot selectLightSpot4 = { 29.999956f, GX_SP_COS2, 0.99f, 10000.0f, GX_DA_STEEP };
static HSD_LObjDesc selectLight4 = {
    NULL, &selectLight3, 0xE, 0, { 0, 255, 255, 0 }, &selectLightPos4, &selectLightInterest4, (HSD_LightAttn *) &selectLightSpot4,
};
static HSD_WObjDesc selectLightPos5 = { NULL, { -100.0f, 30.0f, -100.0f }, NULL };
static HSD_WObjDesc selectLightInterest5 = { NULL, { 0.0f, 0.0f, 0.0f }, NULL };
static HSD_LightSpot selectLightSpot5 = { 29.999956f, GX_SP_COS2, 0.99f, 10000.0f, GX_DA_STEEP };
static HSD_LObjDesc selectLight5 = {
    NULL, &selectLight4, 0xE, 0, { 0, 255, 255, 0 }, &selectLightPos5, &selectLightInterest5, (HSD_LightAttn *) &selectLightSpot5,
};
static f32 selectLightShininess = 16.0f;
static HSD_WObjDesc selectLightPos6 = { NULL, { 0.0f, 0.0f, 0.0f }, NULL };
static HSD_LObjDesc selectLight6 = {
    NULL, &selectLight5, 0xD, 0, { 0, 0, 0, 0 }, &selectLightPos6, NULL, (HSD_LightAttn *) &selectLightShininess,
};
static HSD_LObjDesc selectAmbientLight = {
    NULL, &selectLight6, 0x4, 0, { 95, 20, 95, 0 }, NULL, NULL, NULL,
};

void selectLightCreate(void *file, s32 unused1, s32 unused2) {
    HSD_GObj *h2;
    HSD_GObj *h;
    s32 i;
    HSD_LObj *lobj;
    HSD_LObj *def;
    if (file != 0) {
        for (i = 0;; i++) {
            lobj = lightLoad(file, i, 0);
            if (lobj == NULL) break;
            h = GObj_Create(0x6000, 10, 0x80);
            gobjSetObj(h, gobjKindLObj, lobj);
            GObj_SetupGXLink(h, lightGXProc, 0, 0x80);
        }
    } else {
        h2 = GObj_Create(0x6000, 10, 0x80);
        def = HSD_LObjLoadDesc(&selectAmbientLight);
        gobjSetObj(h2, gobjKindLObj, def);
        GObj_SetupGXLink(h2, lightGXProc, 0, 0x80);
    }
}

void selectLightFree(void) {
    lightFreeAll();
}

void selectClearWork(SelectView *view) {
    view->flags = 0;
    view->option = 0;
    view->fightNo = gameWork.fightNo;
    view->players[1] = 0;
    view->players[0] = 0;
    view->wait[1] = 0;
    view->wait[0] = 0;
    view->previewWait[1] = 0;
    view->previewWait[0] = 0;
    view->moveWait[1] = 0;
    view->moveWait[0] = 0;
    view->hiddenState[1] = 0;
    view->hiddenState[0] = 0;
    view->hiddenIcon[1] = 0;
    view->hiddenIcon[0] = 0;
}

static Vec selectRingPosOne[19];
static Vec selectRingPosTwo[19];
static Vec selectRingOutOne[19];
static Vec selectRingOutTwo[19];
static u32 selectRingColors[19];

#define SIN_DEG(deg) (sinTable[(((s32)(182.04445f * (deg)) + 2) >> 2) & 0x3FFF])
#define COS_DEG(deg) (sinTable[((((s32)(182.04445f * (deg)) + 2) >> 2) + 0x1000) & 0x3FFF])

static inline f32 sinDeg(f32 deg) {
    s32 angle = 182.04445f * deg;
    return sinTable[((angle + 2) >> 2) & 0x3FFF];
}

void selectInitIcons(SelectWork *work) {
    s32 half;
    s32 j;
    s32 k;
    s32 inc;
    f32 step;
    s32 i;
    s32 n = 0;

    for (i = 0; i < 18; i++) {
        s32 *p = &work->chars[i];
        u32 v = *p;
        s32 id = v & 0xFF;
        if (id == 4) {
            if (optionData.unlockedChrs & 8) {
                *p = v & ~0x1000;
                n++;
                work->stages[9] &= ~0x1000;
            } else {
                *p = v | 0x1000;
                work->stages[9] |= 0x1000;
            }
        } else if (id == 7) {
            if (optionData.unlockedChrs & 4) {
                *p = v & ~0x1000;
                n++;
                work->stages[8] &= ~0x1000;
            } else {
                *p = v | 0x1000;
                work->stages[8] |= 0x1000;
            }
        } else if (id == 15) {
            if (optionData.unlockedChrs & 2) {
                *p = v & ~0x1000;
                n++;
                work->stages[10] &= ~0x1000;
            } else {
                *p = v | 0x1000;
                work->stages[10] |= 0x1000;
            }
        } else if (id == 9) {
            if (optionData.unlockedChrs & 1) {
                *p = v & ~0x1000;
                n++;
            } else {
                *p = v | 0x1000;
            }
        } else if (id != 5) {
            if (!(v & 0x1000)) {
                n++;
            }
        }
    }
    if (n < 0x11) {
        n++;
        work->chars[18] &= ~0x1000;
    } else {
        work->chars[18] |= 0x1000;
    }

    step = 360.0f / n;
    for (i = 0; i < n; i++) {
        selectRingPosOne[i].x = 6.0f * SIN_DEG(45.0f + step * i);
        selectRingPosOne[i].y = 5.5f * SIN_DEG(225.0f + step * i);
        selectRingPosOne[i].z = 7.0f * SIN_DEG(90.0f + step * i);
        selectRingPosOne[i].x += -8.5f - -1.5f * COS_DEG(180.0f + (45.0f + step * i));
        selectRingPosOne[i].y += 8.5f - 0.5f * COS_DEG(180.0f + (225.0f + step * i));
        selectRingPosOne[i].z += -19.0f - 0.0f * COS_DEG(180.0f + (90.0f + step * i));
        selectRingPosTwo[i].x = 7.5f * SIN_DEG(45.0f + step * i);
        selectRingPosTwo[i].y = 0.0f * -sinDeg(step * i);
        selectRingPosTwo[i].z = 13.0f * SIN_DEG(90.0f + step * i);
        selectRingPosTwo[i].x += -9.5f - 0.0f * COS_DEG(180.0f + (45.0f + step * i));
        selectRingPosTwo[i].y += 4.5f - 1.0f * COS_DEG(step * i);
        selectRingPosTwo[i].z += -22.0f - 0.5f * COS_DEG(180.0f + (90.0f + step * i));
        selectRingOutOne[i].x = 36.0f * SIN_DEG(45.0f + step * i);
        selectRingOutOne[i].y = 35.5f * SIN_DEG(225.0f + step * i);
        selectRingOutOne[i].z = 37.0f * SIN_DEG(90.0f + step * i);
        selectRingOutOne[i].x += -8.5f - 28.5f * COS_DEG(180.0f + (45.0f + step * i));
        selectRingOutOne[i].y += 8.5f - 30.5f * COS_DEG(180.0f + (225.0f + step * i));
        selectRingOutOne[i].z += -19.0f - 30.0f * COS_DEG(180.0f + (90.0f + step * i));
        selectRingOutTwo[i].x = 27.5f * SIN_DEG(45.0f + step * i);
        selectRingOutTwo[i].y = 20.0f * SIN_DEG(step * i);
        selectRingOutTwo[i].z = 33.0f * SIN_DEG(90.0f + step * i);
        selectRingOutTwo[i].x += -9.5f - 20.0f * COS_DEG(180.0f + (45.0f + step * i));
        selectRingOutTwo[i].y += 4.5f - 21.0f * COS_DEG(step * i);
        selectRingOutTwo[i].z += -22.0f - 20.5f * COS_DEG(180.0f + (90.0f + step * i));
    }

    half = n / 2;
    inc = 200 / half;
    for (j = 0, k = 0; j < n; j++) {
        s32 m = inc * k;
        selectRingColors[j] = 0xFFFFFFFF - ((m << 24) | ((m << 8) | (m << 16)));
        if (j < half) {
            k++;
        } else {
            k--;
        }
    }
}


/* Copies a position. */
static inline void copyPos(Vec *in, Vec *out) {
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

/* Wraps an index that ran past the end of the ring. */
static inline s32 ringNext(s32 idx) {
    if (idx >= 19) {
        return idx - 19;
    }
    return idx;
}

/* Wraps an index that ran past the start of the ring. */
static inline s32 ringPrev(s32 idx) {
    if (idx < 0) {
        return idx + 19;
    }
    return idx;
}

/* The character's id in both of the icon's low bytes. */
static inline void setIconChara(Obj2d *icon, u16 id) {
    icon->primImage = id | (id << 8);
}


static char *selectModeNames[8] = {
    "ARCADE", "VERSUS", "TRAINING", "SURVIVAL", "TIME ATTACK", "COM BATTLE", "TEAM BATTLE",
    "VS TEAM BATTLE",
};
static char *selectDeciderNames[3] = {
    "PLAYER 1", "PLAYER 2", "COM",
};

/* Sets up the character select sprites for the current mode. */
s32 selectInitSprites(SelectWork *obj, SelectView *par, s32 unused2) {
    u16 image;
    int i, j, n;
    int count;
    Vec *ring;
    int side;
    s32 idx;
    s32 a, b;
    f32 x;
    Obj2d *icon;
    Obj2d *other;
    s32 sel[4];

    switch (gameWork.mode) {
    case 0:
    case 1:
        break;
    case 2:
        count = 0;
        for (i = 0; i < gameWork.playerMax; i++) {
            if (obj->playerFlags[i] != 0 && (obj->playerFlags[i] & 1)) {
                count++;
            }
        }
        if (count >= 2) {
            par->flags |= 1;
            ring = selectRingPosTwo;
        } else {
            ring = selectRingPosOne;
        }
        break;
    case 3:
        par->flags |= 1;
        ring = selectRingPosTwo;
        break;
    case 4:
        par->flags |= 1;
        ring = selectRingPosTwo;
        break;
    case 5:
        ring = selectRingPosOne;
        break;
    case 6:
        ring = selectRingPosOne;
        break;
    case 7:
        par->flags |= 1;
        ring = selectRingPosTwo;
        break;
    case 8:
        par->flags |= 1;
        ring = selectRingPosTwo;
        break;
    case 9:
        ring = selectRingPosOne;
        break;
    case 10:
    case 11:
    case 12:
    case 13:
        break;
    }

    par->players[0] = par->players[1] = a = -1;
    b = -1;
    for (i = 0; i < gameWork.playerMax; i++) {
        if (obj->playerFlags[i] != 0) {
            if (par->players[0] == -1) {
                par->players[0] = i;
            } else {
                par->players[1] = i;
            }
            if (obj->playerFlags[i] & 1) {
                a = i;
            } else if (obj->playerFlags[i] & 2) {
                b = i;
            }
        }
    }
    if (par->flags & 1) {
        switch (gameWork.mode) {
        case 4:
        case 7:
            if (!(obj->playerFlags[par->players[0]] & 1)) {
                par->flags |= 0x800000;
            } else {
                par->flags |= 0x400000;
            }
            break;
        }
    } else if (b != -1 && a > b) {
        par->flags |= 2;
    }

    sel[0] = obj->cursor[par->players[0]];
    sel[1] = obj->cursor[par->players[1]];
    if (gameWork.players[par->players[0]].flags & 0x40) {
        par->flags |= 0x4000;
    } else if (obj->chars[sel[0]] == 0) {
        par->flags |= 0x10;
    }
    if (gameWork.players[par->players[1]].flags & 0x40) {
        par->flags |= 0x8000;
    } else if (obj->chars[sel[1]] == 0) {
        par->flags |= 0x20;
    }

    {
        u32 mask[2] = {0x4000, 0x8000};
        for (side = 0; side < 2; side++) {
            if (par->flags & mask[side]) {
                for (j = 0; j < 3; j++) {
                    par->random[side][j]->flags |= 0x10000;
                }
                for (j = 0; j < 19; j++) {
                    par->icons[side][j]->flags |= 0x10000;
                }
            } else {
                for (j = 0; j < 3; j++) {
                    icon = par->random[side][j];
                    copyPos(&ring[0], (Vec *) icon->pos3d);
                    if (j == 1) {
                        icon->size3d[0] = -icon->size3d[0];
                        icon->pos3d[0] -= 2.5f;
                    }
                    if (j == 2) {
                        icon->pos3d[0] += 2.5f;
                    }
                }
                if (par->flags & 1) {
                    for (j = 0, n = 0; j < 19; j++, n++) {
                        idx = ringNext(j + sel[side]);
                        if (obj->chars[idx] & 0x1000) {
                            n--;
                        } else {
                            icon = par->icons[side][idx];
                            image = charIcons[idx];
                            icon->primImage = image | (image << 8);
                            copyPos(&ring[n], (Vec *) icon->pos3d);
                            icon->color = selectRingColors[n];
                        }
                    }
                } else {
                    for (j = 0, n = 0; j < 19; j++, n++) {
                        idx = ringPrev(sel[side] - j);
                        if (obj->chars[idx] & 0x1000) {
                            n--;
                        } else {
                            icon = par->icons[side][idx];
                            image = charIcons[idx];
                            icon->primImage = image | (image << 8);
                            copyPos(&ring[n], (Vec *) icon->pos3d);
                            icon->color = selectRingColors[n];
                        }
                    }
                }
            }
        }
    }

    if (par->flags & 1) {
        for (i = 0; i < 3; i++) {
            icon = par->random[1][i];
            icon->pos3d[0] = -icon->pos3d[0];
            if (i == 0) {
                icon->size3d[0] = -icon->size3d[0];
            }
        }
        icon = par->random[1][1];
        other = par->random[1][2];
        x = icon->pos3d[0];
        icon->pos3d[0] = other->pos3d[0];
        other->pos3d[0] = x;
        for (i = 0; i < 19; i++) {
            icon = par->icons[1][i];
            icon->pos3d[0] = -icon->pos3d[0];
            if (i == 0) {
                icon->primImage = 0x1313;
            } else {
                icon->size3d[0] = -icon->size3d[0];
            }
        }
    } else {
        for (i = 0; i < 3; i++) {
            icon = par->random[0][i];
            icon->pos3d[0] = -icon->pos3d[0];
            if (i == 0) {
                icon->size3d[0] = -icon->size3d[0];
            }
        }
        icon = par->random[0][1];
        other = par->random[0][2];
        x = icon->pos3d[0];
        icon->pos3d[0] = other->pos3d[0];
        other->pos3d[0] = x;
        for (i = 0; i < 19; i++) {
            icon = par->icons[0][i];
            icon->pos3d[0] = -icon->pos3d[0];
            if (i == 0) {
                icon->primImage = 0x1313;
            } else {
                icon->size3d[0] = -icon->size3d[0];
            }
        }
    }

    icon = par->unkB4[0];
    icon->x = 0;
    icon = par->unkB4[1];
    icon->x = 0x2800000;
    icon->w = -icon->w;
    icon = par->unkB0;
    if (par->flags & 1) {
        icon->x = (0x140 - icon->w / 2) << 16;
    } else if (par->flags & 2) {
        icon->x = 0;
        icon->w = icon->w * 3 + 0x18;
    } else {
        icon->x = (0x140 - icon->w / 2) << 16;
        icon->w = icon->w * 3 + 0x18;
    }

    icon = par->unkEC;
    switch (gameWork.mode) {
    case 0:
    case 1:
        break;
    case 2:
        icon->text = selectModeNames[0];
        break;
    case 3:
        icon->text = selectModeNames[1];
        break;
    case 4:
        icon->text = selectModeNames[2];
        break;
    case 5:
        icon->text = selectModeNames[3];
        break;
    case 6:
        icon->text = selectModeNames[4];
        break;
    case 7:
        icon->text = selectModeNames[5];
        break;
    case 9:
        icon->text = selectModeNames[6];
        break;
    case 8:
        icon->text = selectModeNames[7];
        break;
    case 10:
    case 11:
    case 12:
    case 13:
        break;
    }

    {
        u32 mask[2] = {0x4000, 0x8000};
        for (i = 0; i < 2; i++) {
            icon = par->name[i];
            icon->image = charNames[sel[i]];
            icon->palette = charNames[sel[i]];
            if (par->flags & mask[i]) {
                icon->flags |= 0x10000;
            }
        }
        icon = par->name[1];
        icon->x = 0x2800000;
        icon->w = -icon->w;
        if (par->flags & 0x20) {
            icon->image = 0x11;
            icon->palette = 0x11;
            icon->w = 0x100;
            icon->x = 0x1800000;
        }
    }
    {
        u32 mask[2] = {0x4000, 0x8000};
        s32 shownX[2] = {-0x5C0000, 0x2DC0000};
        s32 hiddenX[2] = {0x780000, 0x2080000};
        for (i = 0; i < 2; i++) {
            icon = par->unk104[i];
            if (par->flags & mask[i]) {
                icon->x = hiddenX[i];
            } else {
                icon->x = shownX[i];
            }
            icon->y = 0x1A40000;
            if (par->flags & 1) {
                icon->y = 0x1950000;
                icon->scale = 0.75f;
            } else {
                icon->y = 0x1860000;
            }
        }
    }
    {
        u32 mask[2] = {0x4000, 0x8000};
        s32 x0[2] = {-0x60, 0x60};
        s32 x1[2] = {-0x60, 0x60};
        s32 y[2] = {0x92, 0x48};
        s32 hiddenX[2] = {0x780000, 0x2080000};
        f32 scale;
        s32 *px;
        s32 *py;
        if (par->flags & 1) {
            scale = 0.75f;
            px = x1;
            py = &y[1];
        } else {
            scale = 1.0f;
            px = x0;
            py = &y[0];
        }
        for (i = 0; i < 5; i++) {
            for (j = 0; j < 2; j++) {
                icon = par->picks[j][i];
                icon->image = charPicks[sel[j]];
                icon->x = (px[j] + 0x140) << 16;
                icon->y = (*py + 0xF0) << 16;
                icon->scale = scale;
            }
        }
        for (i = 0; i < 2; i++) {
            if (par->flags & mask[i]) {
                icon = par->picks[i][0];
                icon->x = hiddenX[i];
                icon->y = 0x1950000;
            }
        }
    }
    {
        s32 cursorX[2] = {0x500000, 0x1B00000};
        for (i = 0; i < 2; i++) {
            icon = par->sameMark[i];
            icon->x = cursorX[i];
            selectMarkSame(obj, par, par->players[i]);
        }
    }
    {
        u32 mask[2] = {0x4000, 0x8000};
        s32 labelX[2] = {0x200000, 0x2000000};
        for (i = 0; i < 2; i++) {
            icon = par->unkFC[i];
            icon->x = labelX[i];
            switch (gameWork.mode) {
            case 7:
                icon->text = selectDeciderNames[2];
                if (i == 0) {
                    icon->x += 0x3C0000;
                }
                break;
            case 3:
            case 8:
                icon->text = selectDeciderNames[i];
                break;
            default:
                if (obj->playerFlags[i] & 1) {
                    icon->text = selectDeciderNames[i];
                } else {
                    icon->text = selectDeciderNames[2];
                    if (i == 0) {
                        icon->x += 0x3C0000;
                    }
                }
                break;
            }
            if (par->flags & mask[i]) {
                icon->flags |= 0x10000;
            }
        }
    }
    sysWork.msgArgs[0] = 0;
    taskSendAll(0x40000);
    return 0;
}

s32 selectMoveLeft(SelectWork *obj, SelectView *par, s32 slot, s32 pad) {
    s32 i, n;
    Vec *ring;
    s32 sel, idx;
    Obj2d *icon;

    if (par->flags & 1) {
        ring = selectRingPosTwo;
    } else {
        ring = selectRingPosOne;
    }
    if (slot == par->players[0]) {
        sel = obj->cursor[slot];
        if (obj->chars[sel] == 0) {
            par->flags |= 0x10;
        } else {
            par->flags &= ~0x10;
        }
        if (obj->chars[sel] == 0x12) {
            par->flags |= 0x4000000;
        } else if (par->flags & 0x4000000) {
            icon = par->icons[0][18];
            icon->primImage = 0x1111;
            icon->color = -1;
            icon->animFlags &= ~4;
            par->flags &= ~0x4000000;
        }
        if (par->flags & 1) {
            for (i = 0, n = 0; i < 19; i++, n++) {
                idx = ringNext(sel + i);
                if (obj->chars[idx] & 0x1000) {
                    n--;
                } else {
                    icon = par->icons[0][idx];
                    if (par->flags & 1) {
                        icon->destPos3d[0] = ring[n].x;
                    } else {
                        icon->destPos3d[0] = -ring[n].x;
                    }
                    icon->destPos3d[1] = ring[n].y;
                    icon->destPos3d[2] = ring[n].z;
                    icon->destColor = selectRingColors[n];
                    icon->posTime = icon->colorTime = 10;
                    icon->animFlags |= 0x1004;
                }
            }
        } else {
            for (i = 0, n = 0; i < 19; i++, n++) {
                idx = ringPrev(sel - i);
                if (obj->chars[idx] & 0x1000) {
                    n--;
                } else {
                    icon = par->icons[0][idx];
                    if (par->flags & 1) {
                        icon->destPos3d[0] = ring[n].x;
                    } else {
                        icon->destPos3d[0] = -ring[n].x;
                    }
                    icon->destPos3d[1] = ring[n].y;
                    icon->destPos3d[2] = ring[n].z;
                    icon->destColor = selectRingColors[n];
                    icon->posTime = icon->colorTime = 10;
                    icon->animFlags |= 0x1004;
                }
            }
        }
        icon = par->name[0];
        icon->image = charNames[sel];
        icon->palette = charNames[sel];
        if (sel == 0x12) {
            icon->flags |= 0x10000;
        } else {
            icon->flags &= ~0x10000;
        }
        icon = par->picks[0][obj->memberCount[slot]];
        if (!(par->flags & 0x10)) {
            icon->image = charPicks[sel];
        }
        if (gameWork.chrs[slot] != 0) {
            gameWork.chrs[slot]->moveSetFlags |= 2;
        }
        if (pad & 0x40001) {
            par->flags |= 0x40000;
        } else if (pad & 0x80002) {
            par->flags |= 0x80000;
        }
        par->previewWait[0] = 0x32;
        par->moveWait[0] = 10;
    } else if (slot == par->players[1]) {
        sel = obj->cursor[slot];
        if (obj->chars[sel] == 0) {
            par->flags |= 0x20;
        } else {
            par->flags &= ~0x20;
        }
        if (obj->chars[sel] == 0x12) {
            par->flags |= 0x8000000;
        } else if (par->flags & 0x8000000) {
            icon = par->icons[1][18];
            icon->primImage = 0x1111;
            icon->color = -1;
            icon->animFlags &= ~4;
            par->flags &= ~0x8000000;
        }
        if (par->flags & 1) {
            for (i = 0, n = 0; i < 19; i++, n++) {
                idx = ringNext(sel + i);
                if (obj->chars[idx] & 0x1000) {
                    n--;
                } else {
                    icon = par->icons[1][idx];
                    if (par->flags & 1) {
                        icon->destPos3d[0] = -ring[n].x;
                    } else {
                        icon->destPos3d[0] = ring[n].x;
                    }
                    icon->destPos3d[1] = ring[n].y;
                    icon->destPos3d[2] = ring[n].z;
                    icon->destColor = selectRingColors[n];
                    icon->posTime = icon->colorTime = 10;
                    icon->animFlags |= 0x1004;
                }
            }
        } else {
            for (i = 0, n = 0; i < 19; i++, n++) {
                idx = ringPrev(sel - i);
                if (obj->chars[idx] & 0x1000) {
                    n--;
                } else {
                    icon = par->icons[1][idx];
                    if (par->flags & 1) {
                        icon->destPos3d[0] = -ring[n].x;
                    } else {
                        icon->destPos3d[0] = ring[n].x;
                    }
                    icon->destPos3d[1] = ring[n].y;
                    icon->destPos3d[2] = ring[n].z;
                    icon->destColor = selectRingColors[n];
                    icon->posTime = icon->colorTime = 10;
                    icon->animFlags |= 0x1004;
                }
            }
        }
        icon = par->name[1];
        if (par->flags & 0x20) {
            icon->palette = icon->image = 0x11;
            icon->w = 0x100;
            icon->x = 0x1800000;
        } else {
            icon->image = charIcons[sel];
            icon->palette = charIcons[sel];
            icon->w = -0x100;
            icon->x = 0x2800000;
        }
        if (sel == 0x12) {
            icon->flags |= 0x10000;
        } else {
            icon->flags &= ~0x10000;
        }
        icon = par->picks[1][obj->memberCount[slot]];
        if (!(par->flags & 0x20)) {
            icon->image = charPicks[sel];
        }
        if (gameWork.chrs[slot] != 0) {
            gameWork.chrs[slot]->moveSetFlags |= 2;
        }
        if (pad & 0x40001) {
            par->flags |= 0x100000;
        } else if (pad & 0x80002) {
            par->flags |= 0x200000;
        }
        par->previewWait[1] = 0x32;
        par->moveWait[1] = 10;
    }
    sysWork.msgArgs[0] = 1;
    taskSendAll(0x40000);
    return 0;
}


s32 selectMoveRight(SelectWork *obj, SelectView *par, s32 slot) {
    Obj2d *icon;
    s32 i;
    s32 sel, n, idx;

    if (par->flags & 2) {
        idx = obj->cursor[par->players[1]];
        sel = idx;
        if (idx == 5) {
            sel = 0x11;
        }
        for (i = 0; i < 3; i++) {
            icon = par->random[1][i];
            icon->destPos3d[0] = -selectRingPosTwo[0].x;
            icon->destPos3d[1] = selectRingPosTwo[0].y;
            icon->destPos3d[2] = selectRingPosTwo[0].z;
            icon->posTime = 0x28;
            icon->animFlags |= 0x1000;
            if (i == 0) {
                icon->size3d[0] = -3.0f;
            }
            if (i == 1) {
                icon->destPos3d[0] -= 2.5f;
            }
            if (i == 2) {
                icon->destPos3d[0] += 2.5f;
            }
        }
        for (i = 0, n = 0; i < 19; i++, n++) {
            idx = ringNext(sel + i);
            if (obj->chars[idx] & 0x1000) {
                n--;
            } else {
                icon = par->icons[1][idx];
                icon->destPos3d[0] = -selectRingPosTwo[n].x;
                icon->destPos3d[1] = selectRingPosTwo[n].y;
                icon->destPos3d[2] = selectRingPosTwo[n].z;
                icon->posTime = 0x28;
                icon->animFlags |= 0x1000;
                if (idx == 0) {
                    icon->primImage = 0x1313;
                } else {
                    icon->size3d[0] = -3.0f;
                }
            }
        }
        icon = par->unk104[1];
        icon->y = 0x1A40000;
        icon->scale = 0.75f;
        icon = par->picks[1][obj->memberCount[slot]];
        icon->destX = 0x1A00000;
        icon->destY = 0x1380000;
        icon->destScale = 0.75f;
        icon->posTime = icon->scaleTime = 0x28;
        icon->animFlags |= 0x12;

        sel = obj->cursor[slot];
        if (obj->chars[sel] == 0) {
            par->flags |= 0x10;
        } else {
            par->flags &= ~0x10;
        }
        for (i = 0; i < 3; i++) {
            icon = par->random[0][i];
            icon->pos3d[0] = -9.5f;
            icon->pos3d[1] = 4.5f;
            icon->pos3d[2] = -22.0f;
            icon->destPos3d[0] = selectRingPosTwo[0].x;
            icon->destPos3d[1] = selectRingPosTwo[0].y;
            icon->destPos3d[2] = selectRingPosTwo[0].z;
            icon->posTime = 0x28;
            icon->animFlags |= 0x1000;
            if (i == 0) {
                icon->size3d[0] = 3.0f;
            }
            if (i == 1) {
                icon->destPos3d[0] -= 2.5f;
            }
            if (i == 2) {
                icon->destPos3d[0] += 2.5f;
            }
        }
        for (i = 0, n = 0; i < 19; i++, n++) {
            idx = ringNext(sel + i);
            if (obj->chars[idx] & 0x1000) {
                n--;
            } else {
                icon = par->icons[0][idx];
                setIconChara(icon, charIcons[idx]);
                icon->pos3d[0] = -9.5f;
                icon->pos3d[1] = 4.5f;
                icon->pos3d[2] = -22.0f;
                icon->destPos3d[0] = selectRingPosTwo[n].x;
                icon->destPos3d[1] = selectRingPosTwo[n].y;
                icon->destPos3d[2] = selectRingPosTwo[n].z;
                icon->color = selectRingColors[n];
                icon->size3d[0] = 3.0f;
                icon->posTime = 0x28;
                icon->animFlags |= 0x1000;
            }
        }
        icon = par->unkB4[0];
        icon->x = -icon->w << 16;
        icon->destX = 0;
        icon->destY = icon->y;
        icon->posTime = 0x28;
        icon->animFlags |= 2;
        icon = par->name[0];
        icon->image = charNames[sel];
        icon->palette = charNames[sel];
        icon->x = -icon->w << 16;
        icon->destX = 0;
        icon->destY = icon->y;
        icon->posTime = 0x28;
        icon->animFlags |= 2;
        icon = par->unk104[0];
        icon->y = 0x1A40000;
        icon->scale = 0.75f;
        icon = par->picks[0][obj->memberCount[slot]];
        icon->image = charPicks[sel];
        icon->x = 0xE00000;
        icon->y = 0x1380000;
        icon->color = 0;
        icon->destColor = -1;
        icon->scale = 0.75f;
        icon->colorTime = 0x28;
        icon->animFlags |= 4;
        icon = par->unkFC[0];
        icon->x = 0xFF900000;
        icon->destX = 0x200000;
        icon->destY = icon->y;
        icon->text = selectDeciderNames[0];
        icon->posTime = 0x28;
        icon->animFlags |= 2;
        sysWork.msgArgs[0] = 2;
        taskSendAll(0x40000);
    } else {
        sel = obj->cursor[par->players[0]];
        if (sel == 5) {
            sel = 0x11;
        }
        for (i = 0; i < 3; i++) {
            icon = par->random[0][i];
            icon->destPos3d[0] = selectRingPosTwo[0].x;
            icon->destPos3d[1] = selectRingPosTwo[0].y;
            icon->destPos3d[2] = selectRingPosTwo[0].z;
            icon->posTime = 0x28;
            icon->animFlags |= 0x1000;
            if (i == 0) {
                icon->size3d[0] = 3.0f;
            }
            if (i == 1) {
                icon->destPos3d[0] -= 2.5f;
            }
            if (i == 2) {
                icon->destPos3d[0] += 2.5f;
            }
        }
        for (i = 0, n = 0; i < 19; i++, n++) {
            idx = ringNext(sel + i);
            if (obj->chars[idx] & 0x1000) {
                n--;
            } else {
                icon = par->icons[0][idx];
                icon->destPos3d[0] = selectRingPosTwo[n].x;
                icon->destPos3d[1] = selectRingPosTwo[n].y;
                icon->destPos3d[2] = selectRingPosTwo[n].z;
                icon->posTime = 0x28;
                icon->animFlags |= 0x1000;
                if (idx == 0) {
                    icon->primImage = 0x1010;
                } else {
                    icon->size3d[0] = 3.0f;
                }
            }
        }
        icon = par->unk104[0];
        icon->y = 0x1A40000;
        icon->scale = 0.75f;
        icon = par->picks[0][obj->memberCount[slot]];
        icon->destX = 0xE00000;
        icon->destY = 0x1380000;
        icon->destScale = 0.75f;
        icon->posTime = icon->scaleTime = 0x28;
        icon->animFlags |= 0x12;

        sel = obj->cursor[slot];
        if (obj->chars[sel] == 0) {
            par->flags |= 0x20;
        } else {
            par->flags &= ~0x20;
        }
        for (i = 0; i < 3; i++) {
            icon = par->random[1][i];
            icon->pos3d[0] = 9.5f;
            icon->pos3d[1] = 4.5f;
            icon->pos3d[2] = -22.0f;
            icon->destPos3d[0] = -selectRingPosTwo[0].x;
            icon->destPos3d[1] = selectRingPosTwo[0].y;
            icon->destPos3d[2] = selectRingPosTwo[0].z;
            icon->posTime = 0x28;
            icon->animFlags |= 0x1000;
            if (i == 0) {
                icon->size3d[0] = -3.0f;
            }
            if (i == 1) {
                icon->destPos3d[0] -= 2.5f;
            }
            if (i == 2) {
                icon->destPos3d[0] += 2.5f;
            }
        }
        for (i = 0, n = 0; i < 19; i++, n++) {
            idx = ringNext(sel + i);
            if (obj->chars[idx] & 0x1000) {
                n--;
            } else {
                icon = par->icons[1][idx];
                setIconChara(icon, charIcons[idx]);
                icon->pos3d[0] = 9.5f;
                icon->pos3d[1] = 4.5f;
                icon->pos3d[2] = -22.0f;
                icon->destPos3d[0] = -selectRingPosTwo[n].x;
                icon->destPos3d[1] = selectRingPosTwo[n].y;
                icon->destPos3d[2] = selectRingPosTwo[n].z;
                icon->color = selectRingColors[n];
                icon->posTime = 0x28;
                icon->animFlags |= 0x1000;
                if (idx == 0) {
                    icon->primImage = 0x1313;
                } else {
                    icon->size3d[0] = -3.0f;
                }
            }
        }
        icon = par->unkB4[1];
        icon->x = (0x280 - icon->w) << 16;
        icon->destX = 0x2800000;
        icon->destY = icon->y;
        icon->posTime = 0x28;
        icon->animFlags |= 2;
        icon = par->name[1];
        icon->image = charNames[sel];
        icon->palette = charNames[sel];
        icon->x = (0x280 - icon->w) << 16;
        icon->destX = 0x2800000;
        icon->destY = icon->y;
        icon->posTime = 0x28;
        icon->animFlags |= 2;
        if (par->flags & 0x20) {
            icon->image = 0x11;
            icon->palette = 0x11;
            icon->w = 0x100;
            icon->x = 0x2800000;
            icon->destX = 0x1800000;
        }
        icon = par->unk104[1];
        icon->y = 0x1A40000;
        icon->scale = 0.75f;
        icon = par->picks[1][obj->memberCount[slot]];
        icon->image = charPicks[sel];
        icon->x = 0x1A00000;
        icon->y = 0x1380000;
        icon->color = 0;
        icon->destColor = -1;
        icon->scale = 0.75f;
        icon->colorTime = 0x28;
        icon->animFlags |= 4;
        icon = par->unkFC[1];
        icon->x = 0x2800000;
        icon->destX = 0x2000000;
        icon->destY = icon->y;
        icon->text = selectDeciderNames[1];
        icon->posTime = 0x28;
        icon->animFlags |= 2;
        sysWork.msgArgs[0] = 3;
        taskSendAll(0x40000);
    }
    par->flags |= 1;
    par->previewWait[0] = 0x28;
    par->previewWait[1] = 0x28;
    par->wait[0] = 0x28;
    par->wait[1] = 0x28;
    return 0;
}

s32 selectNextMember(SelectWork *obj, SelectView *par, s32 slot) {
    Obj2d *icon;
    s32 i, n;
    Vec *ring;
    s32 sel, idx, id;

    if (slot == par->players[0]) {
        if ((gameWork.mode == 8 && obj->memberCount[slot] < gameWork.winsNeeded) ||
            (gameWork.mode == 9 && obj->memberCount[slot] < gameWork.winsNeeded)) {
            idx = selectMembers[slot][obj->memberCount[slot]];
            id = idx;
            if (idx == 5) {
                id = 0x11;
            }
            sel = 0;
            for (i = 0; i < 19; i++) {
                if (id == obj->chars[i]) {
                    sel = i;
                }
            }
            if (obj->chars[sel] == 0) {
                par->flags |= 0x10;
            } else {
                par->flags &= ~0x10;
            }
            if (gameWork.mode == 8) {
                ring = selectRingPosTwo;
                for (i = 0, n = 0; i < 19; i++, n++) {
                    idx = ringNext(sel + i);
                    if (obj->chars[idx] & 0x1000) {
                        n--;
                    } else {
                        icon = par->icons[0][idx];
                        icon->destPos3d[0] = ring[n].x;
                        icon->destPos3d[1] = ring[n].y;
                        icon->destPos3d[2] = ring[n].z;
                        icon->destColor = selectRingColors[n];
                        icon->posTime = icon->colorTime = 10;
                        icon->animFlags |= 0x1004;
                    }
                }
            } else if (gameWork.mode == 9) {
                ring = selectRingPosOne;
                for (i = 0, n = 0; i < 19; i++, n++) {
                    idx = ringPrev(sel - i);
                    if (obj->chars[idx] & 0x1000) {
                        n--;
                    } else {
                        icon = par->icons[0][idx];
                        icon->destPos3d[0] = -ring[n].x;
                        icon->destPos3d[1] = ring[n].y;
                        icon->destPos3d[2] = ring[n].z;
                        icon->destColor = selectRingColors[n];
                        icon->posTime = icon->colorTime = 10;
                        icon->animFlags |= 0x1004;
                    }
                }
            }
            icon = par->name[0];
            icon->image = charNames[sel];
            icon->palette = charNames[sel];
            sel = obj->members[slot][obj->memberCount[slot] - 1];
            icon = par->picks[0][obj->memberCount[slot] - 1];
            icon->tex = 0x6A;
            icon->image = charIcons[sel];
            icon->palette = charIcons[sel];
            icon->destX = (0x140 - selectTeamX[obj->memberCount[slot] - 1]) << 16;
            icon->destY = selectTeamY[obj->memberCount[slot] - 1];
            icon->w = 0x60;
            icon->h = 0x80;
            icon->posTime = 10;
            icon->animFlags |= 2;
            if (gameWork.mode == 9) {
                icon->destScale = 0.75f;
                icon->scaleTime = 10;
                icon->animFlags |= 0x10;
            }
            icon = par->picks[0][obj->memberCount[slot]];
            icon->image = charPicks[obj->members[slot][obj->memberCount[slot] - 1]];
            icon->flags &= ~0x10000;
            par->previewWait[0] = par->wait[0] = 10;
            par->flags |= 0x100;
            sysWork.msgArgs[0] = 8;
            taskSendAll(0x40000);
        } else {
            sel = obj->cursor[par->players[0]];
            if (par->flags & 1) {
                ring = selectRingOutTwo;
                for (i = 0, n = 0; i < 19; i++, n++) {
                    idx = ringNext(sel + i);
                    if (obj->chars[idx] & 0x1000) {
                        n--;
                    } else {
                        icon = par->icons[0][idx];
                        if (par->flags & 1) {
                            icon->destPos3d[0] = ring[n].x;
                        } else {
                            icon->destPos3d[0] = -ring[n].x;
                        }
                        icon->destPos3d[1] = ring[n].y;
                        icon->destPos3d[2] = ring[n].z;
                        icon->posTime = 0x1E;
                        icon->animFlags |= 0x1000;
                    }
                }
            } else {
                ring = selectRingOutOne;
                for (i = 0, n = 0; i < 19; i++, n++) {
                    idx = ringPrev(sel - i);
                    if (obj->chars[idx] & 0x1000) {
                        n--;
                    } else {
                        icon = par->icons[0][idx];
                        if (par->flags & 1) {
                            icon->destPos3d[0] = ring[n].x;
                        } else {
                            icon->destPos3d[0] = -ring[n].x;
                        }
                        icon->destPos3d[1] = ring[n].y;
                        icon->destPos3d[2] = ring[n].z;
                        icon->posTime = 0x1E;
                        icon->animFlags |= 0x1000;
                    }
                }
            }
            if (par->flags & 0x10) {
                sel = obj->cursor[slot];
                icon = par->name[0];
                icon->image = charNames[sel];
                icon->palette = charNames[sel];
                icon->flags &= ~0x10000;
                if (gameWork.mode == 8 || gameWork.mode == 9) {
                    sel = obj->members[slot][obj->memberCount[slot] - 1];
                    icon = par->picks[0][obj->memberCount[slot] - 1];
                    icon->tex = 0x6A;
                    icon->image = charIcons[sel];
                    icon->palette = charIcons[sel];
                    icon->destX = (0x140 - selectTeamX[obj->memberCount[slot] - 1]) << 16;
                    icon->destY = selectTeamY[obj->memberCount[slot] - 1];
                    icon->w = 0x60;
                    icon->h = 0x80;
                    icon->destScale = 0.75f;
                    icon->posTime = icon->scaleTime = 10;
                    icon->animFlags |= 0x12;
                } else {
                    icon = par->picks[0][obj->memberCount[slot]];
                    icon->image = charPicks[sel];
                }
                par->flags &= ~0x10;
            } else if (gameWork.mode == 8 || gameWork.mode == 9) {
                sel = obj->members[slot][obj->memberCount[slot] - 1];
                icon = par->picks[0][obj->memberCount[slot] - 1];
                icon->tex = 0x6A;
                icon->image = charIcons[sel];
                icon->palette = charIcons[sel];
                icon->destX = (0x140 - selectTeamX[obj->memberCount[slot] - 1]) << 16;
                icon->destY = selectTeamY[obj->memberCount[slot] - 1];
                icon->w = 0x60;
                icon->h = 0x80;
                icon->destScale = 0.75f;
                icon->posTime = icon->scaleTime = 10;
                icon->animFlags |= 0x12;
            }
            if (gameWork.mode == 8 || gameWork.mode == 9) {
                par->flags |= 0x1000000;
            } else {
                if (selectModelChrs[slot] == (obj->chars[obj->cursor[slot]] & 0xFF)) {
                    gameWork.fight->msg = 0xB;
                    gameWork.fight->msgArg = par->players[0];
                    gameWork.fight->unk44 = 0x10000000;
                    taskSendAll(0x100);
                    gameWork.fight->msg = 0x18;
                    gameWork.fight->msgArg = par->players[0];
                    gameWork.fight->unk3C = 0x26;
                    taskSendAll(0x100);
                } else {
                    par->flags |= 0x400;
                }
                par->previewWait[0] = 0x1E;
                if (gameWork.mode == 4 || gameWork.mode == 7) {
                    par->wait[1] = par->previewWait[1] = 0x1E;
                }
            }
            par->wait[0] = 0x1E;
            par->flags |= 0x4100;
            sysWork.msgArgs[0] = 4;
            taskSendAll(0x40000);
        }
    } else if (slot == par->players[1]) {
        if ((gameWork.mode == 8 && obj->memberCount[slot] < gameWork.winsNeeded) ||
            (gameWork.mode == 9 && obj->memberCount[slot] < gameWork.winsNeeded)) {
            idx = selectMembers[slot][obj->memberCount[slot]];
            id = idx;
            if (idx == 5) {
                id = 0x11;
            }
            sel = 0;
            for (i = 0; i < 19; i++) {
                if (id == obj->chars[i]) {
                    sel = i;
                }
            }
            if (obj->chars[sel] == 0) {
                par->flags |= 0x20;
            } else {
                par->flags &= ~0x20;
            }
            if (gameWork.mode == 8) {
                ring = selectRingPosTwo;
                for (i = 0, n = 0; i < 19; i++, n++) {
                    idx = ringNext(sel + i);
                    if (obj->chars[idx] & 0x1000) {
                        n--;
                    } else {
                        icon = par->icons[1][idx];
                        icon->destPos3d[0] = -ring[n].x;
                        icon->destPos3d[1] = ring[n].y;
                        icon->destPos3d[2] = ring[n].z;
                        icon->destColor = selectRingColors[n];
                        icon->posTime = icon->colorTime = 10;
                        icon->animFlags |= 0x1004;
                    }
                }
            } else if (gameWork.mode == 9) {
                ring = selectRingPosOne;
                for (i = 0, n = 0; i < 19; i++, n++) {
                    idx = ringPrev(sel - i);
                    if (obj->chars[idx] & 0x1000) {
                        n--;
                    } else {
                        icon = par->icons[1][idx];
                        icon->destPos3d[0] = ring[n].x;
                        icon->destPos3d[1] = ring[n].y;
                        icon->destPos3d[2] = ring[n].z;
                        icon->destColor = selectRingColors[n];
                        icon->posTime = icon->colorTime = 10;
                        icon->animFlags |= 0x1004;
                    }
                }
            }
            icon = par->name[1];
            if (par->flags & 0x20) {
                icon->palette = icon->image = 0x11;
                icon->w = 0x100;
                icon->x = 0x1800000;
            } else {
                icon->image = charNames[sel];
                icon->palette = charNames[sel];
                icon->w = -0x100;
                icon->x = 0x2800000;
            }
            sel = obj->members[slot][obj->memberCount[slot] - 1];
            icon = par->picks[1][obj->memberCount[slot] - 1];
            icon->tex = 0x6A;
            icon->image = charIcons[sel];
            icon->palette = charIcons[sel];
            icon->destX = (selectTeamX[obj->memberCount[slot] - 1] + 0x140) << 16;
            icon->destY = selectTeamY[obj->memberCount[slot] - 1];
            icon->w = -0x60;
            icon->h = 0x80;
            icon->posTime = 10;
            icon->animFlags |= 2;
            if (gameWork.mode == 9) {
                icon->destScale = 0.75f;
                icon->scaleTime = 10;
                icon->animFlags |= 0x10;
            }
            icon = par->picks[1][obj->memberCount[slot]];
            icon->image = charPicks[obj->members[slot][obj->memberCount[slot] - 1]];
            icon->flags &= ~0x10000;
            par->previewWait[1] = par->wait[1] = 10;
            par->flags |= 0x200;
            sysWork.msgArgs[0] = 8;
            taskSendAll(0x40000);
        } else {
            sel = obj->cursor[par->players[1]];
            if (par->flags & 1) {
                ring = selectRingOutTwo;
                for (i = 0, n = 0; i < 19; i++, n++) {
                    idx = ringNext(sel + i);
                    if (obj->chars[idx] & 0x1000) {
                        n--;
                    } else {
                        icon = par->icons[1][idx];
                        if (par->flags & 1) {
                            icon->destPos3d[0] = -ring[n].x;
                        } else {
                            icon->destPos3d[0] = ring[n].x;
                        }
                        icon->destPos3d[1] = ring[n].y;
                        icon->destPos3d[2] = ring[n].z;
                        icon->posTime = 0x1E;
                        icon->animFlags |= 0x1000;
                    }
                }
            } else {
                ring = selectRingOutOne;
                for (i = 0, n = 0; i < 19; i++, n++) {
                    idx = ringPrev(sel - i);
                    if (obj->chars[idx] & 0x1000) {
                        n--;
                    } else {
                        icon = par->icons[1][idx];
                        if (par->flags & 1) {
                            icon->destPos3d[0] = -ring[n].x;
                        } else {
                            icon->destPos3d[0] = ring[n].x;
                        }
                        icon->destPos3d[1] = ring[n].y;
                        icon->destPos3d[2] = ring[n].z;
                        icon->posTime = 0x1E;
                        icon->animFlags |= 0x1000;
                    }
                }
            }
            if (par->flags & 0x20) {
                sel = obj->cursor[slot];
                icon = par->name[1];
                icon->image = charNames[sel];
                icon->palette = charNames[sel];
                icon->w = -0x100;
                icon->x = 0x2800000;
                icon->flags &= ~0x10000;
                if (gameWork.mode == 8 || gameWork.mode == 9) {
                    sel = obj->members[slot][obj->memberCount[slot] - 1];
                    icon = par->picks[1][obj->memberCount[slot] - 1];
                    icon->tex = 0x6A;
                    icon->image = charIcons[sel];
                    icon->palette = charIcons[sel];
                    icon->destX = (selectTeamX[obj->memberCount[slot] - 1] + 0x140) << 16;
                    icon->destY = selectTeamY[obj->memberCount[slot] - 1];
                    icon->w = -0x60;
                    icon->h = 0x80;
                    icon->destScale = 0.75f;
                    icon->posTime = icon->scaleTime = 10;
                    icon->animFlags |= 0x12;
                } else {
                    icon = par->picks[1][obj->memberCount[slot]];
                    icon->image = charPicks[sel];
                }
                par->flags &= ~0x20;
            } else if (gameWork.mode == 8 || gameWork.mode == 9) {
                sel = obj->members[slot][obj->memberCount[slot] - 1];
                icon = par->picks[1][obj->memberCount[slot] - 1];
                icon->tex = 0x6A;
                icon->image = charIcons[sel];
                icon->palette = charIcons[sel];
                icon->destX = (selectTeamX[obj->memberCount[slot] - 1] + 0x140) << 16;
                icon->destY = selectTeamY[obj->memberCount[slot] - 1];
                icon->w = -0x60;
                icon->h = 0x80;
                icon->destScale = 0.75f;
                icon->posTime = icon->scaleTime = 10;
                icon->animFlags |= 0x12;
            }
            if (gameWork.mode == 8 || gameWork.mode == 9) {
                par->flags |= 0x2000000;
            } else {
                if (selectModelChrs[slot] == (obj->chars[obj->cursor[slot]] & 0xFF)) {
                    gameWork.fight->msg = 0xB;
                    gameWork.fight->msgArg = par->players[1];
                    gameWork.fight->unk44 = 0x10000000;
                    taskSendAll(0x100);
                    gameWork.fight->msg = 0x18;
                    gameWork.fight->msgArg = par->players[1];
                    gameWork.fight->unk3C = 0x26;
                    taskSendAll(0x100);
                } else {
                    par->flags |= 0x800;
                }
                par->previewWait[1] = 0x1E;
                if (gameWork.mode == 4 || gameWork.mode == 7) {
                    par->wait[0] = par->previewWait[0] = 0x1E;
                }
            }
            par->wait[1] = 0x1E;
            par->flags |= 0x8200;
            sysWork.msgArgs[0] = 4;
            taskSendAll(0x40000);
        }
    }
    return 0;
}

static char *selectStageNames[11] = {
    " ", "ASIAN GATE", "CHINESE TEMPLE", "FREEWAY", "AIRCRAFT CARRIER", "MIDNIGHT ROOFTOP",
    "BACK ALLEY", "AQUARIUM", "INDIAN PALACE", "EVIL LABORATORY", "CHAOS LABORATORY",
};
static char *selectDeciderTexts[5] = {
    "MENU SELECT PLAYER 1", "MENU SELECT PLAYER 2", "MENU SELECT PLAYER 3",
    "MENU SELECT PLAYER 4", NULL,
};

s32 selectOpenOptions(SelectWork *obj, SelectView *par, s32 unused2) {
    Obj2d *t;
    s32 i;

    if (par->flags & 1) {
        for (i = 0; i < 2; i++) {
            t = par->stagePics[i + 1];
            t->image = selectStagePics[obj->stage];
            t->palette = selectStagePics[obj->stage];
            t->x = (0x140 + i * 0x280) << 16;
            t->y = 0xA00000;
        }
    } else {
        obj->stage = 0;
    }
    par->stageName->text = selectStageNames[obj->stage];
    par->deciderName->text = selectDeciderTexts[obj->decider];
    for (i = 0; i < 5; i++) {
        selectSetOptions(obj, par, i + 0xA);
    }
    par->wait[0] = 0x28;
    sysWork.msgArgs[0] = 5;
    taskSendAll(0x40000);
    return 0;
}

s32 selectMoveOption(SelectWork *unused0, SelectView *view, s32 unused2) {
    Obj2d *p;
    s32 i;
    s32 row;
    s32 y;
    s32 gap;

    for (i = 0; i < 5; i++) {
        if (selectOptionShown(view, i) != 0) {
            u32 color = (i == view->option) ? 0xFF8020FF : 0x808080FF;
            p = view->label[i];
            p->destColor = color;
            p->colorTime = 4;
            p->animFlags |= 4;
        }
    }
    if (view->option != 0) {
        if (view->flags & 1) {
            row = view->option + 1;
            y = 0x12C;
            gap = 0;
        } else {
            row = view->option;
            y = 0xC2;
            gap = 8;
        }
        p = view->arrow[0];
        p->y = (y + p->h * row - 12 + gap * row) << 16;
        p->flags &= ~0x10000;
        p = view->arrow[1];
        p->y = (y + p->h * row - 12 + gap * row) << 16;
        p->flags &= ~0x10000;
    } else {
        view->arrow[0]->flags |= 0x10000;
        view->arrow[1]->flags |= 0x10000;
    }
    view->wait[0] = 4;
    sysWork.msgArgs[0] = 0xA;
    taskSendAll(0x40000);
    return 0;
}

s32 selectSlideStage(SelectWork *work, SelectView *view, s32 dir) {
    int picIdx[2] = { 1, 2 };
    int offsets[2] = { 0x140, -0x140 };
    Obj2d* a;
    Obj2d* b;

    if (view->flags & 0x2000) {
        picIdx[0] = 2;
        picIdx[1] = 1;
        view->flags &= ~0x2000;
    } else {
        view->flags |= 0x2000;
    }
    if (dir == 1) {
        offsets[0] = -0x140;
        offsets[1] = 0x140;
    }
    a = view->stageName;
    a->color = 0;
    a->destColor = -1;
    a->text = selectStageNames[work->stage];
    a->colorTime = 0x14;
    a->animFlags |= 4;
    a = view->stagePics[picIdx[0]];
    a->x = 0x1400000;
    a->y = 0xA00000;
    a->destX = (offsets[0] + 0x140) << 16;
    a->destY = 0xA00000;
    a->posTime = 0x14;
    a->animFlags |= 0x2000000;
    b = view->stagePics[picIdx[1]];
    b->tex = 4;
    b->image = selectStagePics[work->stage];
    b->palette = selectStagePics[work->stage];
    b->x = (offsets[1] + 0x140) << 16;
    b->y = 0xA00000;
    b->destX = 0x1400000;
    b->destY = 0xA00000;
    b->posTime = 0x14;
    b->animFlags |= 0x2000000;
    view->wait[0] = 0x14;
    sysWork.msgArgs[0] = 6;
    taskSendAll(0x40000);
    return 0;
}

s32 selectAnimRandom(SelectWork *obj, SelectView *par, s32 unused2) {

    if (par->flags & 0x10) {
        s32 cnt, i, target;
        target = ((obj->charCount - 1) * (s32)(u16) HSD_Rand()) / 65536 + 1;
        cnt = 0;
        i = 0;
        for (;;) {
            if (i >= obj->charCount) i = 0;
            if ((obj->chars[i] & 0xFF) != 0 && !(obj->chars[i] & 0x1000) && (obj->chars[i] & 0xFF) != 0x12) {
                if (!isTeamPick(obj, 0, i)) {
                    if (cnt == target) {
                        par->picks[0][obj->memberCount[0]]->image = charPicks[i];
                        break;
                    }
                    cnt++;
                }
            }
            i++;
        }
    }
    if (par->flags & 0x20) {
        s32 target, cnt, i;
        target = ((obj->charCount - 1) * (s32)(u16) HSD_Rand()) / 65536 + 1;
        cnt = 0;
        i = 0;
        for (;;) {
            if (i >= obj->charCount) i = 0;
            if ((obj->chars[i] & 0xFF) != 0 && !(obj->chars[i] & 0x1000)) {
                if (!isTeamPick(obj, 1, i)) {
                    if (cnt == target) {
                        par->picks[1][obj->memberCount[1]]->image = charPicks[i];
                        break;
                    }
                    cnt++;
                }
            }
            i++;
        }
    }
    sysWork.msgArgs[0] = 9;
    taskSendAll(0x40000);
    return 0;
}

static s32 selectHiddenTimers[2];
static const u8 selectHiddenPics[5] = { 0x15, 0x16, 0x17, 0x18, 0x19 };
s32 selectAnimHidden(SelectWork *unused0, SelectView *view, s32 unused2) {
    s32 mask[2] = { 0x4000000, 0x8000000 };
    s32 i;
    Options *options = &optionData;
    for (i = 0; i < 2; i++) {
        if (view->flags & mask[i]) {
            switch (view->hiddenState[i]) {
            case 0: {
                Obj2d *o = view->icons[i][18];
                o->destColor = -0xF0;
                o->colorTime = 0x1E;
                o->animFlags |= 4;
                view->hiddenState[i]++;
                break;
            }
            case 1: {
                Obj2d *o = view->icons[i][18];
                if (!(o->animFlags & 4)) {
                    do {
                        view->hiddenIcon[i] += 1;
                        if (view->hiddenIcon[i] >= 4) view->hiddenIcon[i] = 0;
                        switch (view->hiddenIcon[i]) {
                        case 0: if (options->unlockedChrs & 4) continue; break;
                        case 1: if (options->unlockedChrs & 8) continue; break;
                        case 2: if (options->unlockedChrs & 1) continue; break;
                        case 3: if (options->unlockedChrs & 2) continue; break;
                        case 4: if (options->unlockedChrs & 0x10) continue; break;
                        }
                        break;
                    } while (1);
                    {
                        long c = selectHiddenPics[view->hiddenIcon[i]];
                        o->primImage = c | (c << 8);
                    }
                    o->destColor = -1;
                    o->colorTime = 0x1E;
                    o->animFlags |= 4;
                    view->hiddenState[i]++;
                }
                break;
            }
            case 2: {
                if (!(view->icons[i][18]->animFlags & 4)) {
                    selectHiddenTimers[i] = 10;
                    view->hiddenState[i] = 3;
                }
                break;
            }
            case 3:
                if (selectHiddenTimers[i] == 0) view->hiddenState[i] = 0;
                else selectHiddenTimers[i] = selectHiddenTimers[i] - 1;
                break;
            }
        }
    }
    sysWork.msgArgs[0] = 0xC;
    taskSendAll(0x40000);
    return 0;
}
