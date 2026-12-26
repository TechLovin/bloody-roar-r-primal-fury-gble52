/* 0x8003DD68-0x800415EC. Original file name unknown; boundaries from constant pools. */
#include "common.h"
#include "auto/text_80006680.h"
#include "auto/text_80007778.h"
#include "auto/text_8000984C.h"
#include "auto/text_8000A300.h"
#include "auto/text_80010120.h"
#include "auto/text_80013C70.h"
#include "auto/text_80016DE4.h"
#include "auto/text_80021D60.h"
#include "auto/text_80022F58.h"
#include "auto/text_8003CC08.h"
#include "auto/text_8003DD68.h"
#include "auto/text_8006BEF8.h"
#include "auto/text_8008DFB4.h"
#include "sysdolphin/baselib/random.h"
#include "string.h"


#define FN_CP(d, s, n) do { u32 _n = (n); void *_s = (s); memcpy((d), _s, _n); } while (0)

/* What a saved moment of the fight keeps of a fighter: copies of the memory blocks, and their sizes. */
typedef struct ReplaySide {
    void *script;
    u32 scriptSize;
    void *models[3]; /* of forms 0, 1 and 3 */
    u32 modelSizes[3];
    void *motions[3];
    u32 motionSizes[3];
    void *hitSet;
    void *unk3C;
    void *unk40;
    u32 hitSetSize;
    s32 unk48[2];
} ReplaySide; /* size 0x50 */

typedef struct ReplayEntry {
    s32 unk0;
    s16 frame;
    s16 fightTime;
    ReplaySide sides[2];
    void *stageScript;
    u32 stageScriptSize;
    void *walls;
    void *chunks;
    u32 wallsSize;
    u32 chunksSize;
    void *stageHitSetA;
    void *stageHitSetB;
    u32 stageHitSetASize;
    u32 stageHitSetBSize;
} ReplayEntry; /* size 0xD0 */

typedef struct ReplayCtrl {
    s32 state;
    s32 entry;
    s32 end;
    s32 pos;
    s32 saveTime;
    s32 unk14[3];
    s32 unk20;
    s32 unk24;
    s32 round;
    s32 difficulty;
    FightWork *fight;
} ReplayCtrl;

/* the last moments of the fight, its start (3) and its end (4) */
static ReplayEntry replayData[5];
static ReplayCtrl replayCtrl;

static inline void cp8003F018(u32 n, void *src, void *dst) {
    memcpy(dst, src, n);
}

static inline void cp8003F018r(void *dst, void *src, u32 n) {
    memcpy(dst, src, n);
}

#define CPR(n, s, d) cp8003F018r(d, s, n)


typedef struct { u8 pad0[0x10]; void *model0; void *model1; void *model2; void *model3; void *model4; void *model5; u8 pad1[0x84]; f32 animFrame; } FnObjB;
static s16 opponentStages7[7] = { 1, 2, 3, 4, 5, 6, 7 };
static s16 opponentStages8[8] = { 1, 2, 3, 4, 5, 6, 7, 8 };
static s16 opponentChrs12[12] = { 17, 13, 16, 11, 10, 12, 3, 6, 1, 2, 8, 14 };
static s16 opponentChrs14[14] = { 17, 13, 16, 11, 10, 12, 3, 6, 1, 2, 8, 14, 7, 9 };
static s16 opponentChrs16[16] = { 17, 13, 16, 11, 10, 12, 3, 6, 1, 2, 8, 14, 7, 9, 15, 4 };
static s16 opponentChrsNo10[11] = { 17, 13, 16, 11, 12, 3, 6, 1, 2, 8, 14 };
static s16 opponentChrsNo17[11] = { 13, 16, 11, 10, 12, 3, 6, 1, 2, 8, 14 };
static s16 opponentChrsNo13[11] = { 17, 16, 11, 10, 12, 3, 6, 1, 2, 8, 14 };
static s16 opponentChrsNo6[11] = { 17, 13, 16, 11, 10, 12, 3, 1, 2, 8, 14 };
static s16 opponentUnused[12] = { 3, 4, 5, 7, 1, 2, 3, 10, 17, 16, 11, 8 };
static s16 opponentLevels[8][16] = {
    { 0, 1, 2, 3, 4, 5, 6, 7, 8, 8, 8 },
    { 0, 1, 3, 4, 5, 6, 7, 8, 9, 9, 9 },
    { 0, 2, 3, 4, 6, 7, 8, 9, 10, 10, 10 },
    { 0, 2, 4, 6, 7, 8, 9, 10, 11, 11, 11 },
    { 0, 3, 5, 7, 8, 9, 10, 11, 12, 12, 12 },
    { 0, 4, 6, 8, 9, 10, 11, 12, 13, 13, 13 },
    { 3, 6, 8, 9, 10, 11, 12, 14, 15, 15, 15 },
    { 4, 8, 10, 12, 14, 15, 15, 15, 15, 15, 15 },
};

/* the records before anybody has played */
static const s32 rankingDefaultWins[10] = { 5, 4, 3, 2, 1, 1, 1, 1, 1, 1 };
static const s32 rankingDefaultChrs[10] = { 17, 14, 13, 16, 12, 11, 10, 8, 6, 3 };
static const s32 rankingDefaultChrsVs[10] = { 1, 2, 3, 6, 8, 10, 11, 12, 16, 13 };
static const s32 rankingDefaultTimes[10] = { 36000, 72000, 108000, 144000, 180000, 180000, 180000, 180000, 180000, 180000 };
static const s32 rankingDefaultTimesVs[10] = { 72000, 90000, 108000, 126000, 144000, 144000, 144000, 144000, 144000, 144000 };

static s32 rankingCount;
static s32 rankingFirst;
static u16 *replayBuffers[2]; /* pressed buttons of both players */

void rankingInitTable(void *arg0, s32 arg1) {
    s32 *p = arg0;
    s32 i;
    for (i = 0; i < rankingCount; p += 7, i++) {
        unsigned idx = (i < rankingCount) ? i : rankingCount - 1;
        p[1] = 0;
        p[2] = 0;
        if (arg1 == 0) {
            p[3] = rankingDefaultTimes[idx];
        } else {
            p[3] = rankingDefaultTimesVs[idx];
        }
        p[4] = rankingDefaultWins[idx];
        p[5] = rankingDefaultWins[idx];
        if (arg1 == 0) {
            *(s16 *)&p[6] = rankingDefaultChrs[idx];
        } else {
            *(s16 *)&p[6] = rankingDefaultChrsVs[idx];
        }
        *((s16 *)&p[6] + 1) = 0;
        strcpy((char *) p, "HUD");
    }
}

void rankingInit(s32 arg0) {
    rankingCount = 0xA;
    rankingFirst = 0;
    rankingInitTable((u8 *)&saveData + 0xEC, 0);
    rankingInitTable((u8 *)&saveData + 0x204, 1);
    rankingInitTable((u8 *)&saveData + 0x31C, 0);
    rankingInitTable((u8 *)&saveData + 0x434, 0);
}

s32 rankingFind(Player *player, s32 arg1) {
    typedef struct { s32 w[7]; } E;
    s32 end;
    s32 i;
    E *e;
    if (gameWork.cheatsOn != 0 && optionData.cheats != 0) {
        return -1;
    }
    switch (arg1) {
    case 0:
        end = rankingFirst;
        i = end;
        end = rankingCount + end;
        e = (E *)((u8 *)&saveData + 0xEC);
        for (; i < end; i++) {
            if ((u32)player->totalTime <= (u32)e[i].w[3]) return i;
        }
        break;
    case 1:
        i = rankingFirst;
        end = rankingCount + rankingFirst;
        e = (E *)((u8 *)&saveData + 0x204);
        for (; i < end; i++) {
            if (player->winStreak >= e[i].w[4]) return i;
        }
        break;
    case 2:
        i = rankingFirst;
        end = rankingCount + rankingFirst;
        e = (E *)((u8 *)&saveData + 0x434);
        for (; i < end; i++) {
            if (player->wins >= e[i].w[5]) return i;
        }
        break;
    case 3:
        i = rankingFirst;
        end = rankingCount + rankingFirst;
        e = (E *)((u8 *)&saveData + 0x31C);
        for (; i < end; i++) {
            if ((u32)player->totalTime <= (u32)e[i].w[3]) return i;
        }
        break;
    }
    return -1;
}

