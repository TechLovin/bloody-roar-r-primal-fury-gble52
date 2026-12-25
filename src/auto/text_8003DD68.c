/* 0x8003DD68-0x800415EC. Original file name unknown; boundaries from constant pools. */
#include "common.h"
#include "auto/text_80006680.h"
#include "auto/text_8000709C.h"
#include "auto/text_8000984C.h"
#include "auto/text_80010120.h"
#include "auto/text_80013C70.h"
#include "auto/text_80016DE4.h"
#include "auto/text_8001E430.h"
#include "auto/text_80022F58.h"
#include "auto/text_8003B800.h"
#include "auto/text_8003DD68.h"
#include "auto/text_8008DFB4.h"
#include "sysdolphin/baselib/random.h"
#include "string.h"

extern s32 rankingCount;
extern s32 rankingFirst;
extern u16 *replayBuffers[2];

typedef struct E800410A0 { s16 w[6]; } E800410A0;
typedef struct C800410A0 { u8 pad0[0x10]; s16 f10; u8 pad1[0x22]; s16 idx; u8 pad2[0x18]; s32 f50; u8 pad3[0x58]; E800410A0 e[1]; } C800410A0;

#define FN_CP(d, s, n) do { u32 _n = (n); void *_s = (s); memcpy((d), _s, _n); } while (0)

typedef struct FnSub30 { char pad0[0x18]; void *work; } FnSub30;
typedef struct FnSub2C { char pad0[0xC]; FnSub30 *script; char pad10[0x38 - 0x10]; s32 wallCount; void *walls; s32 chunkCount; void *chunks; void *hitSetA; void *hitSetB; } FnSub2C;
typedef struct FnA { char pad0[0x668]; Chr *chrA; Chr *chrB; } FnA;
typedef struct FnEnt { char pad0[4]; s16 frame; s16 fightTime; void *scriptA; u32 scriptASize; void *model0A; void *model1A; void *model3A; u32 model0ASize; u32 model1ASize; u32 model3ASize; void *formData0A; void *formData1A; void *formData3A; u32 formData0ASize; u32 formData1ASize; u32 formData3ASize; void *hitSetA; char pad44[8]; u32 hitSetASize; char pad50[8]; void *scriptB; u32 scriptBSize; void *model0B; void *model1B; void *model3B; u32 model0BSize; u32 model1BSize; u32 model3BSize; void *formData0B; void *formData1B; void *formData3B; u32 formData0BSize; u32 formData1BSize; u32 formData3BSize; void *hitSetB; char pad94[8]; u32 hitSetBSize; char padA0[8]; void *stageScript; u32 stageScriptSize; void *walls; void *chunks; u32 wallsSize; u32 chunksSize; void *stageHitSetA; void *stageHitSetB; u32 stageHitSetASize; u32 stageHitSetBSize; } FnEnt;
typedef struct FnC { char pad0[0x30]; struct { char pad[0x10]; s32 unk10; } *unk30; } FnC;
typedef struct FnD { char pad0[0x440]; struct { char pad[0x2C]; FnSub2C *unk2C; } *unk440; } FnD;
typedef struct S8003F018Sub { u8 pad0[0x18]; void *work; } S8003F018Sub;
typedef struct S8003F018Dst {
    u32 f0; s16 frame; s16 fightTime; void *scriptA; u32 scriptASize; void *model0A; void *model1A; void *model3A; u32 model0ASize; u32 model1ASize; u32 model3ASize;
    void *formData0A; void *formData1A; void *formData3A; u32 formData0ASize; u32 formData1ASize; u32 formData3ASize; void *hitSetA; u8 pad44[8]; u32 hitSetASize;
    u8 pad50[8]; void *scriptB; u32 scriptBSize; void *model0B; void *model1B; void *model3B; u32 model0BSize; u32 model1BSize; u32 model3BSize;
    void *formData0B; void *formData1B; void *formData3B; u32 formData0BSize; u32 formData1BSize; u32 formData3BSize; void *hitSetB; u8 pad94[8]; u32 hitSetBSize;
    u8 padA0[8]; void *stageScript; u32 stageScriptSize; void *walls; void *chunks; u32 wallsSize; u32 chunksSize; void *stageHitSetA; void *stageHitSetB; u32 stageHitSetASize; u32 stageHitSetBSize;
} S8003F018Dst;

static inline void cp8003F018(u32 n, void *src, void *dst) {
    memcpy(dst, src, n);
}

static inline void cp8003F018r(void *dst, void *src, u32 n) {
    memcpy(dst, src, n);
}

#define CPR(n, s, d) cp8003F018r(d, s, n)


#define RP(p, o) (*(u8 **)((u8 *)(p) + (o)))

typedef struct { u8 pad0[0x10]; void *model0; void *model1; void *model2; void *model3; void *model4; void *model5; u8 pad1[0x84]; f32 animFrame; } FnObjB;
typedef struct E40EF0 { s32 a; s16 b[4]; } E40EF0;
typedef struct O40EF0 { u8 pad[0xac]; E40EF0 e[8]; } O40EF0;
extern void opponentsInitTeamBattle();
typedef struct GMode { u8 pad0[0x10]; s32 mode; u8 pad14[0x2C]; s32 opponentCount; u8 pad44[0x18]; s32 f5C; u8 pad60[0x14]; s32 f74[16]; u8 padB4[0x5D8]; s32 debugOn; } GMode;
typedef struct PadSys { u8 pad0[0x28]; u32 unlocks2; } PadSys;
static s16 sTbl_8017F0A0[7] = { 1, 2, 3, 4, 5, 6, 7 };
static s16 sTbl_8017F0B0[8] = { 1, 2, 3, 4, 5, 6, 7, 8 };
static s16 sTbl_8017F0C0[12] = { 17, 13, 16, 11, 10, 12, 3, 6, 1, 2, 8, 14 };
static s16 sTbl_8017F0D8[14] = { 17, 13, 16, 11, 10, 12, 3, 6, 1, 2, 8, 14, 7, 9 };
static s16 sTbl_8017F0F4[16] = { 17, 13, 16, 11, 10, 12, 3, 6, 1, 2, 8, 14, 7, 9, 15, 4 };
static s16 sTbl_8017F114[11] = { 17, 13, 16, 11, 12, 3, 6, 1, 2, 8, 14 };
static s16 sTbl_8017F12C[11] = { 13, 16, 11, 10, 12, 3, 6, 1, 2, 8, 14 };
static s16 sTbl_8017F144[11] = { 17, 16, 11, 10, 12, 3, 6, 1, 2, 8, 14 };
static s16 sTbl_8017F15C[11] = { 17, 13, 16, 11, 10, 12, 3, 1, 2, 8, 14 };
static s16 sTbl_8017F174[12] = { 3, 4, 5, 7, 1, 2, 3, 10, 17, 16, 11, 8 };
static s16 sTbl_8017F18C[8][16] = {
    { 0, 1, 2, 3, 4, 5, 6, 7, 8, 8, 8 },
    { 0, 1, 3, 4, 5, 6, 7, 8, 9, 9, 9 },
    { 0, 2, 3, 4, 6, 7, 8, 9, 10, 10, 10 },
    { 0, 2, 4, 6, 7, 8, 9, 10, 11, 11, 11 },
    { 0, 3, 5, 7, 8, 9, 10, 11, 12, 12, 12 },
    { 0, 4, 6, 8, 9, 10, 11, 12, 13, 13, 13 },
    { 3, 6, 8, 9, 10, 11, 12, 14, 15, 15, 15 },
    { 4, 8, 10, 12, 14, 15, 15, 15, 15, 15, 15 },
};