void rankingInsert(s32 idx, Player *player, u8 *name, s32 kind) {
    typedef struct { s32 w[7]; } Ent1C;
    GSt *g = &gameWork;
    Ent1C *base;
    Ent1C *e;
    s32 lo;
    s32 n;
    s32 i;
    switch (kind) {
    case 0: base = (Ent1C *)((u8 *)&saveData + 0xEC); break;
    case 1: base = (Ent1C *)((u8 *)&saveData + 0x204); break;
    case 2: base = (Ent1C *)((u8 *)&saveData + 0x434); break;
    case 3: base = (Ent1C *)((u8 *)&saveData + 0x31C); break;
    }
    e = base + idx;
    n = rankingCount + rankingFirst;
    lo = rankingFirst;
    if (idx >= n || idx < lo) return;
    for (i = n - 2; i >= idx; i--) {
        base[i + 1] = base[i];
    }
    ((u8 *)e)[0] = name[0];
    ((u8 *)e)[1] = name[1];
    ((u8 *)e)[2] = name[2];
    ((u8 *)e)[3] = name[3];
    *(s16 *)((u8 *)e + 0x18) = player->chr;
    *(s32 *)((u8 *)e + 8) = player->unk24;
    *(s16 *)((u8 *)e + 0x1A) = g->mode;
    *(s32 *)((u8 *)e + 0xC) = player->totalTime;
    *(s32 *)((u8 *)e + 0x10) = player->winStreak;
    *(s32 *)((u8 *)e + 0x14) = player->wins;
}

s32 fn_8003E2E0(void *arg0) {
    return 0;
}

void *rankingGetEntry(s32 arg0, s32 arg1) {
    u8 *p = (u8 *)arg1;
    switch (arg1) {
    case 0:
        p = (u8 *)&saveData + 0xEC;
        break;
    case 1:
        p = (u8 *)&saveData + 0x204;
        break;
    case 2:
        p = (u8 *)&saveData + 0x434;
        break;
    case 3:
        p = (u8 *)&saveData + 0x31C;
        break;
    }
    return p + arg0 * 0x1C;
}

void replayInit(FightWork *arg0, s32 arg1) {
    s32 *task;
    ReplayCtrl *ctrl;
    s32 i;
    s32 j;

    for (i = 0; i < 8; i++) {
        ((s32 *) &replayCtrl)[i] = 0;
    }
    replayCtrl.fight = arg0;
    ctrl = &replayCtrl;
    if (arg0 != 0) {
        task = taskCreate(0x13, replayTask, 8);
        task[0] = 0;
        task[1] = arg1;
        ctrl->unk24 = arg0->unk14;
        ctrl->round = arg0->round;
        ctrl->difficulty = arg0->difficulty;
        for (i = 0; i < 5; i++) {
            ReplayEntry *entry = &replayData[i];
            entry->unk0 = 0;
            entry->frame = -1;
            entry->stageScript = 0;
            entry->walls = 0;
            entry->chunks = 0;
            entry->stageHitSetA = 0;
            entry->stageHitSetB = 0;
            for (j = 0; j < 2; j++) {
                entry->sides[j].script = 0;
                entry->sides[j].hitSet = 0;
                entry->sides[j].unk3C = 0;
                entry->sides[j].unk40 = 0;
                entry->sides[j].models[0] = 0;
                entry->sides[j].motions[0] = 0;
                entry->sides[j].models[1] = 0;
                entry->sides[j].motions[1] = 0;
                entry->sides[j].models[2] = 0;
                entry->sides[j].motions[2] = 0;
            }
        }
        replayBuffers[0] = (u16 *) heapAlloc((Blk **) mainHeap, 0xE10);
        replayBuffers[1] = (u16 *) heapAlloc((Blk **) mainHeap, 0xE10);
    }
}

void replayFree(s32 arg0) {
    ReplayCtrl *ctrl = &replayCtrl;
    s32 i;
    s32 j;
    s32 k;

    ctrl->state = 0;
    for (i = 0; i < 5; i++) {
        ReplayEntry *entry = &replayData[i];
        if ((u32)entry->stageScript != 0) heapFree((Blk **) mainHeap, (Blk *) entry->stageScript);
        if ((u32)entry->walls != 0) heapFree((Blk **) mainHeap, (Blk *) entry->walls);
        if ((u32)entry->chunks != 0) heapFree((Blk **) mainHeap, (Blk *) entry->chunks);
        if ((u32)entry->stageHitSetA != 0) heapFree((Blk **) mainHeap, (Blk *) entry->stageHitSetA);
        if ((u32)entry->stageHitSetB != 0) heapFree((Blk **) mainHeap, (Blk *) entry->stageHitSetB);
        for (j = 0; j < 2; j++) {
            if ((u32)entry->sides[j].script != 0) heapFree((Blk **) mainHeap, (Blk *) entry->sides[j].script);
            if ((u32)entry->sides[j].hitSet != 0) heapFree((Blk **) mainHeap, (Blk *) entry->sides[j].hitSet);
            if ((u32)entry->sides[j].unk3C != 0) heapFree((Blk **) mainHeap, (Blk *) entry->sides[j].unk3C);
            if ((u32)entry->sides[j].unk40 != 0) heapFree((Blk **) mainHeap, (Blk *) entry->sides[j].unk40);
            for (k = 0; k < 3; k++) {
                if ((u32)entry->sides[j].models[k] != 0) heapFree((Blk **) mainHeap, (Blk *) entry->sides[j].models[k]);
                if ((u32)entry->sides[j].motions[k] != 0) heapFree((Blk **) mainHeap, (Blk *) entry->sides[j].motions[k]);
            }
        }
    }
    heapFree((Blk **) mainHeap, (Blk *) ((s32) replayBuffers[0]));
    heapFree((Blk **) mainHeap, (Blk *) ((s32) replayBuffers[1]));
}

s32 fn_8003E648(s32 arg0) {
    return 0;
}

s32 replayTask(s32 *arg0, u32 arg1) {
    if (arg1 != 0) {
        if (arg1 & 1) {
            arg0[0] = 0xF0;
            return 1;
        }
        return 0;
    }
    switch (arg0[0]) {
    case 0:
        arg0[0]++;
    case 1:
        if (pauseState.active == 0) {
            replayUpdate(arg0[1]);
        }
        break;
    case 0xF0:
        arg0[0] = 0xF1;
    case 0xF1:
        taskDelete(arg0);
        break;
    }
    return 0;
}

void replaySaveState(s32 idx, s32 a, s32 unused, s32 b) {
    ReplayEntry *e = &replayData[idx];
    Chr *p0 = gameWork.chrs[0];
    Chr *p1 = gameWork.chrs[1];
    GStStage *q = replayCtrl.fight->stage;
    u8 pad[8];
    e->unk0 = b;
    e->frame = a;
    e->fightTime = replayCtrl.fight->timeLeft;
    CPR(e->sides[0].scriptSize, p0->script->script.threads, e->sides[0].script);
    if ((p0->form & 0xF) == 0) {
        CPR(e->sides[0].modelSizes[0], p0->forms[0].model, e->sides[0].models[0]);
        CPR(e->sides[0].motionSizes[0], p0->forms[0].motion, e->sides[0].motions[0]);
    } else if (p0->model == p0->forms[0].model) {
        CPR(e->sides[0].modelSizes[0], p0->forms[0].model, e->sides[0].models[0]);
        CPR(e->sides[0].motionSizes[0], p0->forms[0].motion, e->sides[0].motions[0]);
    } else if (p0->model == p0->forms[1].model) {
        CPR(e->sides[0].modelSizes[1], p0->forms[1].model, e->sides[0].models[1]);
        CPR(e->sides[0].motionSizes[1], p0->forms[1].motion, e->sides[0].motions[1]);
    } else {
        CPR(e->sides[0].modelSizes[2], p0->forms[3].model, e->sides[0].models[2]);
        CPR(e->sides[0].motionSizes[2], p0->forms[3].motion, e->sides[0].motions[2]);
    }
    CPR(e->sides[0].hitSetSize, p0->hitSetA, e->sides[0].hitSet);
    CPR(e->sides[1].scriptSize, p1->script->script.threads, e->sides[1].script);
    if ((p1->form & 0xF) == 0) {
        CPR(e->sides[1].modelSizes[0], p1->forms[0].model, e->sides[1].models[0]);
        CPR(e->sides[1].motionSizes[0], p1->forms[0].motion, e->sides[1].motions[0]);
    } else if (p1->model == p1->forms[0].model) {
        CPR(e->sides[1].modelSizes[0], p1->forms[0].model, e->sides[1].models[0]);
        CPR(e->sides[1].motionSizes[0], p1->forms[0].motion, e->sides[1].motions[0]);
    } else if (p1->model == p1->forms[1].model) {
        CPR(e->sides[1].modelSizes[1], p1->forms[1].model, e->sides[1].models[1]);
        CPR(e->sides[1].motionSizes[1], p1->forms[1].motion, e->sides[1].motions[1]);
    } else {
        CPR(e->sides[1].modelSizes[2], p1->forms[3].model, e->sides[1].models[2]);
        CPR(e->sides[1].motionSizes[2], p1->forms[3].motion, e->sides[1].motions[2]);
    }
    CPR(e->sides[1].hitSetSize, p1->hitSetA, e->sides[1].hitSet);
    if (q != 0) {
        CPR(e->stageScriptSize, q->script->script.threads, e->stageScript);
        CPR(e->wallsSize, q->walls, e->walls);
        CPR(e->chunksSize, q->chunks, e->chunks);
        CPR(e->stageHitSetASize, q->sets[0], e->stageHitSetA);
        CPR(e->stageHitSetBSize, q->sets[1], e->stageHitSetB);
    }
}

#define memcpy(d, s, n) cp8003F018(n, s, d)

#undef memcpy

void replayUpdateModels(Chr *a, Chr *b, FnObjB *c) {
    seSetModelSounds(-1);
    if (a != NULL) {
        if (a->forms[0].model != NULL) modelUpdateAll(a->forms[0].model);
        if (a->forms[1].model != NULL) modelUpdateAll(a->forms[1].model);
        if (a->forms[2].model != NULL) modelUpdateAll(a->forms[2].model);
        if (a->forms[3].model != NULL) modelUpdateAll(a->forms[3].model);
        chrUpdateModel(a, 0);
    }
    if (b != NULL) {
        if (b->forms[0].model != NULL) modelUpdateAll(b->forms[0].model);
        if (b->forms[1].model != NULL) modelUpdateAll(b->forms[1].model);
        if (b->forms[2].model != NULL) modelUpdateAll(b->forms[2].model);
        if (b->forms[3].model != NULL) modelUpdateAll(b->forms[3].model);
        chrUpdateModel(b, 0);
    }
    if (c != NULL) {
        if (c->model0 != NULL) {
            if (*(u32 *)c->model0 & 0x40) modelReqAnimAt(c->model0, c->animFrame);
            modelUpdateAll(c->model0);
        }
        if (c->model1 != NULL) modelUpdateAll(c->model1);
        if (c->model2 != NULL) modelUpdateAll(c->model2);
        if (c->model3 != NULL) modelUpdateAll(c->model3);
        if (c->model4 != NULL) modelUpdateAll(c->model4);
        if (c->model5 != NULL) modelUpdateAll(c->model5);
    }
    seSetModelSounds(0);
}

s32 replayLoadState(s32 idx, s32 unused) {
    ReplayEntry *e = &replayData[idx];
    ReplayEntry *tbl = replayData;
    Chr *b = gameWork.chrs[1];
    Chr *a = gameWork.chrs[0];
    GStStage *c = replayCtrl.fight->stage;
    ReplayCtrl *ctrl = &replayCtrl;

    if (a->hitSetB) colSetEnable(a->hitSetB, 0);
    if (a->bodySet) colSetEnable(a->bodySet, 0);
    CPR(e->sides[0].scriptSize, e->sides[0].script, a->script->script.threads);
    if ((a->form & 0xF) == 0) {
        CPR(e->sides[0].modelSizes[0], e->sides[0].models[0], a->forms[0].model);
        CPR(e->sides[0].motionSizes[0], e->sides[0].motions[0], a->forms[0].motion);
        CPR(e->sides[0].modelSizes[1], tbl[3].sides[0].models[1], a->forms[1].model);
        CPR(e->sides[0].motionSizes[1], tbl[3].sides[0].motions[1], a->forms[1].motion);
        if (a->forms[3].model && a->forms[0].model != a->forms[3].model) {
            CPR(e->sides[0].modelSizes[2], tbl[3].sides[0].models[2], a->forms[3].model);
            CPR(e->sides[0].motionSizes[2], tbl[3].sides[0].motions[2], a->forms[3].motion);
        }
    } else if (a->model == a->forms[0].model) {
        CPR(e->sides[0].modelSizes[0], e->sides[0].models[0], a->forms[0].model);
        CPR(e->sides[0].motionSizes[0], e->sides[0].motions[0], a->forms[0].motion);
        CPR(e->sides[0].modelSizes[1], tbl[3].sides[0].models[1], a->forms[1].model);
        CPR(e->sides[0].motionSizes[1], tbl[3].sides[0].motions[1], a->forms[1].motion);
    } else if (a->model == a->forms[1].model) {
        CPR(e->sides[0].modelSizes[0], tbl[3].sides[0].models[0], a->forms[0].model);
        CPR(e->sides[0].motionSizes[0], tbl[3].sides[0].motions[0], a->forms[0].motion);
        CPR(e->sides[0].modelSizes[1], e->sides[0].models[1], a->forms[1].model);
        CPR(e->sides[0].motionSizes[1], e->sides[0].motions[1], a->forms[1].motion);
        if (a->forms[3].model && a->forms[0].model != a->forms[3].model) {
            CPR(e->sides[0].modelSizes[2], tbl[3].sides[0].models[2], a->forms[3].model);
            CPR(e->sides[0].motionSizes[2], tbl[3].sides[0].motions[2], a->forms[3].motion);
        }
    } else {
        CPR(e->sides[0].modelSizes[0], tbl[3].sides[0].models[0], a->forms[0].model);
        CPR(e->sides[0].motionSizes[0], tbl[3].sides[0].motions[0], a->forms[0].motion);
        CPR(e->sides[0].modelSizes[1], tbl[3].sides[0].models[1], a->forms[1].model);
        CPR(e->sides[0].motionSizes[1], tbl[3].sides[0].motions[1], a->forms[1].motion);
        CPR(e->sides[0].modelSizes[2], e->sides[0].models[2], a->forms[3].model);
        CPR(e->sides[0].motionSizes[2], e->sides[0].motions[2], a->forms[3].motion);
    }
    CPR(e->sides[0].hitSetSize, e->sides[0].hitSet, a->hitSetA);
    if (a->hitSetB) colSetEnable(a->hitSetB, 1);
    if (a->bodySet) colSetEnable(a->bodySet, 1);
    if (b->hitSetB) colSetEnable(b->hitSetB, 0);
    if (b->bodySet) colSetEnable(b->bodySet, 0);
    CPR(e->sides[1].scriptSize, e->sides[1].script, b->script->script.threads);
    if ((b->form & 0xF) == 0) {
        CPR(e->sides[1].modelSizes[0], e->sides[1].models[0], b->forms[0].model);
        CPR(e->sides[1].motionSizes[0], e->sides[1].motions[0], b->forms[0].motion);
        CPR(e->sides[1].modelSizes[1], tbl[3].sides[1].models[1], b->forms[1].model);
        CPR(e->sides[1].motionSizes[1], tbl[3].sides[1].motions[1], b->forms[1].motion);
        if (b->forms[3].model && b->forms[0].model != b->forms[3].model) {
            CPR(e->sides[1].modelSizes[2], tbl[3].sides[1].models[2], b->forms[3].model);
            CPR(e->sides[1].motionSizes[2], tbl[3].sides[1].motions[2], b->forms[3].motion);
        }
    } else if (b->model == b->forms[0].model) {
        CPR(e->sides[1].modelSizes[0], e->sides[1].models[0], b->forms[0].model);
        CPR(e->sides[1].motionSizes[0], e->sides[1].motions[0], b->forms[0].motion);
        CPR(e->sides[1].modelSizes[1], tbl[3].sides[1].models[1], b->forms[1].model);
        CPR(e->sides[1].motionSizes[1], tbl[3].sides[1].motions[1], b->forms[1].motion);
    } else if (b->model == b->forms[1].model) {
        CPR(e->sides[1].modelSizes[0], tbl[3].sides[1].models[0], b->forms[0].model);
        CPR(e->sides[1].motionSizes[0], tbl[3].sides[1].motions[0], b->forms[0].motion);
        CPR(e->sides[1].modelSizes[1], e->sides[1].models[1], b->forms[1].model);
        CPR(e->sides[1].motionSizes[1], e->sides[1].motions[1], b->forms[1].motion);
        if (b->forms[3].model && b->forms[0].model != b->forms[3].model) {
            CPR(e->sides[1].modelSizes[2], tbl[3].sides[1].models[2], b->forms[3].model);
            CPR(e->sides[1].motionSizes[2], tbl[3].sides[1].motions[2], b->forms[3].motion);
        }
    } else {
        CPR(e->sides[1].modelSizes[0], tbl[3].sides[1].models[0], b->forms[0].model);
        CPR(e->sides[1].motionSizes[0], tbl[3].sides[1].motions[0], b->forms[0].motion);
        CPR(e->sides[1].modelSizes[1], tbl[3].sides[1].models[1], b->forms[1].model);
        CPR(e->sides[1].motionSizes[1], tbl[3].sides[1].motions[1], b->forms[1].motion);
        CPR(e->sides[1].modelSizes[2], e->sides[1].models[2], b->forms[3].model);
        CPR(e->sides[1].motionSizes[2], e->sides[1].motions[2], b->forms[3].motion);
    }
    CPR(e->sides[1].hitSetSize, e->sides[1].hitSet, b->hitSetA);
    if (b->hitSetB) colSetEnable(b->hitSetB, 1);
    if (b->bodySet) colSetEnable(b->bodySet, 1);
    if (c) {
        CPR(e->stageScriptSize, e->stageScript, c->script->script.threads);
        CPR(e->wallsSize, e->walls, c->walls);
        CPR(e->chunksSize, e->chunks, c->chunks);
        CPR(e->stageHitSetASize, e->stageHitSetA, c->sets[0]);
        CPR(e->stageHitSetBSize, e->stageHitSetB, c->sets[1]);
    }
    replayUpdateModels(a, b, (void *)c);
    ctrl->fight->timeLeft = e->fightTime;
    return e->frame;
}