void rankingInitTable(void *arg0, s32 arg1) {
    extern u32 lbl_801FE120;
    extern s32 rankingDefaults[];
    s32 *p = arg0;
    s32 i;
    for (i = 0; i < rankingCount; p += 7, i++) {
        unsigned idx = (i < rankingCount) ? i : rankingCount - 1;
        p[1] = 0;
        p[2] = 0;
        if (arg1 == 0) {
            p[3] = rankingDefaults[idx + 0x78 / 4];
        } else {
            p[3] = rankingDefaults[idx + 0xA0 / 4];
        }
        p[4] = rankingDefaults[idx];
        p[5] = rankingDefaults[idx];
        if (arg1 == 0) {
            *(s16 *)&p[6] = rankingDefaults[idx + 0x28 / 4];
        } else {
            *(s16 *)&p[6] = rankingDefaults[idx + 0x50 / 4];
        }
        *((s16 *)&p[6] + 1) = 0;
        strcpy((char *) p, (const char *) &lbl_801FE120);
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

s32 rankingFind(void *a0, s32 arg1) {
    typedef struct { s32 w[7]; } E;
    u8 *arg0 = a0;
    s32 end;
    s32 i;
    E *e;
    if (gameWork.debugOn != 0 && *(u32 *)((u8 *)optionData + 0x54) != 0) {
        return -1;
    }
    switch (arg1) {
    case 0:
        end = rankingFirst;
        i = end;
        end = rankingCount + end;
        e = (E *)((u8 *)&saveData + 0xEC);
        for (; i < end; i++) {
            if (*(u32 *)(arg0 + 0x58) <= (u32)e[i].w[3]) return i;
        }
        break;
    case 1:
        i = rankingFirst;
        end = rankingCount + rankingFirst;
        e = (E *)((u8 *)&saveData + 0x204);
        for (; i < end; i++) {
            if (*(s32 *)(arg0 + 0x3C) >= e[i].w[4]) return i;
        }
        break;
    case 2:
        i = rankingFirst;
        end = rankingCount + rankingFirst;
        e = (E *)((u8 *)&saveData + 0x434);
        for (; i < end; i++) {
            if (*(s32 *)(arg0 + 0x48) >= e[i].w[5]) return i;
        }
        break;
    case 3:
        i = rankingFirst;
        end = rankingCount + rankingFirst;
        e = (E *)((u8 *)&saveData + 0x31C);
        for (; i < end; i++) {
            if (*(u32 *)(arg0 + 0x58) <= (u32)e[i].w[3]) return i;
        }
        break;
    }
    return -1;
}

void rankingInsert(s32 idx, u8 *a, u8 *b, s32 kind) {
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
    ((u8 *)e)[0] = b[0];
    ((u8 *)e)[1] = b[1];
    ((u8 *)e)[2] = b[2];
    ((u8 *)e)[3] = b[3];
    *(s16 *)((u8 *)e + 0x18) = *(s16 *)(a + 0xA);
    *(s32 *)((u8 *)e + 8) = *(s32 *)(a + 0x24);
    *(s16 *)((u8 *)e + 0x1A) = g->mode;
    *(s32 *)((u8 *)e + 0xC) = *(s32 *)(a + 0x58);
    *(s32 *)((u8 *)e + 0x10) = *(s32 *)(a + 0x3C);
    *(s32 *)((u8 *)e + 0x14) = *(s32 *)(a + 0x48);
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

typedef struct {
    s32 script;
    s32 unk4;
    s32 models[3];
    s32 unk14[3];
    s32 formData[3];
    s32 unk2C[3];
    s32 hitSet;
    s32 unk3C;
    s32 unk40;
    s32 unk44[3];
} E3E358Sub; /* size 0x50 */

typedef struct {
    s32 unk0;
    s16 frame;
    s16 fightTime;
    E3E358Sub scriptA[2];
    s32 stageScript;
    s32 stageScriptSize;
    s32 walls;
    s32 chunks;
    s32 wallsSize;
    s32 chunksSize;
    s32 stageHitSetA;
    s32 stageHitSetB;
    s32 stageHitSetASize;
    s32 stageHitSetBSize;
} E3E358Entry; /* size 0xD0 */

typedef struct {
    s32 unk0[8];
    s32 unk20;
    s32 unk24[3];
    s32 *fight;
} E3E358Ctrl;

typedef struct {
    E3E358Entry entries[5];
    E3E358Ctrl ctrl; /* 0x410 */
} E3E358Work;

void replayInit(s32 *arg0, s32 arg1) {
    extern E3E358Work replayData;
    s32 *task;
    E3E358Ctrl *ctrl;
    s32 i;
    s32 j;

    for (i = 0; i < 8; i++) {
        replayData.ctrl.unk0[i] = 0;
    }
    replayData.ctrl.fight = arg0;
    ctrl = &replayData.ctrl;
    if (arg0 != 0) {
        task = taskCreate(0x13, replayTask, 8);
        task[0] = 0;
        task[1] = arg1;
        ctrl->unk24[0] = arg0[5];
        ctrl->unk24[1] = arg0[6];
        ctrl->unk24[2] = arg0[7];
        for (i = 0; i < 5; i++) {
            E3E358Entry *entry = &replayData.entries[i];
            entry->unk0 = 0;
            entry->frame = -1;
            entry->stageScript = 0;
            entry->walls = 0;
            entry->chunks = 0;
            entry->stageHitSetA = 0;
            entry->stageHitSetB = 0;
            for (j = 0; j < 2; j++) {
                entry->scriptA[j].script = 0;
                entry->scriptA[j].hitSet = 0;
                entry->scriptA[j].unk3C = 0;
                entry->scriptA[j].unk40 = 0;
                entry->scriptA[j].models[0] = 0;
                entry->scriptA[j].formData[0] = 0;
                entry->scriptA[j].models[1] = 0;
                entry->scriptA[j].formData[1] = 0;
                entry->scriptA[j].models[2] = 0;
                entry->scriptA[j].formData[2] = 0;
            }
        }
        replayBuffers[0] = (u16 *) heapAlloc((Blk **) mainHeap, 0xE10);
        replayBuffers[1] = (u16 *) heapAlloc((Blk **) mainHeap, 0xE10);
    }
}

void replayFree(s32 arg0) {
    extern E3E358Work replayData;
    extern s32 replayCtrl[];
    E3E358Ctrl *ctrl = (E3E358Ctrl *)replayCtrl;
    s32 i;
    s32 j;
    s32 k;

    ctrl->unk0[0] = 0;
    for (i = 0; i < 5; i++) {
        E3E358Entry *entry = &replayData.entries[i];
        if ((u32)entry->stageScript != 0) heapFree((Blk **) mainHeap, (Blk *) entry->stageScript);
        if ((u32)entry->walls != 0) heapFree((Blk **) mainHeap, (Blk *) entry->walls);
        if ((u32)entry->chunks != 0) heapFree((Blk **) mainHeap, (Blk *) entry->chunks);
        if ((u32)entry->stageHitSetA != 0) heapFree((Blk **) mainHeap, (Blk *) entry->stageHitSetA);
        if ((u32)entry->stageHitSetB != 0) heapFree((Blk **) mainHeap, (Blk *) entry->stageHitSetB);
        for (j = 0; j < 2; j++) {
            if ((u32)entry->scriptA[j].script != 0) heapFree((Blk **) mainHeap, (Blk *) entry->scriptA[j].script);
            if ((u32)entry->scriptA[j].hitSet != 0) heapFree((Blk **) mainHeap, (Blk *) entry->scriptA[j].hitSet);
            if ((u32)entry->scriptA[j].unk3C != 0) heapFree((Blk **) mainHeap, (Blk *) entry->scriptA[j].unk3C);
            if ((u32)entry->scriptA[j].unk40 != 0) heapFree((Blk **) mainHeap, (Blk *) entry->scriptA[j].unk40);
            for (k = 0; k < 3; k++) {
                if ((u32)entry->scriptA[j].models[k] != 0) heapFree((Blk **) mainHeap, (Blk *) entry->scriptA[j].models[k]);
                if ((u32)entry->scriptA[j].formData[k] != 0) heapFree((Blk **) mainHeap, (Blk *) entry->scriptA[j].formData[k]);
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
        if (pauseState[0] == 0) {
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
    extern u32 replayData[];
    extern u8 replayCtrl[];
    u32 *e = (u32 *)((u8 *)replayData + idx * 0xD0);
    Chr *p0 = gameWork.chrs[0];
    Chr *p1 = gameWork.chrs[1];
    u8 *q = *(u8 **)(*(u8 **)(replayCtrl + 0x30) + 0x2c);
    u8 pad[8];
    e[0] = b;
    *(s16 *)((u8 *)e + 4) = a;
    *(s16 *)((u8 *)e + 6) = *(s32 *)(*(u8 **)(replayCtrl + 0x30) + 0x10);
    CPR(e[3], *(void **)(p0->script + 0x18), (void *)e[2]);
    if ((p0->form & 0xF) == 0) {
        CPR(e[7], (void *)(u32) p0->forms[0].model, (void *)e[4]);
        CPR(e[13], (void *)(u32) p0->forms[0].motion, (void *)e[10]);
    } else if ((u32) p0->model == (u32) p0->forms[0].model) {
        CPR(e[7], (void *)(u32) p0->forms[0].model, (void *)e[4]);
        CPR(e[13], (void *)(u32) p0->forms[0].motion, (void *)e[10]);
    } else if ((u32) p0->model == (u32) p0->forms[1].model) {
        CPR(e[8], (void *)(u32) p0->forms[1].model, (void *)e[5]);
        CPR(e[14], (void *)(u32) p0->forms[1].motion, (void *)e[11]);
    } else {
        CPR(e[9], (void *)(u32) p0->forms[3].model, (void *)e[6]);
        CPR(e[15], (void *)(u32) p0->forms[3].motion, (void *)e[12]);
    }
    CPR(e[19], (void *)(u32) p0->hitSetA, (void *)e[16]);
    CPR(e[23], *(void **)(p1->script + 0x18), (void *)e[22]);
    if ((p1->form & 0xF) == 0) {
        CPR(e[27], (void *)(u32) p1->forms[0].model, (void *)e[24]);
        CPR(e[33], (void *)(u32) p1->forms[0].motion, (void *)e[30]);
    } else if ((u32) p1->model == (u32) p1->forms[0].model) {
        CPR(e[27], (void *)(u32) p1->forms[0].model, (void *)e[24]);
        CPR(e[33], (void *)(u32) p1->forms[0].motion, (void *)e[30]);
    } else if ((u32) p1->model == (u32) p1->forms[1].model) {
        CPR(e[28], (void *)(u32) p1->forms[1].model, (void *)e[25]);
        CPR(e[34], (void *)(u32) p1->forms[1].motion, (void *)e[31]);
    } else {
        CPR(e[29], (void *)(u32) p1->forms[3].model, (void *)e[26]);
        CPR(e[35], (void *)(u32) p1->forms[3].motion, (void *)e[32]);
    }
    CPR(e[39], (void *)(u32) p1->hitSetA, (void *)e[36]);
    if (q != 0) {
        CPR(e[43], *(void **)(*(u8 **)(q + 0xc) + 0x18), (void *)e[42]);
        CPR(e[46], *(void **)(q + 0x3c), (void *)e[44]);
        CPR(e[47], *(void **)(q + 0x44), (void *)e[45]);
        CPR(e[50], *(void **)(q + 0x48), (void *)e[48]);
        CPR(e[51], *(void **)(q + 0x4c), (void *)e[49]);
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
    extern FnEnt replayData[];
    FnEnt *e = &replayData[idx];
    FnEnt *tbl = replayData;
    Chr *b = ((FnA *)&gameWork)->chrB;
    Chr *a = ((FnA *)&gameWork)->chrA;
    FnSub2C *c = ((FnD *)replayData)->unk440->unk2C;
    FnC *p = (FnC *)((char *)replayData + 0x410);

    if (a->hitSetB) colSetEnable((F7Set *) ((s32)a->hitSetB), 0);
    if (a->bodySet) colSetEnable((F7Set *) ((s32)a->bodySet), 0);
    CPR(e->scriptASize, e->scriptA, ((FnSub30 *) a->script)->work);
    if ((a->form & 0xF) == 0) {
        CPR(e->model0ASize, e->model0A, a->forms[0].model);
        CPR(e->formData0ASize, e->formData0A, a->forms[0].motion);
        CPR(e->model1ASize, tbl[3].model1A, a->forms[1].model);
        CPR(e->formData1ASize, tbl[3].formData1A, a->forms[1].motion);
        if (a->forms[3].model && a->forms[0].model != a->forms[3].model) {
            CPR(e->model3ASize, tbl[3].model3A, a->forms[3].model);
            CPR(e->formData3ASize, tbl[3].formData3A, a->forms[3].motion);
        }
    } else if (a->model == a->forms[0].model) {
        CPR(e->model0ASize, e->model0A, a->forms[0].model);
        CPR(e->formData0ASize, e->formData0A, a->forms[0].motion);
        CPR(e->model1ASize, tbl[3].model1A, a->forms[1].model);
        CPR(e->formData1ASize, tbl[3].formData1A, a->forms[1].motion);
    } else if (a->model == a->forms[1].model) {
        CPR(e->model0ASize, tbl[3].model0A, a->forms[0].model);
        CPR(e->formData0ASize, tbl[3].formData0A, a->forms[0].motion);
        CPR(e->model1ASize, e->model1A, a->forms[1].model);
        CPR(e->formData1ASize, e->formData1A, a->forms[1].motion);
        if (a->forms[3].model && a->forms[0].model != a->forms[3].model) {
            CPR(e->model3ASize, tbl[3].model3A, a->forms[3].model);
            CPR(e->formData3ASize, tbl[3].formData3A, a->forms[3].motion);
        }
    } else {
        CPR(e->model0ASize, tbl[3].model0A, a->forms[0].model);
        CPR(e->formData0ASize, tbl[3].formData0A, a->forms[0].motion);
        CPR(e->model1ASize, tbl[3].model1A, a->forms[1].model);
        CPR(e->formData1ASize, tbl[3].formData1A, a->forms[1].motion);
        CPR(e->model3ASize, e->model3A, a->forms[3].model);
        CPR(e->formData3ASize, e->formData3A, a->forms[3].motion);
    }
    CPR(e->hitSetASize, e->hitSetA, a->hitSetA);
    if (a->hitSetB) colSetEnable((F7Set *) ((s32)a->hitSetB), 1);
    if (a->bodySet) colSetEnable((F7Set *) ((s32)a->bodySet), 1);
    if (b->hitSetB) colSetEnable((F7Set *) ((s32)b->hitSetB), 0);
    if (b->bodySet) colSetEnable((F7Set *) ((s32)b->bodySet), 0);
    CPR(e->scriptBSize, e->scriptB, ((FnSub30 *) b->script)->work);
    if ((b->form & 0xF) == 0) {
        CPR(e->model0BSize, e->model0B, b->forms[0].model);
        CPR(e->formData0BSize, e->formData0B, b->forms[0].motion);
        CPR(e->model1BSize, tbl[3].model1B, b->forms[1].model);
        CPR(e->formData1BSize, tbl[3].formData1B, b->forms[1].motion);
        if (b->forms[3].model && b->forms[0].model != b->forms[3].model) {
            CPR(e->model3BSize, tbl[3].model3B, b->forms[3].model);
            CPR(e->formData3BSize, tbl[3].formData3B, b->forms[3].motion);
        }
    } else if (b->model == b->forms[0].model) {
        CPR(e->model0BSize, e->model0B, b->forms[0].model);
        CPR(e->formData0BSize, e->formData0B, b->forms[0].motion);
        CPR(e->model1BSize, tbl[3].model1B, b->forms[1].model);
        CPR(e->formData1BSize, tbl[3].formData1B, b->forms[1].motion);
    } else if (b->model == b->forms[1].model) {
        CPR(e->model0BSize, tbl[3].model0B, b->forms[0].model);
        CPR(e->formData0BSize, tbl[3].formData0B, b->forms[0].motion);
        CPR(e->model1BSize, e->model1B, b->forms[1].model);
        CPR(e->formData1BSize, e->formData1B, b->forms[1].motion);
        if (b->forms[3].model && b->forms[0].model != b->forms[3].model) {
            CPR(e->model3BSize, tbl[3].model3B, b->forms[3].model);
            CPR(e->formData3BSize, tbl[3].formData3B, b->forms[3].motion);
        }
    } else {
        CPR(e->model0BSize, tbl[3].model0B, b->forms[0].model);
        CPR(e->formData0BSize, tbl[3].formData0B, b->forms[0].motion);
        CPR(e->model1BSize, tbl[3].model1B, b->forms[1].model);
        CPR(e->formData1BSize, tbl[3].formData1B, b->forms[1].motion);
        CPR(e->model3BSize, e->model3B, b->forms[3].model);
        CPR(e->formData3BSize, e->formData3B, b->forms[3].motion);
    }
    CPR(e->hitSetBSize, e->hitSetB, b->hitSetA);
    if (b->hitSetB) colSetEnable((F7Set *) ((s32)b->hitSetB), 1);
    if (b->bodySet) colSetEnable((F7Set *) ((s32)b->bodySet), 1);
    if (c) {
        CPR(e->stageScriptSize, e->stageScript, c->script->work);
        CPR(e->wallsSize, e->walls, c->walls);
        CPR(e->chunksSize, e->chunks, c->chunks);
        CPR(e->stageHitSetASize, e->stageHitSetA, c->hitSetA);
        CPR(e->stageHitSetBSize, e->stageHitSetB, c->hitSetB);
    }
    replayUpdateModels(a, b, (void *)c);
    p->unk30->unk10 = e->fightTime;
    return e->frame;
}

void replaySaveAll(s32 idx, s32 a, s32 unused, s32 b) {
    extern S8003F018Dst replayData[];
    extern u8 replayCtrl[];
    S8003F018Dst *e = &replayData[idx];
    Chr *p0 = gameWork.chrs[0];
    Chr *p1 = gameWork.chrs[1];
    u8 *q = RP(RP(replayCtrl, 0x30), 0x2c);
    u8 pad[8];
    e->f0 = b;
    e->frame = a;
    e->fightTime = *(s32 *)(RP(replayCtrl, 0x30) + 0x10);
    CPR(e->scriptASize, ((S8003F018Sub *) p0->script)->work, e->scriptA);
    CPR(e->model0ASize, p0->forms[0].model, e->model0A);
    CPR(e->model1ASize, p0->forms[1].model, e->model1A);
    if (p0->forms[3].model != 0 && p0->forms[3].model != p0->forms[0].model) {
        CPR(e->model3ASize, p0->forms[3].model, e->model3A);
    }
    CPR(e->formData0ASize, p0->forms[0].motion, e->formData0A);
    CPR(e->formData1ASize, p0->forms[1].motion, e->formData1A);
    if (p0->forms[3].motion != 0 && p0->forms[3].motion != p0->forms[0].motion) {
        CPR(e->formData3ASize, p0->forms[3].motion, e->formData3A);
    }
    CPR(e->hitSetASize, p0->hitSetA, e->hitSetA);
    CPR(e->scriptBSize, ((S8003F018Sub *) p1->script)->work, e->scriptB);
    CPR(e->model0BSize, p1->forms[0].model, e->model0B);
    CPR(e->model1BSize, p1->forms[1].model, e->model1B);
    if (p1->forms[3].model != 0 && p1->forms[3].model != p1->forms[0].model) {
        CPR(e->model3BSize, p1->forms[3].model, e->model3B);
    }
    CPR(e->formData0BSize, p1->forms[0].motion, e->formData0B);
    CPR(e->formData1BSize, p1->forms[1].motion, e->formData1B);
    if (p1->forms[3].motion != 0 && p1->forms[3].motion != p1->forms[0].motion) {
        CPR(e->formData3BSize, p1->forms[3].motion, e->formData3B);
    }
    CPR(e->hitSetBSize, p1->hitSetA, e->hitSetB);
    if (q != 0) {
        CPR(e->stageScriptSize, RP(RP(q, 0xc), 0x18), e->stageScript);
        CPR(e->wallsSize, RP(q, 0x3c), e->walls);
        CPR(e->chunksSize, RP(q, 0x44), e->chunks);
        CPR(e->stageHitSetASize, RP(q, 0x48), e->stageHitSetA);
        CPR(e->stageHitSetBSize, RP(q, 0x4c), e->stageHitSetB);
    }
}

s32 replayLoadAll(s32 arg0, s32 arg1) {
    extern s32 replayData[];
    FnEnt *e = (FnEnt *)((char *)replayData + arg0 * 0xD0);
    Chr *b = ((FnA *)&gameWork)->chrB;
    Chr *a = ((FnA *)&gameWork)->chrA;
    FnSub2C *c = ((FnD *)replayData)->unk440->unk2C;
    FnC *p = (FnC *)((char *)replayData + 0x410);
    if (a->hitSetB) colSetEnable((F7Set *) ((s32)a->hitSetB), 0);
    if (a->bodySet) colSetEnable((F7Set *) ((s32)a->bodySet), 0);
    FN_CP(((FnSub30 *) a->script)->work, e->scriptA, e->scriptASize);
    FN_CP(a->forms[0].model, e->model0A, e->model0ASize);
    FN_CP(a->forms[1].model, e->model1A, e->model1ASize);
    if (a->forms[3].model && a->forms[3].model != a->forms[0].model) FN_CP(a->forms[3].model, e->model3A, e->model3ASize);
    FN_CP(a->forms[0].motion, e->formData0A, e->formData0ASize);
    FN_CP(a->forms[1].motion, e->formData1A, e->formData1ASize);
    if (a->forms[3].motion && a->forms[3].motion != a->forms[0].motion) FN_CP(a->forms[3].motion, e->formData3A, e->formData3ASize);
    FN_CP(a->hitSetA, e->hitSetA, e->hitSetASize);
    if (a->hitSetB) colSetEnable((F7Set *) ((s32)a->hitSetB), 1);
    if (a->bodySet) colSetEnable((F7Set *) ((s32)a->bodySet), 1);
    if (b->hitSetB) colSetEnable((F7Set *) ((s32)b->hitSetB), 0);
    if (b->bodySet) colSetEnable((F7Set *) ((s32)b->bodySet), 0);
    FN_CP(((FnSub30 *) b->script)->work, e->scriptB, e->scriptBSize);
    FN_CP(b->forms[0].model, e->model0B, e->model0BSize);
    FN_CP(b->forms[1].model, e->model1B, e->model1BSize);
    if (b->forms[3].model && b->forms[3].model != b->forms[0].model) FN_CP(b->forms[3].model, e->model3B, e->model3BSize);
    FN_CP(b->forms[0].motion, e->formData0B, e->formData0BSize);
    FN_CP(b->forms[1].motion, e->formData1B, e->formData1BSize);
    if (b->forms[3].motion && b->forms[3].motion != b->forms[0].motion) FN_CP(b->forms[3].motion, e->formData3B, e->formData3BSize);
    FN_CP(b->hitSetA, e->hitSetB, e->hitSetBSize);
    if (b->hitSetB) colSetEnable((F7Set *) ((s32)b->hitSetB), 1);
    if (b->bodySet) colSetEnable((F7Set *) ((s32)b->bodySet), 1);
    if (c) {
        FN_CP(c->script->work, e->stageScript, e->stageScriptSize);
        FN_CP(c->walls, e->walls, e->wallsSize);
        FN_CP(c->chunks, e->chunks, e->chunksSize);
        FN_CP(c->hitSetA, e->stageHitSetA, e->stageHitSetASize);
        FN_CP(c->hitSetB, e->stageHitSetB, e->stageHitSetBSize);
    }
    replayUpdateModels(a, b, (void *)c);
    p->unk30->unk10 = e->fightTime;
    return e->frame;
}

s32 replayAlloc(void) {
    extern FnEnt replayData[];
    extern u8 replayCtrl[];
    FnEnt *tbl = replayData;
    FnEnt *e;
    s32 i;
    u8 *p = *(u8 **)(replayCtrl + 0x30);
    Chr *a = ((FnA *)&gameWork)->chrA;
    Chr *b = ((FnA *)&gameWork)->chrB;
    FnSub2C *c = *(FnSub2C **)(p + 0x2C);

    for (i = 0; i < 5; i++) {
        e = &tbl[i];
        e->frame = -1;
        if (e->scriptA == NULL) {
            e->scriptASize = heapGetBlockSize(mainHeap, (s32)((FnSub30 *) a->script)->work);
            e->scriptA = heapAllocEnd((Heap *) mainHeap, e->scriptASize);
        }
        if (e->model0A == NULL) {
            e->model0ASize = heapGetBlockSize(mainHeap, (s32)a->forms[0].model);
            e->model0A = heapAllocEnd((Heap *) mainHeap, e->model0ASize);
        }
        if (e->model1A == NULL) {
            e->model1ASize = heapGetBlockSize(mainHeap, (s32)a->forms[1].model);
            e->model1A = heapAllocEnd((Heap *) mainHeap, e->model1ASize);
        }
        if (e->model3A == NULL && a->forms[3].model != NULL && a->forms[3].model != a->forms[0].model) {
            e->model3ASize = heapGetBlockSize(mainHeap, (s32)a->forms[3].model);
            e->model3A = heapAllocEnd((Heap *) mainHeap, e->model3ASize);
        }
        if (e->formData0A == NULL) {
            e->formData0ASize = heapGetBlockSize(mainHeap, (s32)a->forms[0].motion);
            e->formData0A = heapAllocEnd((Heap *) mainHeap, e->formData0ASize);
        }
        if (e->formData1A == NULL) {
            e->formData1ASize = heapGetBlockSize(mainHeap, (s32)a->forms[1].motion);
            e->formData1A = heapAllocEnd((Heap *) mainHeap, e->formData1ASize);
        }
        if (e->formData3A == NULL && a->forms[3].motion != NULL && a->forms[3].motion != a->forms[0].motion) {
            e->formData3ASize = heapGetBlockSize(mainHeap, (s32)a->forms[3].motion);
            e->formData3A = heapAllocEnd((Heap *) mainHeap, e->formData3ASize);
        }
        if (e->hitSetA == NULL) {
            e->hitSetASize = heapGetBlockSize(mainHeap, (s32)a->hitSetA);
            e->hitSetA = heapAllocEnd((Heap *) mainHeap, e->hitSetASize);
        }
        if (e->scriptB == NULL) {
            e->scriptBSize = heapGetBlockSize(mainHeap, (s32)((FnSub30 *) b->script)->work);
            e->scriptB = heapAllocEnd((Heap *) mainHeap, e->scriptBSize);
        }
        if (e->model0B == NULL) {
            e->model0BSize = heapGetBlockSize(mainHeap, (s32)b->forms[0].model);
            e->model0B = heapAllocEnd((Heap *) mainHeap, e->model0BSize);
        }
        if (e->model1B == NULL) {
            e->model1BSize = heapGetBlockSize(mainHeap, (s32)b->forms[1].model);
            e->model1B = heapAllocEnd((Heap *) mainHeap, e->model1BSize);
        }
        if (e->model3B == NULL && b->forms[3].model != NULL && b->forms[3].model != b->forms[0].model) {
            e->model3BSize = heapGetBlockSize(mainHeap, (s32)b->forms[3].model);
            e->model3B = heapAllocEnd((Heap *) mainHeap, e->model3BSize);
        }
        if (e->formData0B == NULL) {
            e->formData0BSize = heapGetBlockSize(mainHeap, (s32)b->forms[0].motion);
            e->formData0B = heapAllocEnd((Heap *) mainHeap, e->formData0BSize);
        }
        if (e->formData1B == NULL) {
            e->formData1BSize = heapGetBlockSize(mainHeap, (s32)b->forms[1].motion);
            e->formData1B = heapAllocEnd((Heap *) mainHeap, e->formData1BSize);
        }
        if (e->formData3B == NULL && b->forms[3].motion != NULL && b->forms[3].motion != b->forms[0].motion) {
            e->formData3BSize = heapGetBlockSize(mainHeap, (s32)b->forms[3].motion);
            e->formData3B = heapAllocEnd((Heap *) mainHeap, e->formData3BSize);
        }
        if (e->hitSetB == NULL) {
            e->hitSetBSize = heapGetBlockSize(mainHeap, (s32)b->hitSetA);
            e->hitSetB = heapAllocEnd((Heap *) mainHeap, e->hitSetBSize);
        }
        if (c != NULL) {
            if (e->stageScript == NULL) {
                e->stageScriptSize = heapGetBlockSize(mainHeap, (s32)c->script->work);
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
                e->stageHitSetASize = heapGetBlockSize(mainHeap, (s32)c->hitSetA);
                e->stageHitSetA = heapAllocEnd((Heap *) mainHeap, e->stageHitSetASize);
            }
            if (e->stageHitSetB == NULL) {
                e->stageHitSetBSize = heapGetBlockSize(mainHeap, (s32)c->hitSetB);
                e->stageHitSetB = heapAllocEnd((Heap *) mainHeap, e->stageHitSetBSize);
            }
        }
    }
    return 0;
}

void replayUpdate(s32 arg0) {
    extern s32 replayCtrl[];
    s32 *p = replayCtrl;
    switch (p[0]) {
    case 0:
        break;
    case 1:
        if (p[4] == 0) {
            replaySaveState(p[1], p[3], 0, 0);
            p[4] = 0x14;
            p[1] = p[1] + 1;
            if (p[1] >= 3) {
                p[1] = 0;
            }
        } else {
            p[4] = p[4] - 1;
        }
        p[3] = p[3] + 1;
        break;
    case 2:
        p[3] = p[3] + 1;
        break;
    case 3:
    case 4:
    case 5:
        p[3] = p[3] + 1;
        break;
    case 6:
        replaySaveState(p[1], p[3], 0, 1);
        p[4] = 0x168;
        p[1] = p[1] + 1;
        if (p[1] >= 3) {
            p[1] = 0;
        }
        p[0] = 1;
        p[3] = p[3] + 1;
        break;
    }
}

u16 replayInput(s32 a, u16 v, s32 unused2) {
    extern s32 replayCtrl[];
    s32 *p = replayCtrl;
    u16 r;
    if (a >= 2) {
        return v;
    }
    switch (p[0]) {
    case 0:
    default:
        return v;
    case 1:
    case 2:
    case 6:
    write:
        if (p[3] >= 0x708) {
            p[3] = 0;
        }
        p[2] = p[3];
        replayBuffers[a][p[3]] = v;
        return v;
    case 3:
        if (p[3] >= 0x708) {
            p[3] = 0;
        }
        r = replayBuffers[a][p[3]];
        if (p[3] != p[2]) {
            return r;
        }
        p[0] = 4;
    case 4:
        return 0;
    case 5:
        if (p[3] >= 0x708) {
            p[3] = 0;
        }
        r = replayBuffers[a][p[3]];
        if (p[3] != p[2]) {
            return r;
        }
        p[0] = 1;
        goto write;
    }
}

void replayPrepare(s32 arg0) {
    extern s32 replayData[];
    extern void replayAlloc(s32, void *);
    s32 *p = replayData + 0x104;
    s32 a, b;
    p[0] = 2;
    p[1] = 0;
    p[2] = 0;
    p[4] = 0;
    p[3] = 0;
    p[5] = 0;
    p[6] = 0;
    p[7] = 0;
    replayAlloc(0, replayData);
    a = p[3];
    replaySaveAll(3, a, 0, 0);
}

void replayRecord(s32 arg0) {
    extern s32 replayCtrl[];
    replayCtrl[0] = 1;
}

void replayPause(s32 arg0) {
    extern s32 replayCtrl[];
    replayCtrl[0] = 2;
}

void replayStop(s32 arg0) {
    extern s32 replayCtrl[];
    replayCtrl[0] = 0;
}

void replayStart(s32 arg0, s32 arg1) {
    extern void padFlush(); /* used differently here than in its header */
    extern u8 replayData[];
    u8 *b = replayData;
    s32 *g = (s32 *)(b + 0x410);
    g[0] = 3;
    replaySaveAll(4, *(s32 *)(b + 0x41c), 0, 0);
    if (arg0 < 0) {
        g[3] = replayLoadState(3, 0);
        if (g[3] < 0) {
            g[3] = 0x707;
        }
    } else {
        s32 i;
        s32 idx = g[1];
        u8 *p;
        for (i = 0; i < arg0 + 1; i++) {
            idx--;
            if (idx < 0) {
                idx = 2;
            }
        }
        p = b + idx * 0xD0;
        while (idx > 0) {
            if (*(s16 *)(p + 4) >= 0) {
                break;
            }
            p -= 0xD0;
            idx--;
        }
        g[3] = replayLoadState(idx, 0) + 1;
        ((s32 *)g[12])[4]--;
        if (g[3] < 0) {
            g[3] = 0x707;
        }
    }
    padFlush(0);
}


E3E358Entry replayData[5];
E3E358Ctrl replayCtrl;

void replayRestart(s32 arg0, s32 arg1) {
    extern void padFlush(); /* used differently here than in its header */
    E3E358Entry *entries = replayData;
    E3E358Ctrl *ctrl = &replayCtrl;
    ctrl->unk0[0] = 3;
    if (arg0 < 0) {
        ctrl->unk0[3] = replayLoadState(3, 0);
        if (ctrl->unk0[3] < 0) {
            ctrl->unk0[3] = 0x707;
        }
    } else {
        s32 i;
        s32 idx = ctrl->unk0[1];
        E3E358Entry *entry;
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
        ctrl->unk0[3] = replayLoadState(idx, 0) + 1;
        ctrl->fight[4]--;
        if (ctrl->unk0[3] < 0) {
            ctrl->unk0[3] = 0x707;
        }
    }
    padFlush(0);
}

void fn_8003FF2C(s32 arg0) {
    replayCtrl.unk0[0] = 0;
}

void replayEnd(void) {
    extern void padFlush(); /* used differently here than in its header */
    s32 pad[2];
    replayCtrl.unk0[0] = 0;
    replayCtrl.unk0[3] = replayLoadAll(4, 0);
    padFlush(0);
}

s32 replayState(s32 arg0) {
    s32 *p = (s32 *)&replayCtrl;
    if (arg0 < 0) {
        return p[0];
    }
    p[0] = arg0;
    return arg0;
}

s32 fn_8003FFA8(s32 arg0) {
    s32 *p = (s32 *)&replayCtrl;
    if (arg0 < 0) {
        return p[5];
    }
    p[5] = arg0;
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

void opponentsForPlayer(PlSt *a, s32 arg1) {
    GMode *g = (GMode *)&gameWork;
    PadInput *pad;
    s32 i;
    if (g->mode != 4 && g->mode != 7 && g->debugOn != 0) {
        if (((PadSys *)optionData)->unlocks2 & 1) {
            pad = padStates;
            if (pad[a->index].held & 0x40) {
                a->chrFlags &= 0xF;
                a->chrFlags |= 0x10;
            }
        }
        if (((PadSys *)optionData)->unlocks2 & 2) {
            pad = padStates;
            if (pad[a->index].held & 0x20) {
                a->chrFlags &= 0xF;
                a->chrFlags |= 0x20;
            }
        }
        if (((PadSys *)optionData)->unlocks2 & 4) {
            pad = padStates;
            if ((pad[a->index].held & 0x40) && (pad[a->index].held & 0x20)) {
                a->chrFlags &= 0xF;
                a->chrFlags |= 0x40;
            }
        }
    }
    if (g->mode == 2) {
        randShuffle(sTbl_8017F0A0, 7, 0);
        randShuffle(sTbl_8017F0B0, 8, 0);
        switch (a->chr) {
        case 1: case 2: case 12:
            for (i = 0; i < g->opponentCount; i++) {
                if (i == g->opponentCount - 1) {
                    a->ent[i].stage = 8;
                } else {
                    a->ent[i].stage = sTbl_8017F0A0[i];
                }
            }
            break;
        case 7:
            for (i = 0; i < g->opponentCount; i++) {
                if (i == g->opponentCount - 1) {
                    a->ent[i].stage = 9;
                } else {
                    a->ent[i].stage = sTbl_8017F0B0[i];
                }
            }
            break;
        case 4: case 13: case 15:
            for (i = 0; i < g->opponentCount; i++) {
                if (i == g->opponentCount - 1) {
                    a->ent[i].stage = 10;
                } else if (i == g->opponentCount - 2) {
                    a->ent[i].stage = 8;
                } else {
                    a->ent[i].stage = sTbl_8017F0A0[i];
                }
            }
            break;
        case 0: case 3: case 5: case 6: case 8: case 9: case 10: case 11: case 14: case 16: case 17:
        default:
            for (i = 0; i < g->opponentCount; i++) {
                if (i == g->opponentCount - 1) {
                    a->ent[i].stage = 9;
                } else if (i == g->opponentCount - 2) {
                    a->ent[i].stage = 8;
                } else {
                    a->ent[i].stage = sTbl_8017F0A0[i];
                }
            }
            break;
        }
        randShuffle(sTbl_8017F0C0, 12, 0);
        a->f16C = sTbl_8017F0C0[11];
        a->ent[0].flags |= 1;
        a->ent[g->opponentCount - 2].flags |= 2;
        a->ent[g->opponentCount - 1].flags |= 6;
        switch (a->chr) {
        case 1:
            randShuffle(sTbl_8017F114, 11, 0);
            a->f16C = sTbl_8017F114[10];
            for (i = 0; i < g->opponentCount; i++) {
                a->ent[i].chr = sTbl_8017F114[i];
            }
            a->ent[g->opponentCount - 2].chr = 7;
            a->ent[g->opponentCount - 1].chr = 10;
            break;
        case 2:
            randShuffle(sTbl_8017F12C, 11, 0);
            a->f16C = sTbl_8017F12C[10];
            for (i = 0; i < g->opponentCount; i++) {
                a->ent[i].chr = sTbl_8017F12C[i];
            }
            a->ent[g->opponentCount - 2].chr = 7;
            a->ent[g->opponentCount - 1].chr = 17;
            break;
        case 3:
            randShuffle(sTbl_8017F144, 11, 0);
            a->f16C = sTbl_8017F144[10];
            for (i = 0; i < g->opponentCount; i++) {
                a->ent[i].chr = sTbl_8017F144[i];
            }
            a->ent[g->opponentCount - 2].chr = 7;
            a->ent[g->opponentCount - 1].chr = 13;
            break;
        case 8:
            randShuffle(sTbl_8017F15C, 11, 0);
            a->f16C = sTbl_8017F15C[10];
            for (i = 0; i < g->opponentCount; i++) {
                a->ent[i].chr = sTbl_8017F15C[i];
            }
            a->ent[g->opponentCount - 2].chr = 7;
            a->ent[g->opponentCount - 1].chr = 6;
            break;
        case 7:
            for (i = 0; i < g->opponentCount; i++) {
                a->ent[i].chr = sTbl_8017F0C0[i];
            }
            a->ent[g->opponentCount - 1].chr = 4;
            a->ent[g->opponentCount - 2].flags &= ~2;
            break;
        case 4: case 13: case 15:
            for (i = 0; i < g->opponentCount; i++) {
                a->ent[i].chr = sTbl_8017F0C0[i];
            }
            a->ent[g->opponentCount - 2].chr = 7;
            a->ent[g->opponentCount - 1].chr = 15;
            break;
        case 9:
            for (i = 0; i < g->opponentCount; i++) {
                a->ent[i].chr = sTbl_8017F0C0[i];
            }
            a->ent[g->opponentCount - 2].chr = 7;
            a->ent[g->opponentCount - 1].chr = 15;
            break;
        case 0: case 5: case 6: case 10: case 11: case 12: case 14: case 16: case 17:
        default:
            for (i = 0; i < g->opponentCount; i++) {
                a->ent[i].chr = sTbl_8017F0C0[i];
            }
            a->ent[g->opponentCount - 2].chr = 7;
            a->ent[g->opponentCount - 1].chr = 4;
            break;
        }
        opponentsSetCurrent(arg1);
    }
}

void opponentsInitArcade(void *arg) {
    PlSt *a = arg;
    GMode *g = (GMode *)&gameWork;
    s16 sel = optionData[2];
    s32 i;
    if (g->opponentCount == 0) {
        g->opponentCount = 2;
    } else {
        g->opponentCount = 8;
    }
    randShuffle(sTbl_8017F0A0, 7, 0);
    randShuffle(sTbl_8017F0C0, 12, 0);
    a->f16C = sTbl_8017F0C0[11];
    for (i = 0; i < g->opponentCount; i++) {
        if (i == g->opponentCount - 1) {
            a->ent[i].stage = 9;
            a->ent[i].chr = 4;
        } else if (i == g->opponentCount - 2) {
            a->ent[i].stage = 8;
            a->ent[i].chr = 7;
        } else {
            a->ent[i].stage = sTbl_8017F0A0[i];
            a->ent[i].chr = sTbl_8017F0C0[i];
        }
        a->ent[i].f8 = sTbl_8017F18C[sel][i] << 4;
    }
    a->ent[0].flags |= 1;
    a->ent[g->opponentCount - 2].flags |= 2;
    a->ent[g->opponentCount - 1].flags |= 6;
}

void opponentsInitSurvival(void *arg, s32 unused1) {
    PlSt *a = arg;
    GMode *g = (GMode *)&gameWork;
    u32 num = 7;
    s32 i;

    if (g->opponentCount == 0) {
        g->opponentCount = 2;
    } else {
        g->opponentCount = 16;
    }
    randShuffle(sTbl_8017F0B0, 8, 0);
    randShuffle(sTbl_8017F0D8, 14, 0);
    for (i = 0; i < g->opponentCount; i++) {
        if (i == g->opponentCount - 1) {
            a->ent[i].stage = 10;
            a->ent[i].chr = 15;
        } else if (i == g->opponentCount - 2) {
            a->ent[i].stage = 9;
            a->ent[i].chr = 4;
        } else {
            a->ent[i].stage = sTbl_8017F0B0[i % num];
            a->ent[i].chr = sTbl_8017F0D8[i];
        }
    }
    a->ent[0].flags |= 1;
    a->ent[g->opponentCount - 1].flags |= 2;
}

void opponentsInitTimeAttack(void *arg) {
    PlSt *a = arg;
    GMode *g = (GMode *)&gameWork;
    s16 sel = 4;
    s32 i;
    if (g->opponentCount == 0) {
        g->opponentCount = 2;
    } else {
        g->opponentCount = 10;
    }
    randShuffle(sTbl_8017F0B0, 8, 0);
    randShuffle(sTbl_8017F0D8, 14, 0);
    for (i = 0; i < g->opponentCount; i++) {
        if (i == g->opponentCount - 1) {
            a->ent[i].stage = 10;
            a->ent[i].chr = 15;
        } else if (i == g->opponentCount - 2) {
            a->ent[i].stage = 9;
            a->ent[i].chr = 4;
        } else {
            a->ent[i].stage = sTbl_8017F0B0[i];
            a->ent[i].chr = sTbl_8017F0D8[i];
        }
        a->ent[i].f8 = sTbl_8017F18C[sel][i] << 4;
    }
    a->ent[0].flags |= 1;
    a->ent[g->opponentCount - 2].flags |= 2;
    a->ent[g->opponentCount - 1].flags |= 6;
}

void opponentsInitTeam(u8 *arg0) {
    s32 *g = (s32 *)&gameWork;
    u32 *w = (u32 *)(arg0 + 0xAC) + *(s16 *)(arg0 + 0x34) * 3;
    s32 i;
    if (*w & 4) {
        switch (g[0x5C / 4]) {
        case 3:
            g[0x74 / 4] = 0x10;
            g[0x78 / 4] = 4;
            g[0x7C / 4] = 0xF;
            break;
        default:
            g[0x74 / 4] = 6;
            g[0x78 / 4] = 0xC;
            g[0x7C / 4] = 0x10;
            g[0x80 / 4] = 4;
            g[0x84 / 4] = 0xF;
            break;
        }
    } else {
        randShuffle(sTbl_8017F0F4, 0x10, 0);
        for (i = 0; i < g[0x5C / 4]; i++) {
            g[0x74 / 4 + i] = sTbl_8017F0F4[i];
        }
    }
}

void opponentsInitTeam();
void opponentsInitTeamBattle(PlSt *a, s32 arg1) {
    GMode *g = (GMode *)&gameWork;
    s16 sel = optionData[2];
    s32 i;
    if (g->opponentCount == 0) {
        g->opponentCount = 2;
    } else {
        g->opponentCount = 9;
    }
    randShuffle(sTbl_8017F0A0, 7, 0);
    randShuffle(sTbl_8017F0D8, 14, 0);
    for (i = 0; i < g->opponentCount; i++) {
        if (i == g->opponentCount - 1) {
            a->ent[i].stage = 10;
            a->ent[i].chr = 4;
        } else if (i == g->opponentCount - 2) {
            a->ent[i].stage = 8;
            a->ent[i].chr = 7;
        } else {
            a->ent[i].stage = sTbl_8017F0A0[i];
            a->ent[i].chr = sTbl_8017F0D8[i];
        }
        a->ent[i].f8 = sTbl_8017F18C[sel][i] << 4;
    }
    a->ent[0].flags |= 1;
    a->ent[g->opponentCount - 1].flags |= 6;
    opponentsInitTeam(a, arg1);
}

void opponentsInitOther(void *arg) {
    PlSt *a = arg;
    GMode *g = (GMode *)&gameWork;
    s16 sel = optionData[2];
    s32 i;
    if (g->opponentCount == 0) {
        g->opponentCount = 2;
    } else {
        g->opponentCount = 6;
    }
    randShuffle(sTbl_8017F0A0, 7, 0);
    randShuffle(sTbl_8017F0C0, 12, 0);
    a->f16C = sTbl_8017F0C0[11];
    for (i = 0; i < g->opponentCount; i++) {
        a->ent[i].stage = sTbl_8017F0A0[i];
        a->ent[i].chr = sTbl_8017F0C0[i];
        a->ent[i].f8 = sTbl_8017F18C[sel][i] << 4;
    }
    a->ent[0].flags |= 1;
    a->ent[g->opponentCount - 1].flags |= 6;
    for (i = 0; i < g->f5C; i++) {
        g->f74[i] = sTbl_8017F0C0[i];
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

void opponentsInit(PlSt *arg0, s32 arg1) {
    O40EF0 *p = (O40EF0 *)arg0;
    GSt *g = &gameWork;
    s32 i;
    s32 j;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 8; j++) {
            p->e[j].a = 0;
            p->e[j].b[0] = 0;
            p->e[j].b[1] = 0;
            p->e[j].b[2] = 0;
            p->e[j].b[3] = 0;
        }
        p = (O40EF0 *)((u8 *)p + 0x60);
    }
    switch (g->mode) {
    case 2: opponentsInitArcade(arg0); break;
    case 5: opponentsInitSurvival(arg0, arg1); break;
    case 6: opponentsInitTimeAttack(arg0); break;
    case 9: opponentsInitTeamBattle(arg0, arg1); break;
    case 0: case 1: case 3: case 4: case 7: case 8: case 10: case 11: case 12: case 13:
    default: opponentsInitOther(arg0); break;
    }
}

void opponentsSetCurrent(s32 arg0) {
    extern void gameFixOpponent(); /* used differently here than in its header */
    u8 *g = (u8 *)&gameWork;
    C800410A0 *p;
    s32 cur;
    if (*(s16 *)(g + 0xAA) == 2) {
        p = (C800410A0 *)(g + 0xA4);
    }
    if (*(s16 *)(g + 0x21A) == 2) {
        p = (C800410A0 *)(g + 0x214);
    }
    *(s32 *)(g + 0x48) = p->idx;
    cur = p->idx % *(s32 *)(g + 0x40);
    *(E800410A0 **)(g + 0xA0) = &p->e[cur];
    *(s32 *)(g + 0x44) = (*(E800410A0 **)(g + 0xA0))->w[2];
    *(s32 *)(g + 0x30) = (*(E800410A0 **)(g + 0xA0))->w[3];
    gameFixOpponent(arg0);
}

int opponentsNext(s32 arg0) {
    extern void opponentsInitTeam(C800410A0 *, s32);
    u8 *g = (u8 *)&gameWork;
    C800410A0 *c;
    if (*(s16 *)(g + 0xAA) == 2) {
        c = (C800410A0 *)(g + 0xA4);
    }
    if (*(s16 *)(g + 0x21A) == 2) {
        c = (C800410A0 *)(g + 0x214);
    }
    if (*(s32 *)(g + 0x10) == 5) {
        if (opponentIsFinal() != 0) {
            *(s32 *)(g + 0x9C) |= 4;
            return 1;
        }
        if (fn_80024928() != 0) {
            opponentsInitSurvival(c, arg0);
        }
        c->idx += 1;
        opponentsSetCurrent(arg0);
        return 0;
    }
    if (*(s32 *)(g + 0x10) == 2) {
        if (c->idx == 3 && c->f50 >= 4 && c->f10 == 1 && (*(u32 *)((u8 *)optionData + 0x24) & 8)) {
            c->e[c->idx].w[9] = 9;
            c->e[c->idx].w[10] += 0x10;
        }
    }
    if (opponentIsFinal() != 0) {
        *(s32 *)(g + 0x9C) |= 4;
        return 1;
    }
    c->idx += 1;
    if (*(s32 *)(g + 0x10) == 9) {
        opponentsInitTeam(c, arg0);
    }
    opponentsSetCurrent(arg0);
    return 0;
}

void cpuInitLevel(s32 unused0) {
    s32 *g = (s32 *)&gameWork;
    if (g[4] == 5) {
        g[0x50 / 4] = g[0x48 / 4] * 12;
    } else {
        g[0x50 / 4] = (*(s16 **)((u8 *)g + 0xA0))[4];
    }
    if (g[0x50 / 4] < 0) {
        g[0x50 / 4] = 0;
    }
    if (g[0x50 / 4] > 0xFF) {
        g[0x50 / 4] = 0xFF;
    }
}

void cpuUpdateLevel(s32 arg0, s32 arg1) {
    s32 *g = (s32 *)&gameWork;
    if (g[4] == 5) {
        g[0x14] = g[0x12] * 12;
    } else if (g[4] == 7) {
        g[0x14] = 0xFF;
    } else {
        s32 v = *(s16 *)(g[0x28] + 8);
        if ((g[0x14] & 0x100) || arg1 != 0) {
            g[0x14] &= 0xFF;
            if (g[0x14] < v - 0x32) g[0x14] = v - 0x32;
            if (g[0x14] > v + 0x1F) g[0x14] = v + 0x1F;
        } else {
            if (g[0x14] < v) g[0x14] = v;
            if (g[0x14] > v + 0x1F) g[0x14] = v + 0x1F;
        }
    }
    if (g[0x14] < 0) g[0x14] = 0;
    if (g[0x14] > 0xFF) g[0x14] = 0xFF;
}

void cpuAddLevel(s32 arg0, s32 arg1) {
    s32 *g = (s32 *)&gameWork;
    s32 t = g[0x14] + arg0;
    if (t < 0) {
        g[0x14] = 0;
    } else if (t > 0xFF) {
        g[0x14] = 0xFF;
    } else {
        g[0x14] = t;
    }
    if (arg1 != 0) {
        g[0x14] |= 0x100;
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