void replaySaveAll(s32 idx, s32 a, s32 unused, s32 b) {
    ReplayEntry *e = &replayData[idx];
    Chr *p0 = gameWork.chrs[0];
    Chr *p1 = gameWork.chrs[1];
    GStStage *q = replayCtrl.fight->stage;
    u8 pad[8];
    e->unk0 = b;
    e->frame = a;
    e->fightTime = replayCtrl.fight->timeLeft;
    CPR(e->sides[0].scriptSize, p0->script->script.threads, e->sides[0].script);
    CPR(e->sides[0].modelSizes[0], p0->forms[0].model, e->sides[0].models[0]);
    CPR(e->sides[0].modelSizes[1], p0->forms[1].model, e->sides[0].models[1]);
    if (p0->forms[3].model != 0 && p0->forms[3].model != p0->forms[0].model) {
        CPR(e->sides[0].modelSizes[2], p0->forms[3].model, e->sides[0].models[2]);
    }
    CPR(e->sides[0].motionSizes[0], p0->forms[0].motion, e->sides[0].motions[0]);
    CPR(e->sides[0].motionSizes[1], p0->forms[1].motion, e->sides[0].motions[1]);
    if (p0->forms[3].motion != 0 && p0->forms[3].motion != p0->forms[0].motion) {
        CPR(e->sides[0].motionSizes[2], p0->forms[3].motion, e->sides[0].motions[2]);
    }
    CPR(e->sides[0].hitSetSize, p0->hitSetA, e->sides[0].hitSet);
    CPR(e->sides[1].scriptSize, p1->script->script.threads, e->sides[1].script);
    CPR(e->sides[1].modelSizes[0], p1->forms[0].model, e->sides[1].models[0]);
    CPR(e->sides[1].modelSizes[1], p1->forms[1].model, e->sides[1].models[1]);
    if (p1->forms[3].model != 0 && p1->forms[3].model != p1->forms[0].model) {
        CPR(e->sides[1].modelSizes[2], p1->forms[3].model, e->sides[1].models[2]);
    }
    CPR(e->sides[1].motionSizes[0], p1->forms[0].motion, e->sides[1].motions[0]);
    CPR(e->sides[1].motionSizes[1], p1->forms[1].motion, e->sides[1].motions[1]);
    if (p1->forms[3].motion != 0 && p1->forms[3].motion != p1->forms[0].motion) {
        CPR(e->sides[1].motionSizes[2], p1->forms[3].motion, e->sides[1].motions[2]);
    }
    CPR(e->sides[1].hitSetSize, p1->hitSetA, e->sides[1].hitSet);
    if (q != 0) {
        CPR(e->stageScriptSize, q->script->script.threads, e->stageScript);
        CPR(e->wallsSize, q->walls, e->walls);
        CPR(e->chunksSize, q->chunks, e->chunks);
        CPR(e->stageHitSetASize, q->sets[0], e->stageHitSetA);
        CPR(e->stageHitSetBSize, q->sets[1], e->stageHitSetB);
    }
}

s32 replayLoadAll(s32 arg0, s32 arg1) {
    ReplayEntry *e = &replayData[arg0];
    Chr *b = gameWork.chrs[1];
    Chr *a = gameWork.chrs[0];
    GStStage *c = replayCtrl.fight->stage;
    ReplayCtrl *ctrl = &replayCtrl;
    if (a->hitSetB) colSetEnable(a->hitSetB, 0);
    if (a->bodySet) colSetEnable(a->bodySet, 0);
    FN_CP(a->script->script.threads, e->sides[0].script, e->sides[0].scriptSize);
    FN_CP(a->forms[0].model, e->sides[0].models[0], e->sides[0].modelSizes[0]);
    FN_CP(a->forms[1].model, e->sides[0].models[1], e->sides[0].modelSizes[1]);
    if (a->forms[3].model && a->forms[3].model != a->forms[0].model) FN_CP(a->forms[3].model, e->sides[0].models[2], e->sides[0].modelSizes[2]);
    FN_CP(a->forms[0].motion, e->sides[0].motions[0], e->sides[0].motionSizes[0]);
    FN_CP(a->forms[1].motion, e->sides[0].motions[1], e->sides[0].motionSizes[1]);
    if (a->forms[3].motion && a->forms[3].motion != a->forms[0].motion) FN_CP(a->forms[3].motion, e->sides[0].motions[2], e->sides[0].motionSizes[2]);
    FN_CP(a->hitSetA, e->sides[0].hitSet, e->sides[0].hitSetSize);
    if (a->hitSetB) colSetEnable(a->hitSetB, 1);
    if (a->bodySet) colSetEnable(a->bodySet, 1);
    if (b->hitSetB) colSetEnable(b->hitSetB, 0);
    if (b->bodySet) colSetEnable(b->bodySet, 0);
    FN_CP(b->script->script.threads, e->sides[1].script, e->sides[1].scriptSize);
    FN_CP(b->forms[0].model, e->sides[1].models[0], e->sides[1].modelSizes[0]);
    FN_CP(b->forms[1].model, e->sides[1].models[1], e->sides[1].modelSizes[1]);
    if (b->forms[3].model && b->forms[3].model != b->forms[0].model) FN_CP(b->forms[3].model, e->sides[1].models[2], e->sides[1].modelSizes[2]);
    FN_CP(b->forms[0].motion, e->sides[1].motions[0], e->sides[1].motionSizes[0]);
    FN_CP(b->forms[1].motion, e->sides[1].motions[1], e->sides[1].motionSizes[1]);
    if (b->forms[3].motion && b->forms[3].motion != b->forms[0].motion) FN_CP(b->forms[3].motion, e->sides[1].motions[2], e->sides[1].motionSizes[2]);
    FN_CP(b->hitSetA, e->sides[1].hitSet, e->sides[1].hitSetSize);
    if (b->hitSetB) colSetEnable(b->hitSetB, 1);
    if (b->bodySet) colSetEnable(b->bodySet, 1);
    if (c) {
        FN_CP(c->script->script.threads, e->stageScript, e->stageScriptSize);
        FN_CP(c->walls, e->walls, e->wallsSize);
        FN_CP(c->chunks, e->chunks, e->chunksSize);
        FN_CP(c->sets[0], e->stageHitSetA, e->stageHitSetASize);
        FN_CP(c->sets[1], e->stageHitSetB, e->stageHitSetBSize);
    }
    replayUpdateModels(a, b, (void *)c);
    ctrl->fight->timeLeft = e->fightTime;
    return e->frame;
}

s32 replayAlloc(s32 unused0) {
    ReplayEntry *tbl = replayData;
    ReplayEntry *e;
    s32 i;
    Chr *a = gameWork.chrs[0];
    Chr *b = gameWork.chrs[1];
    GStStage *c = replayCtrl.fight->stage;

    for (i = 0; i < 5; i++) {
        e = &tbl[i];
        e->frame = -1;
        if (e->sides[0].script == NULL) {
            e->sides[0].scriptSize = heapGetBlockSize(mainHeap, (s32)a->script->script.threads);
            e->sides[0].script = heapAllocEnd((Heap *) mainHeap, e->sides[0].scriptSize);
        }
        if (e->sides[0].models[0] == NULL) {
            e->sides[0].modelSizes[0] = heapGetBlockSize(mainHeap, (s32)a->forms[0].model);
            e->sides[0].models[0] = heapAllocEnd((Heap *) mainHeap, e->sides[0].modelSizes[0]);
        }
        if (e->sides[0].models[1] == NULL) {
            e->sides[0].modelSizes[1] = heapGetBlockSize(mainHeap, (s32)a->forms[1].model);
            e->sides[0].models[1] = heapAllocEnd((Heap *) mainHeap, e->sides[0].modelSizes[1]);
        }
        if (e->sides[0].models[2] == NULL && a->forms[3].model != NULL && a->forms[3].model != a->forms[0].model) {
            e->sides[0].modelSizes[2] = heapGetBlockSize(mainHeap, (s32)a->forms[3].model);
            e->sides[0].models[2] = heapAllocEnd((Heap *) mainHeap, e->sides[0].modelSizes[2]);
        }
        if (e->sides[0].motions[0] == NULL) {
            e->sides[0].motionSizes[0] = heapGetBlockSize(mainHeap, (s32)a->forms[0].motion);
            e->sides[0].motions[0] = heapAllocEnd((Heap *) mainHeap, e->sides[0].motionSizes[0]);
        }
        if (e->sides[0].motions[1] == NULL) {
            e->sides[0].motionSizes[1] = heapGetBlockSize(mainHeap, (s32)a->forms[1].motion);
            e->sides[0].motions[1] = heapAllocEnd((Heap *) mainHeap, e->sides[0].motionSizes[1]);
        }
        if (e->sides[0].motions[2] == NULL && a->forms[3].motion != NULL && a->forms[3].motion != a->forms[0].motion) {
            e->sides[0].motionSizes[2] = heapGetBlockSize(mainHeap, (s32)a->forms[3].motion);
            e->sides[0].motions[2] = heapAllocEnd((Heap *) mainHeap, e->sides[0].motionSizes[2]);
        }
        if (e->sides[0].hitSet == NULL) {
            e->sides[0].hitSetSize = heapGetBlockSize(mainHeap, (s32)a->hitSetA);
            e->sides[0].hitSet = heapAllocEnd((Heap *) mainHeap, e->sides[0].hitSetSize);
        }
        if (e->sides[1].script == NULL) {
            e->sides[1].scriptSize = heapGetBlockSize(mainHeap, (s32)b->script->script.threads);
            e->sides[1].script = heapAllocEnd((Heap *) mainHeap, e->sides[1].scriptSize);
        }
        if (e->sides[1].models[0] == NULL) {
            e->sides[1].modelSizes[0] = heapGetBlockSize(mainHeap, (s32)b->forms[0].model);
            e->sides[1].models[0] = heapAllocEnd((Heap *) mainHeap, e->sides[1].modelSizes[0]);
        }
        if (e->sides[1].models[1] == NULL) {
            e->sides[1].modelSizes[1] = heapGetBlockSize(mainHeap, (s32)b->forms[1].model);
            e->sides[1].models[1] = heapAllocEnd((Heap *) mainHeap, e->sides[1].modelSizes[1]);
        }
        if (e->sides[1].models[2] == NULL && b->forms[3].model != NULL && b->forms[3].model != b->forms[0].model) {
            e->sides[1].modelSizes[2] = heapGetBlockSize(mainHeap, (s32)b->forms[3].model);
            e->sides[1].models[2] = heapAllocEnd((Heap *) mainHeap, e->sides[1].modelSizes[2]);
        }
        if (e->sides[1].motions[0] == NULL) {
            e->sides[1].motionSizes[0] = heapGetBlockSize(mainHeap, (s32)b->forms[0].motion);
            e->sides[1].motions[0] = heapAllocEnd((Heap *) mainHeap, e->sides[1].motionSizes[0]);
        }
        if (e->sides[1].motions[1] == NULL) {
            e->sides[1].motionSizes[1] = heapGetBlockSize(mainHeap, (s32)b->forms[1].motion);
            e->sides[1].motions[1] = heapAllocEnd((Heap *) mainHeap, e->sides[1].motionSizes[1]);
        }
        if (e->sides[1].motions[2] == NULL && b->forms[3].motion != NULL && b->forms[3].motion != b->forms[0].motion) {
            e->sides[1].motionSizes[2] = heapGetBlockSize(mainHeap, (s32)b->forms[3].motion);
            e->sides[1].motions[2] = heapAllocEnd((Heap *) mainHeap, e->sides[1].motionSizes[2]);
        }
        if (e->sides[1].hitSet == NULL) {
            e->sides[1].hitSetSize = heapGetBlockSize(mainHeap, (s32)b->hitSetA);
            e->sides[1].hitSet = heapAllocEnd((Heap *) mainHeap, e->sides[1].hitSetSize);
        }
        if (c != NULL) {
            if (e->stageScript == NULL) {
                e->stageScriptSize = heapGetBlockSize(mainHeap, (s32)c->script->script.threads);
                e->stageScript = heapAllocEnd((Heap *) mainHeap, e->stageScriptSize);
            }
            if (e->walls == NULL) {
                e->wallsSize = c->wallCount * 0x10;
                e->walls = heapAllocEnd((Heap *) mainHeap, e->wallsSize);
            }
            if (e->chunks == NULL) {
                e->chunksSize = c->chunkCount * 0x34;
                e->chunks = heapAllocEnd((Heap *) mainHeap, e->chunksSize);
            }
            if (e->stageHitSetA == NULL) {
                e->stageHitSetASize = heapGetBlockSize(mainHeap, (s32)c->sets[0]);
                e->stageHitSetA = heapAllocEnd((Heap *) mainHeap, e->stageHitSetASize);
            }
            if (e->stageHitSetB == NULL) {
                e->stageHitSetBSize = heapGetBlockSize(mainHeap, (s32)c->sets[1]);
                e->stageHitSetB = heapAllocEnd((Heap *) mainHeap, e->stageHitSetBSize);
            }
        }
    }
    return 0;
}

void replayUpdate(s32 arg0) {
    ReplayCtrl *p = &replayCtrl;
    switch (p->state) {
    case 0:
        break;
    case 1:
        if (p->saveTime == 0) {
            replaySaveState(p->entry, p->pos, 0, 0);
            p->saveTime = 0x14;
            p->entry = p->entry + 1;
            if (p->entry >= 3) {
                p->entry = 0;
            }
        } else {
            p->saveTime = p->saveTime - 1;
        }
        p->pos = p->pos + 1;
        break;
    case 2:
        p->pos = p->pos + 1;
        break;
    case 3:
    case 4:
    case 5:
        p->pos = p->pos + 1;
        break;
    case 6:
        replaySaveState(p->entry, p->pos, 0, 1);
        p->saveTime = 0x168;
        p->entry = p->entry + 1;
        if (p->entry >= 3) {
            p->entry = 0;
        }
        p->state = 1;
        p->pos = p->pos + 1;
        break;
    }
}

u16 replayInput(s32 a, u16 v, s32 unused2) {
    ReplayCtrl *p = &replayCtrl;
    u16 r;
    if (a >= 2) {
        return v;
    }
    switch (p->state) {
    case 0:
    default:
        return v;
    case 1:
    case 2:
    case 6:
    write:
        if (p->pos >= 0x708) {
            p->pos = 0;
        }
        p->end = p->pos;
        replayBuffers[a][p->pos] = v;
        return v;
    case 3:
        if (p->pos >= 0x708) {
            p->pos = 0;
        }
        r = replayBuffers[a][p->pos];
        if (p->pos != p->end) {
            return r;
        }
        p->state = 4;
    case 4:
        return 0;
    case 5:
        if (p->pos >= 0x708) {
            p->pos = 0;
        }
        r = replayBuffers[a][p->pos];
        if (p->pos != p->end) {
            return r;
        }
        p->state = 1;
        goto write;
    }
}

void replayPrepare(s32 arg0) {
    ReplayCtrl *p = &replayCtrl;
    p->state = 2;
    p->entry = 0;
    p->end = 0;
    p->saveTime = 0;
    p->pos = 0;
    p->unk14[0] = 0;
    p->unk14[1] = 0;
    p->unk14[2] = 0;
    replayAlloc(0);
    replaySaveAll(3, p->pos, 0, 0);
}

void replayRecord(s32 arg0) {
    replayCtrl.state = 1;
}

void replayPause(s32 arg0) {
    replayCtrl.state = 2;
}

void replayStop(s32 arg0) {
    replayCtrl.state = 0;
}

void replayStart(s32 arg0, s32 arg1) {
    extern void padFlush(); /* used differently here than in its header */
    ReplayEntry *b = replayData;
    ReplayCtrl *g = &replayCtrl;
    g->state = 3;
    replaySaveAll(4, g->pos, 0, 0);
    if (arg0 < 0) {
        g->pos = replayLoadState(3, 0);
        if (g->pos < 0) {
            g->pos = 0x707;
        }
    } else {
        s32 i;
        s32 idx = g->entry;
        ReplayEntry *p;
        for (i = 0; i < arg0 + 1; i++) {
            idx--;
            if (idx < 0) {
                idx = 2;
            }
        }
        p = &b[idx];
        while (idx > 0) {
            if (p->frame >= 0) {
                break;
            }
            p--;
            idx--;
        }
        g->pos = replayLoadState(idx, 0) + 1;
        g->fight->timeLeft--;
        if (g->pos < 0) {
            g->pos = 0x707;
        }
    }
    padFlush(0);
}


void replayRestart(s32 arg0, s32 arg1) {
    extern void padFlush(); /* used differently here than in its header */
    ReplayEntry *entries = replayData;
    ReplayCtrl *ctrl = &replayCtrl;
    ctrl->state = 3;
    if (arg0 < 0) {
        ctrl->pos = replayLoadState(3, 0);
        if (ctrl->pos < 0) {
            ctrl->pos = 0x707;
        }
    } else {
        s32 i;
        s32 idx = ctrl->entry;
        ReplayEntry *entry;
        for (i = 0; i < arg0 + 1; i++) {
            idx--;
            if (idx < 0) {
                idx = 2;
            }
        }
        entry = &entries[idx];
        while (idx > 0) {
            if (entry->frame >= 0) {
                break;
            }
            entry--;
            idx--;
        }
        ctrl->pos = replayLoadState(idx, 0) + 1;
        ctrl->fight->timeLeft--;
        if (ctrl->pos < 0) {
            ctrl->pos = 0x707;
        }
    }
    padFlush(0);
}

void fn_8003FF2C(s32 arg0) {
    replayCtrl.state = 0;
}

void replayEnd(void) {
    extern void padFlush(); /* used differently here than in its header */
    s32 pad[2];
    replayCtrl.state = 0;
    replayCtrl.pos = replayLoadAll(4, 0);
    padFlush(0);
}

s32 replayState(s32 arg0) {
    ReplayCtrl *p = &replayCtrl;
    if (arg0 < 0) {
        return p->state;
    }
    p->state = arg0;
    return arg0;
}

s32 fn_8003FFA8(s32 arg0) {
    ReplayCtrl *p = &replayCtrl;
    if (arg0 < 0) {
        return p->unk14[0];
    }
    p->unk14[0] = arg0;
    return arg0;
}

void *replayGetWork(void) {
    return &replayCtrl;
}

s32 fn_8003FFD4(void) {
    s32 *p = (s32 *)replayData;
    s32 r = 0;
    if (*p & 1) {
        r = 1;
    }
    if (*(p += 0xd0 / 4) & 1) {
        r = 1;
    }
    if (p[0xd0 / 4] & 1) {
        return 1;
    }
    return r;
}

void opponentsForPlayer(Player *a, s32 arg1) {
    GSt *g = &gameWork;
    PadInput *pad;
    s32 i;
    if (g->mode != 4 && g->mode != 7 && g->cheatsOn != 0) {
        if (optionData.unlockedCheats & 1) {
            pad = padStates;
            if (pad[a->index].held & 0x40) {
                a->chrFlags &= 0xF;
                a->chrFlags |= 0x10;
            }
        }
        if (optionData.unlockedCheats & 2) {
            pad = padStates;
            if (pad[a->index].held & 0x20) {
                a->chrFlags &= 0xF;
                a->chrFlags |= 0x20;
            }
        }
        if (optionData.unlockedCheats & 4) {
            pad = padStates;
            if ((pad[a->index].held & 0x40) && (pad[a->index].held & 0x20)) {
                a->chrFlags &= 0xF;
                a->chrFlags |= 0x40;
            }
        }
    }
    if (g->mode == 2) {
        randShuffle(opponentStages7, 7, 0);
        randShuffle(opponentStages8, 8, 0);
        switch (a->chr) {
        case 1: case 2: case 12:
            for (i = 0; i < g->opponentCount; i++) {
                if (i == g->opponentCount - 1) {
                    a->opponents[i].stage = 8;
                } else {
                    a->opponents[i].stage = opponentStages7[i];
                }
            }
            break;
        case 7:
            for (i = 0; i < g->opponentCount; i++) {
                if (i == g->opponentCount - 1) {
                    a->opponents[i].stage = 9;
                } else {
                    a->opponents[i].stage = opponentStages8[i];
                }
            }
            break;
        case 4: case 13: case 15:
            for (i = 0; i < g->opponentCount; i++) {
                if (i == g->opponentCount - 1) {
                    a->opponents[i].stage = 10;
                } else if (i == g->opponentCount - 2) {
                    a->opponents[i].stage = 8;
                } else {
                    a->opponents[i].stage = opponentStages7[i];
                }
            }
            break;
        case 0: case 3: case 5: case 6: case 8: case 9: case 10: case 11: case 14: case 16: case 17:
        default:
            for (i = 0; i < g->opponentCount; i++) {
                if (i == g->opponentCount - 1) {
                    a->opponents[i].stage = 9;
                } else if (i == g->opponentCount - 2) {
                    a->opponents[i].stage = 8;
                } else {
                    a->opponents[i].stage = opponentStages7[i];
                }
            }
            break;
        }
        randShuffle(opponentChrs12, 12, 0);
        a->spareChr = opponentChrs12[11];
        a->opponents[0].flags |= 1;
        a->opponents[g->opponentCount - 2].flags |= 2;
        a->opponents[g->opponentCount - 1].flags |= 6;
        switch (a->chr) {
        case 1:
            randShuffle(opponentChrsNo10, 11, 0);
            a->spareChr = opponentChrsNo10[10];
            for (i = 0; i < g->opponentCount; i++) {
                a->opponents[i].chr = opponentChrsNo10[i];
            }
            a->opponents[g->opponentCount - 2].chr = 7;
            a->opponents[g->opponentCount - 1].chr = 10;
            break;
        case 2:
            randShuffle(opponentChrsNo17, 11, 0);
            a->spareChr = opponentChrsNo17[10];
            for (i = 0; i < g->opponentCount; i++) {
                a->opponents[i].chr = opponentChrsNo17[i];
            }
            a->opponents[g->opponentCount - 2].chr = 7;
            a->opponents[g->opponentCount - 1].chr = 17;
            break;
        case 3:
            randShuffle(opponentChrsNo13, 11, 0);
            a->spareChr = opponentChrsNo13[10];
            for (i = 0; i < g->opponentCount; i++) {
                a->opponents[i].chr = opponentChrsNo13[i];
            }
            a->opponents[g->opponentCount - 2].chr = 7;
            a->opponents[g->opponentCount - 1].chr = 13;
            break;
        case 8:
            randShuffle(opponentChrsNo6, 11, 0);
            a->spareChr = opponentChrsNo6[10];
            for (i = 0; i < g->opponentCount; i++) {
                a->opponents[i].chr = opponentChrsNo6[i];
            }
            a->opponents[g->opponentCount - 2].chr = 7;
            a->opponents[g->opponentCount - 1].chr = 6;
            break;
        case 7:
            for (i = 0; i < g->opponentCount; i++) {
                a->opponents[i].chr = opponentChrs12[i];
            }
            a->opponents[g->opponentCount - 1].chr = 4;
            a->opponents[g->opponentCount - 2].flags &= ~2;
            break;
        case 4: case 13: case 15:
            for (i = 0; i < g->opponentCount; i++) {
                a->opponents[i].chr = opponentChrs12[i];
            }
            a->opponents[g->opponentCount - 2].chr = 7;
            a->opponents[g->opponentCount - 1].chr = 15;
            break;
        case 9:
            for (i = 0; i < g->opponentCount; i++) {
                a->opponents[i].chr = opponentChrs12[i];
            }
            a->opponents[g->opponentCount - 2].chr = 7;
            a->opponents[g->opponentCount - 1].chr = 15;
            break;
        case 0: case 5: case 6: case 10: case 11: case 12: case 14: case 16: case 17:
        default:
            for (i = 0; i < g->opponentCount; i++) {
                a->opponents[i].chr = opponentChrs12[i];
            }
            a->opponents[g->opponentCount - 2].chr = 7;
            a->opponents[g->opponentCount - 1].chr = 4;
            break;
        }
        opponentsSetCurrent(arg1);
    }
}

void opponentsInitArcade(Player *a) {
    GSt *g = &gameWork;
    s16 sel = optionData.comStrength;
    s32 i;
    if (g->opponentCount == 0) {
        g->opponentCount = 2;
    } else {
        g->opponentCount = 8;
    }
    randShuffle(opponentStages7, 7, 0);
    randShuffle(opponentChrs12, 12, 0);
    a->spareChr = opponentChrs12[11];
    for (i = 0; i < g->opponentCount; i++) {
        if (i == g->opponentCount - 1) {
            a->opponents[i].stage = 9;
            a->opponents[i].chr = 4;
        } else if (i == g->opponentCount - 2) {
            a->opponents[i].stage = 8;
            a->opponents[i].chr = 7;
        } else {
            a->opponents[i].stage = opponentStages7[i];
            a->opponents[i].chr = opponentChrs12[i];
        }
        a->opponents[i].level = opponentLevels[sel][i] << 4;
    }
    a->opponents[0].flags |= 1;
    a->opponents[g->opponentCount - 2].flags |= 2;
    a->opponents[g->opponentCount - 1].flags |= 6;
}

void opponentsInitSurvival(Player *a, s32 unused1) {
    GSt *g = &gameWork;
    u32 num = 7;
    s32 i;

    if (g->opponentCount == 0) {
        g->opponentCount = 2;
    } else {
        g->opponentCount = 16;
    }
    randShuffle(opponentStages8, 8, 0);
    randShuffle(opponentChrs14, 14, 0);
    for (i = 0; i < g->opponentCount; i++) {
        if (i == g->opponentCount - 1) {
            a->opponents[i].stage = 10;
            a->opponents[i].chr = 15;
        } else if (i == g->opponentCount - 2) {
            a->opponents[i].stage = 9;
            a->opponents[i].chr = 4;
        } else {
            a->opponents[i].stage = opponentStages8[i % num];
            a->opponents[i].chr = opponentChrs14[i];
        }
    }
    a->opponents[0].flags |= 1;
    a->opponents[g->opponentCount - 1].flags |= 2;
}

void opponentsInitTimeAttack(Player *a, s32 unused1) {
    GSt *g = &gameWork;
    s16 sel = 4;
    s32 i;
    if (g->opponentCount == 0) {
        g->opponentCount = 2;
    } else {
        g->opponentCount = 10;
    }
    randShuffle(opponentStages8, 8, 0);
    randShuffle(opponentChrs14, 14, 0);
    for (i = 0; i < g->opponentCount; i++) {
        if (i == g->opponentCount - 1) {
            a->opponents[i].stage = 10;
            a->opponents[i].chr = 15;
        } else if (i == g->opponentCount - 2) {
            a->opponents[i].stage = 9;
            a->opponents[i].chr = 4;
        } else {
            a->opponents[i].stage = opponentStages8[i];
            a->opponents[i].chr = opponentChrs14[i];
        }
        a->opponents[i].level = opponentLevels[sel][i] << 4;
    }
    a->opponents[0].flags |= 1;
    a->opponents[g->opponentCount - 2].flags |= 2;
    a->opponents[g->opponentCount - 1].flags |= 6;
}

void opponentsInitTeam(Player *p, s32 unused1) {
    GSt *g = &gameWork;
    s32 i;
    if (p->opponents[p->opponentIndex].flags & 4) {
        switch (g->teamSize) {
        case 3:
            g->cpuMembers[0] = 0x10;
            g->cpuMembers[1] = 4;
            g->cpuMembers[2] = 0xF;
            break;
        default:
            g->cpuMembers[0] = 6;
            g->cpuMembers[1] = 0xC;
            g->cpuMembers[2] = 0x10;
            g->cpuMembers[3] = 4;
            g->cpuMembers[4] = 0xF;
            break;
        }
    } else {
        randShuffle(opponentChrs16, 0x10, 0);
        for (i = 0; i < g->teamSize; i++) {
            g->cpuMembers[i] = opponentChrs16[i];
        }
    }
}

void opponentsInitTeamBattle(Player *a, s32 arg1) {
    GSt *g = &gameWork;
    s16 sel = optionData.comStrength;
    s32 i;
    if (g->opponentCount == 0) {
        g->opponentCount = 2;
    } else {
        g->opponentCount = 9;
    }
    randShuffle(opponentStages7, 7, 0);
    randShuffle(opponentChrs14, 14, 0);
    for (i = 0; i < g->opponentCount; i++) {
        if (i == g->opponentCount - 1) {
            a->opponents[i].stage = 10;
            a->opponents[i].chr = 4;
        } else if (i == g->opponentCount - 2) {
            a->opponents[i].stage = 8;
            a->opponents[i].chr = 7;
        } else {
            a->opponents[i].stage = opponentStages7[i];
            a->opponents[i].chr = opponentChrs14[i];
        }
        a->opponents[i].level = opponentLevels[sel][i] << 4;
    }
    a->opponents[0].flags |= 1;
    a->opponents[g->opponentCount - 1].flags |= 6;
    opponentsInitTeam(a, arg1);
}

void opponentsInitOther(Player *a) {
    GSt *g = &gameWork;
    s16 sel = optionData.comStrength;
    s32 i;
    if (g->opponentCount == 0) {
        g->opponentCount = 2;
    } else {
        g->opponentCount = 6;
    }
    randShuffle(opponentStages7, 7, 0);
    randShuffle(opponentChrs12, 12, 0);
    a->spareChr = opponentChrs12[11];
    for (i = 0; i < g->opponentCount; i++) {
        a->opponents[i].stage = opponentStages7[i];
        a->opponents[i].chr = opponentChrs12[i];
        a->opponents[i].level = opponentLevels[sel][i] << 4;
    }
    a->opponents[0].flags |= 1;
    a->opponents[g->opponentCount - 1].flags |= 6;
    for (i = 0; i < g->teamSize; i++) {
        g->cpuMembers[i] = opponentChrs12[i];
    }
}

void randShuffle(s16 *arg0, s32 arg1) {
    s16 *p = arg0;
    s32 i;
    s32 pad[2];
    for (i = 0; i < arg1 - 1; i++) {
        s32 r = i + (((s32)HSD_Rand() >> 8) % (arg1 - i));
        s16 t = *p;
        s16 *q = arg0 + r;
        *p = *q;
        p++;
        *q = t;
    }
}

void opponentsInit(Player *arg0, s32 arg1) {
    GSt *g = &gameWork;
    u32 i;
    for (i = 0; i < 16; i++) {
        arg0->opponents[i].flags = 0;
        arg0->opponents[i].stage = 0;
        arg0->opponents[i].chr = 0;
        arg0->opponents[i].level = 0;
        arg0->opponents[i].unkA = 0;
    }
    switch (g->mode) {
    case 2: opponentsInitArcade(arg0); break;
    case 5: opponentsInitSurvival(arg0, arg1); break;
    case 6: opponentsInitTimeAttack(arg0, arg1); break;
    case 9: opponentsInitTeamBattle(arg0, arg1); break;
    case 0: case 1: case 3: case 4: case 7: case 8: case 10: case 11: case 12: case 13:
    default: opponentsInitOther(arg0); break;
    }
}

void opponentsSetCurrent(s32 arg0) {
    extern void gameFixOpponent(); /* used differently here than in its header */
    GSt *g = &gameWork;
    Player *p;
    s32 cur;
    if (g->players[0].state == 2) {
        p = &g->players[0];
    }
    if (g->players[1].state == 2) {
        p = &g->players[1];
    }
    g->fightNo = p->opponentIndex;
    cur = p->opponentIndex % g->opponentCount;
    g->opponent = &p->opponents[cur];
    g->stage = g->opponent->stage;
    g->cpuChr = g->opponent->chr;
    gameFixOpponent(arg0);
}

int opponentsNext(s32 arg0) {
    GSt *g = &gameWork;
    Player *c;
    if (g->players[0].state == 2) {
        c = &g->players[0];
    }
    if (g->players[1].state == 2) {
        c = &g->players[1];
    }
    if (g->mode == 5) {
        if (opponentIsFinal() != 0) {
            g->f9C |= 4;
            return 1;
        }
        if (fn_80024928() != 0) {
            opponentsInitSurvival(c, arg0);
        }
        c->opponentIndex += 1;
        opponentsSetCurrent(arg0);
        return 0;
    }
    if (g->mode == 2) {
        if (c->opponentIndex == 3 && c->straightWins >= 4 && c->creditCount == 1 && (optionData.unlockedChrs & 8)) {
            c->opponents[c->opponentIndex + 1].chr = 9;
            c->opponents[c->opponentIndex + 1].level += 0x10;
        }
    }
    if (opponentIsFinal() != 0) {
        g->f9C |= 4;
        return 1;
    }
    c->opponentIndex += 1;
    if (g->mode == 9) {
        opponentsInitTeam(c, arg0);
    }
    opponentsSetCurrent(arg0);
    return 0;
}

void cpuInitLevel(s32 unused0) {
    GSt *g = &gameWork;
    if (g->mode == 5) {
        g->cpuLevel = g->fightNo * 12;
    } else {
        g->cpuLevel = g->opponent->level;
    }
    if (g->cpuLevel < 0) {
        g->cpuLevel = 0;
    }
    if (g->cpuLevel > 0xFF) {
        g->cpuLevel = 0xFF;
    }
}

void cpuUpdateLevel(s32 arg0, s32 arg1) {
    GSt *g = &gameWork;
    if (g->mode == 5) {
        g->cpuLevel = g->fightNo * 12;
    } else if (g->mode == 7) {
        g->cpuLevel = 0xFF;
    } else {
        s32 v = g->opponent->level;
        if ((g->cpuLevel & 0x100) || arg1 != 0) {
            g->cpuLevel &= 0xFF;
            if (g->cpuLevel < v - 0x32) g->cpuLevel = v - 0x32;
            if (g->cpuLevel > v + 0x1F) g->cpuLevel = v + 0x1F;
        } else {
            if (g->cpuLevel < v) g->cpuLevel = v;
            if (g->cpuLevel > v + 0x1F) g->cpuLevel = v + 0x1F;
        }
    }
    if (g->cpuLevel < 0) g->cpuLevel = 0;
    if (g->cpuLevel > 0xFF) g->cpuLevel = 0xFF;
}

void cpuAddLevel(s32 arg0, s32 arg1) {
    GSt *g = &gameWork;
    s32 t = g->cpuLevel + arg0;
    if (t < 0) {
        g->cpuLevel = 0;
    } else if (t > 0xFF) {
        g->cpuLevel = 0xFF;
    } else {
        g->cpuLevel = t;
    }
    if (arg1 != 0) {
        g->cpuLevel |= 0x100;
    }
}

void cmdResetStates(CmdState *p) {
    int i;
    for (i = 0; i < 48; i++) {
        p[i].step = 0;
        p[i].held = 0;
        p[i].missed = 0;
        p[i].total = 0;
    }
}

void chrClearSpAtk(Chr *a) {
    Chr *p = a;
    int i;
    a->spAtkFlags = 0;
    a->spAtkPriority = 0;
    a->spAtkTime = 0;
    for (i = 0; i < 6; i++) {
        p->cmdStates[0].step = 0; p->cmdStates[0].held = 0; p->cmdStates[0].missed = 0; p->cmdStates[0].total = 0;
        p->cmdStates[1].step = 0; p->cmdStates[1].held = 0; p->cmdStates[1].missed = 0; p->cmdStates[1].total = 0;
        p->cmdStates[2].step = 0; p->cmdStates[2].held = 0; p->cmdStates[2].missed = 0; p->cmdStates[2].total = 0;
        p->cmdStates[3].step = 0; p->cmdStates[3].held = 0; p->cmdStates[3].missed = 0; p->cmdStates[3].total = 0;
        p->cmdStates[4].step = 0; p->cmdStates[4].held = 0; p->cmdStates[4].missed = 0; p->cmdStates[4].total = 0;
        p->cmdStates[5].step = 0; p->cmdStates[5].held = 0; p->cmdStates[5].missed = 0; p->cmdStates[5].total = 0;
        p->cmdStates[6].step = 0; p->cmdStates[6].held = 0; p->cmdStates[6].missed = 0; p->cmdStates[6].total = 0;
        p->cmdStates[7].step = 0; p->cmdStates[7].held = 0; p->cmdStates[7].missed = 0; p->cmdStates[7].total = 0;
        (s16 *) p += 32;
    }
}

void chrClearThrow(Chr *arg0) {
    arg0->throwFlags = 0;
    arg0->throwPriority = -1;
    arg0->throwInputTime = 0;
    arg0->throwIndex = -1;
}

void chrClearJpAtk(Chr *arg0) {
    arg0->jpAtkFlags = 0;
    arg0->jpAtkPriority = -1;
    arg0->jpAtkTime = 0;
    arg0->jpAtkDist = 0.0f;
}

void cmdSetList(Chr *arg0, s32 arg1) {
    arg0->cmds = (struct CmdEntry *) arg1;
}
