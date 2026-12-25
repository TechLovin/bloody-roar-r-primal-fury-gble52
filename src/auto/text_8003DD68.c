/* 0x8003DD68-0x800415EC. Original file name unknown; boundaries from constant pools. */
#include "common.h"

typedef struct E800410A0 { s16 w[6]; } E800410A0;
typedef struct C800410A0 { u8 pad0[0x10]; s16 f10; u8 pad1[0x22]; s16 idx; u8 pad2[0x18]; s32 f50; u8 pad3[0x58]; E800410A0 e[1]; } C800410A0;
extern u32 HSD_Rand();

#define FN_CP(d, s, n) do { u32 _n = (n); void *_s = (s); memcpy((d), _s, _n); } while (0)

typedef struct FnSub30 { char pad0[0x18]; void *work; } FnSub30;
typedef struct FnObj {
    char pad0[0x20]; u32 form; char pad24[0xC]; FnSub30 *script;
    char pad34[0x48 - 0x34]; void *model0;
    char pad4C[4]; void *formData0;
    char pad54[0x78 - 0x54]; void *model1;
    char pad7C[4]; void *formData1;
    char pad84[0xD8 - 0x84]; void *model3;
    char padDC[4]; void *formData3;
    char padE4[0x108 - 0xE4]; void *model;
    char pad10C[0x148 - 0x10C]; void *hitSetA;
    void *hitSetB; void *bodySet;
} FnObj;
typedef struct FnSub2C { char pad0[0xC]; FnSub30 *script; char pad10[0x38 - 0x10]; s32 wallCount; void *walls; s32 chunkCount; void *chunks; void *hitSetA; void *hitSetB; } FnSub2C;
typedef struct FnA { char pad0[0x668]; FnObj *chrA; FnObj *chrB; } FnA;
typedef struct FnEnt { char pad0[4]; s16 frame; s16 fightTime; void *scriptA; u32 scriptASize; void *model0A; void *model1A; void *model3A; u32 model0ASize; u32 model1ASize; u32 model3ASize; void *formData0A; void *formData1A; void *formData3A; u32 formData0ASize; u32 formData1ASize; u32 formData3ASize; void *hitSetA; char pad44[8]; u32 hitSetASize; char pad50[8]; void *scriptB; u32 scriptBSize; void *model0B; void *model1B; void *model3B; u32 model0BSize; u32 model1BSize; u32 model3BSize; void *formData0B; void *formData1B; void *formData3B; u32 formData0BSize; u32 formData1BSize; u32 formData3BSize; void *hitSetB; char pad94[8]; u32 hitSetBSize; char padA0[8]; void *stageScript; u32 stageScriptSize; void *walls; void *chunks; u32 wallsSize; u32 chunksSize; void *stageHitSetA; void *stageHitSetB; u32 stageHitSetASize; u32 stageHitSetBSize; } FnEnt;
typedef struct FnC { char pad0[0x30]; struct { char pad[0x10]; s32 unk10; } *unk30; } FnC;
typedef struct FnD { char pad0[0x440]; struct { char pad[0x2C]; FnSub2C *unk2C; } *unk440; } FnD;
extern void *memcpy(void *, const void *, unsigned long);
typedef struct S8003F018Sub { u8 pad0[0x18]; void *work; } S8003F018Sub;
typedef struct S8003F018Src {
    u8 pad0[0x30]; S8003F018Sub *script; u8 pad34[0x14]; void *model0; u8 pad4c[4]; void *formData0;
    u8 pad54[0x24]; void *model1; u8 pad7c[4]; void *formData1; u8 pad84[0x54]; void *model3; u8 padDC[4]; void *formData3;
    u8 pade4[0x64]; void *hitSetA;
} S8003F018Src;
typedef struct S8003F018Dst {
    u32 f0; s16 frame; s16 fightTime; void *scriptA; u32 scriptASize; void *model0A; void *model1A; void *model3A; u32 model0ASize; u32 model1ASize; u32 model3ASize;
    void *formData0A; void *formData1A; void *formData3A; u32 formData0ASize; u32 formData1ASize; u32 formData3ASize; void *hitSetA; u8 pad44[8]; u32 hitSetASize;
    u8 pad50[8]; void *scriptB; u32 scriptBSize; void *model0B; void *model1B; void *model3B; u32 model0BSize; u32 model1BSize; u32 model3BSize;
    void *formData0B; void *formData1B; void *formData3B; u32 formData0BSize; u32 formData1BSize; u32 formData3BSize; void *hitSetB; u8 pad94[8]; u32 hitSetBSize;
    u8 padA0[8]; void *stageScript; u32 stageScriptSize; void *walls; void *chunks; u32 wallsSize; u32 chunksSize; void *stageHitSetA; void *stageHitSetB; u32 stageHitSetASize; u32 stageHitSetBSize;
} S8003F018Dst;
extern void *memcpy(void *, const void *, u32);

static inline void cp8003F018(u32 n, void *src, void *dst) {
    memcpy(dst, src, n);
}

static inline void cp8003F018r(void *dst, void *src, u32 n) {
    memcpy(dst, src, n);
}

#define CPR(n, s, d) cp8003F018r(d, s, n)

#define RW(p, o) (*(u32 *)((u8 *)(p) + (o)))

#define RP(p, o) (*(u8 **)((u8 *)(p) + (o)))

void chrClearThrow(void *);
void chrClearJpAtk(void *);
void chrClearSpAtk(u8 *);
void seSetModelSounds(s32 arg0);
typedef struct { u8 pad0[0x48]; void *model0; u8 pad1[0x2C]; void *model1; u8 pad2[0x2C]; void *model2; u8 pad3[0x2C]; void *model3; } FnObjA;
typedef struct { u8 pad0[0x10]; void *model0; void *model1; void *model2; void *model3; void *model4; void *model5; u8 pad1[0x84]; f32 animFrame; } FnObjB;
typedef struct { u8 pad[0xA0]; struct { u32 v, b, c; } ent[1]; } R_8004082C;
typedef struct E40EF0 { s32 a; s16 b[4]; } E40EF0;
typedef struct O40EF0 { u8 pad[0xac]; E40EF0 e[8]; } O40EF0;
extern void opponentsInit();
extern void opponentsInitArcade(void *);
extern void opponentsInitSurvival(void *);
extern void opponentsInitTimeAttack(void *);
extern void opponentsInitTeamBattle();
extern void opponentsInitOther(void *);
typedef struct GSt { s32 pad0[4]; s32 mode; u8 pad14[0x40]; s32 playerMax; } GSt;
extern GSt gameWork;
typedef struct S8003E6FCSrc {
    u8 pad0[0x20];
    u32 form;
    u8 pad24[0x24];
    u32 model0;
    u8 pad4C[4];
    u32 formData0;
    u8 pad54[0x24];
    u32 model1;
    u8 pad7C[4];
    u32 formData1;
    u8 pad84[0x54];
    u32 model3;
    u8 padDC[4];
    u32 formData3;
    u8 pade4[0x24];
    u32 model;
    u8 pad10C[0x3C];
    u32 hitSetA;
} S8003E6FCSrc;
typedef struct PadSt { u8 pad0[0x24]; u32 held; u8 pad28[0x18]; } PadSt;
typedef struct PlEnt { u32 flags; s16 stage; s16 chr; s16 f8; s16 fA; } PlEnt;
typedef struct PlSt { u8 pad0[4]; s16 index; u8 pad6[4]; s16 chr; u8 padC[0x10]; u32 chrFlags; u8 pad20[0x8C]; PlEnt ent[16]; s32 f16C; } PlSt;
typedef struct GMode { u8 pad0[0x10]; s32 mode; u8 pad14[0x2C]; s32 opponentCount; u8 pad44[0x18]; s32 f5C; u8 pad60[0x14]; s32 f74[16]; u8 padB4[0x5D8]; s32 debugOn; } GMode;
typedef struct StageTbl { s16 a[8]; s16 b[8]; s16 c[12]; s16 d[14]; s16 e[16]; s16 f[12]; s16 g[12]; s16 h[12]; s16 i[12]; } StageTbl;
typedef struct PadSys { u8 pad0[0x28]; u32 unlocks2; } PadSys;
void opponentsSetCurrent();
extern StageTbl lbl_8017F0A0;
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
extern void gameFixOpponent();
extern void strcpy(void *, u32 *);
extern char mainHeap[];
extern int heapAlloc();
s32 *taskCreate(s32, void *, s32);
extern s16 optionData[];
extern s16 pauseState[];
typedef struct EVt { u8 pad[0x40]; void *f40; } EVt;
typedef struct EObj { EVt *vt; u8 pad4[0x10]; u32 f14; void *f18; u8 pad1C[0x68]; void *f84; } EObj;
typedef struct ESlot { u32 flags; u8 pad4[0xA4]; EObj *obj; void *link; } ESlot;
typedef struct EOwner { u32 flags; u8 pad4[0x2C]; void *f30; s32 count; ESlot *slots; } EOwner;
void heapFree();
int heapAlloc();
void *heapAllocEnd(char *heap, s32 size);
s32 heapGetBlockSize(void *arg0, s32 arg1);
s32 *taskCreate(s32 arg0, void *arg1, s32 arg2);
void taskDelete();
void padFlush();
extern s32 heapGetBlockSize(void *, s32);
extern void heapFree(void *, s32);

struct EOwner;
void modelUpdateAll(EOwner *p);
s32 modelReqAnimAt(void *arg0, f32 arg1);
void colSetEnable(s32 a0, s32 arg1);
extern u8 saveData[];
void *memcpy(void *, const void *, unsigned long);
extern u8 saveData[];
extern s16 optionData[];
void *memcpy(void *, const void *, unsigned long);
extern void cpuInitLevel();
extern s32 fn_80024928();
void gameFixOpponent();
extern s32 rankingFind(void *, s32);
extern void rankingInsert();
s32 opponentIsFinal(void);
s32 fn_80024928(void);
extern u8 padStates[];
extern s32 fn_8003FFA8(s32);
extern s32 fn_8003E2E0(void *);
extern void cpuUpdateLevel(s32, s32);
s32 fn_8003FFA8(s32 arg0);
s32 fn_8003FFD4(void);
s32 fn_8003FFD4();
extern void replayStart(s32, s32);
extern s32 replayState(s32);
void cpuAddLevel(s32, s32);
void chrUpdateModel(void *p, s32 arg1);
void rankingInitTable(void *arg0, s32 arg1) {
    extern s32 rankingCount;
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
        strcpy(p, &lbl_801FE120);
    }
}

void rankingInit(s32 arg0) {
    extern s32 rankingCount;
    extern s32 rankingFirst;
    extern void rankingInitTable(void *, s32);
    rankingCount = 0xA;
    rankingFirst = 0;
    rankingInitTable(saveData + 0xEC, 0);
    rankingInitTable(saveData + 0x204, 1);
    rankingInitTable(saveData + 0x31C, 0);
    rankingInitTable(saveData + 0x434, 0);
}

s32 rankingFind(void *a0, s32 arg1) {
    typedef struct { s32 w[7]; } E;
    extern u8 saveData[];
    extern s32 rankingCount;
    extern s32 rankingFirst;
    u8 *arg0 = a0;
    s32 end;
    s32 i;
    E *e;
    if (*(s32 *)((u8 *)&gameWork + 0x68C) != 0 && *(u32 *)((u8 *)optionData + 0x54) != 0) {
        return -1;
    }
    switch (arg1) {
    case 0:
        end = rankingFirst;
        i = end;
        end = rankingCount + end;
        e = (E *)(saveData + 0xEC);
        for (; i < end; i++) {
            if (*(u32 *)(arg0 + 0x58) <= (u32)e[i].w[3]) return i;
        }
        break;
    case 1:
        i = rankingFirst;
        end = rankingCount + rankingFirst;
        e = (E *)(saveData + 0x204);
        for (; i < end; i++) {
            if (*(s32 *)(arg0 + 0x3C) >= e[i].w[4]) return i;
        }
        break;
    case 2:
        i = rankingFirst;
        end = rankingCount + rankingFirst;
        e = (E *)(saveData + 0x434);
        for (; i < end; i++) {
            if (*(s32 *)(arg0 + 0x48) >= e[i].w[5]) return i;
        }
        break;
    case 3:
        i = rankingFirst;
        end = rankingCount + rankingFirst;
        e = (E *)(saveData + 0x31C);
        for (; i < end; i++) {
            if (*(u32 *)(arg0 + 0x58) <= (u32)e[i].w[3]) return i;
        }
        break;
    }
    return -1;
}

void rankingInsert(s32 idx, u8 *a, u8 *b, s32 kind) {
    typedef struct { s32 w[7]; } Ent1C;
    extern u8 saveData[];
    extern s32 rankingCount;
    extern s32 rankingFirst;
    GSt *g = &gameWork;
    Ent1C *base;
    Ent1C *e;
    s32 lo;
    s32 n;
    s32 i;
    switch (kind) {
    case 0: base = (Ent1C *)(saveData + 0xEC); break;
    case 1: base = (Ent1C *)(saveData + 0x204); break;
    case 2: base = (Ent1C *)(saveData + 0x434); break;
    case 3: base = (Ent1C *)(saveData + 0x31C); break;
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
        p = saveData + 0xEC;
        break;
    case 1:
        p = saveData + 0x204;
        break;
    case 2:
        p = saveData + 0x434;
        break;
    case 3:
        p = saveData + 0x31C;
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


extern s32 replayTask(s32 *, u32);

void replayInit(s32 *arg0, s32 arg1) {
    extern E3E358Work replayData;
    extern char mainHeap[];
    extern s32 *replayBuffers[2];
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
        replayBuffers[0] = (s32 *)heapAlloc(mainHeap, 0xE10);
        replayBuffers[1] = (s32 *)heapAlloc(mainHeap, 0xE10);
    }
}

void replayFree(s32 arg0) {
    extern char mainHeap[];
    extern E3E358Work replayData;
    extern s32 replayCtrl[];
    extern s32 replayBuffers[2];
    extern void heapFree(void *, s32);
    E3E358Ctrl *ctrl = (E3E358Ctrl *)replayCtrl;
    s32 i;
    s32 j;
    s32 k;

    ctrl->unk0[0] = 0;
    for (i = 0; i < 5; i++) {
        E3E358Entry *entry = &replayData.entries[i];
        if ((u32)entry->stageScript != 0) heapFree(mainHeap, entry->stageScript);
        if ((u32)entry->walls != 0) heapFree(mainHeap, entry->walls);
        if ((u32)entry->chunks != 0) heapFree(mainHeap, entry->chunks);
        if ((u32)entry->stageHitSetA != 0) heapFree(mainHeap, entry->stageHitSetA);
        if ((u32)entry->stageHitSetB != 0) heapFree(mainHeap, entry->stageHitSetB);
        for (j = 0; j < 2; j++) {
            if ((u32)entry->scriptA[j].script != 0) heapFree(mainHeap, entry->scriptA[j].script);
            if ((u32)entry->scriptA[j].hitSet != 0) heapFree(mainHeap, entry->scriptA[j].hitSet);
            if ((u32)entry->scriptA[j].unk3C != 0) heapFree(mainHeap, entry->scriptA[j].unk3C);
            if ((u32)entry->scriptA[j].unk40 != 0) heapFree(mainHeap, entry->scriptA[j].unk40);
            for (k = 0; k < 3; k++) {
                if ((u32)entry->scriptA[j].models[k] != 0) heapFree(mainHeap, entry->scriptA[j].models[k]);
                if ((u32)entry->scriptA[j].formData[k] != 0) heapFree(mainHeap, entry->scriptA[j].formData[k]);
            }
        }
    }
    heapFree(mainHeap, replayBuffers[0]);
    heapFree(mainHeap, replayBuffers[1]);
}

s32 fn_8003E648(s32 arg0) {
    return 0;
}

extern void replayUpdate(s32);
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
    S8003E6FCSrc *p0 = *(S8003E6FCSrc **)((u8 *)&gameWork + 0x668);
    S8003E6FCSrc *p1 = *(S8003E6FCSrc **)((u8 *)&gameWork + 0x66c);
    u8 *q = *(u8 **)(*(u8 **)(replayCtrl + 0x30) + 0x2c);
    u8 pad[8];
    e[0] = b;
    *(s16 *)((u8 *)e + 4) = a;
    *(s16 *)((u8 *)e + 6) = *(s32 *)(*(u8 **)(replayCtrl + 0x30) + 0x10);
    CPR(e[3], *(void **)(*(u8 **)((u8 *)p0 + 0x30) + 0x18), (void *)e[2]);
    if ((p0->form & 0xF) == 0) {
        CPR(e[7], (void *)p0->model0, (void *)e[4]);
        CPR(e[13], (void *)p0->formData0, (void *)e[10]);
    } else if (p0->model == p0->model0) {
        CPR(e[7], (void *)p0->model0, (void *)e[4]);
        CPR(e[13], (void *)p0->formData0, (void *)e[10]);
    } else if (p0->model == p0->model1) {
        CPR(e[8], (void *)p0->model1, (void *)e[5]);
        CPR(e[14], (void *)p0->formData1, (void *)e[11]);
    } else {
        CPR(e[9], (void *)p0->model3, (void *)e[6]);
        CPR(e[15], (void *)p0->formData3, (void *)e[12]);
    }
    CPR(e[19], (void *)p0->hitSetA, (void *)e[16]);
    CPR(e[23], *(void **)(*(u8 **)((u8 *)p1 + 0x30) + 0x18), (void *)e[22]);
    if ((p1->form & 0xF) == 0) {
        CPR(e[27], (void *)p1->model0, (void *)e[24]);
        CPR(e[33], (void *)p1->formData0, (void *)e[30]);
    } else if (p1->model == p1->model0) {
        CPR(e[27], (void *)p1->model0, (void *)e[24]);
        CPR(e[33], (void *)p1->formData0, (void *)e[30]);
    } else if (p1->model == p1->model1) {
        CPR(e[28], (void *)p1->model1, (void *)e[25]);
        CPR(e[34], (void *)p1->formData1, (void *)e[31]);
    } else {
        CPR(e[29], (void *)p1->model3, (void *)e[26]);
        CPR(e[35], (void *)p1->formData3, (void *)e[32]);
    }
    CPR(e[39], (void *)p1->hitSetA, (void *)e[36]);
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

void replayUpdateModels(FnObjA *a, FnObjA *b, FnObjB *c) {
    seSetModelSounds(-1);
    if (a != NULL) {
        if (a->model0 != NULL) modelUpdateAll(a->model0);
        if (a->model1 != NULL) modelUpdateAll(a->model1);
        if (a->model2 != NULL) modelUpdateAll(a->model2);
        if (a->model3 != NULL) modelUpdateAll(a->model3);
        chrUpdateModel(a, 0);
    }
    if (b != NULL) {
        if (b->model0 != NULL) modelUpdateAll(b->model0);
        if (b->model1 != NULL) modelUpdateAll(b->model1);
        if (b->model2 != NULL) modelUpdateAll(b->model2);
        if (b->model3 != NULL) modelUpdateAll(b->model3);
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
    FnObj *b = ((FnA *)&gameWork)->chrB;
    FnObj *a = ((FnA *)&gameWork)->chrA;
    FnSub2C *c = ((FnD *)replayData)->unk440->unk2C;
    FnC *p = (FnC *)((char *)replayData + 0x410);

    if (a->hitSetB) colSetEnable((s32)a->hitSetB, 0);
    if (a->bodySet) colSetEnable((s32)a->bodySet, 0);
    CPR(e->scriptASize, e->scriptA, a->script->work);
    if ((a->form & 0xF) == 0) {
        CPR(e->model0ASize, e->model0A, a->model0);
        CPR(e->formData0ASize, e->formData0A, a->formData0);
        CPR(e->model1ASize, tbl[3].model1A, a->model1);
        CPR(e->formData1ASize, tbl[3].formData1A, a->formData1);
        if (a->model3 && a->model0 != a->model3) {
            CPR(e->model3ASize, tbl[3].model3A, a->model3);
            CPR(e->formData3ASize, tbl[3].formData3A, a->formData3);
        }
    } else if (a->model == a->model0) {
        CPR(e->model0ASize, e->model0A, a->model0);
        CPR(e->formData0ASize, e->formData0A, a->formData0);
        CPR(e->model1ASize, tbl[3].model1A, a->model1);
        CPR(e->formData1ASize, tbl[3].formData1A, a->formData1);
    } else if (a->model == a->model1) {
        CPR(e->model0ASize, tbl[3].model0A, a->model0);
        CPR(e->formData0ASize, tbl[3].formData0A, a->formData0);
        CPR(e->model1ASize, e->model1A, a->model1);
        CPR(e->formData1ASize, e->formData1A, a->formData1);
        if (a->model3 && a->model0 != a->model3) {
            CPR(e->model3ASize, tbl[3].model3A, a->model3);
            CPR(e->formData3ASize, tbl[3].formData3A, a->formData3);
        }
    } else {
        CPR(e->model0ASize, tbl[3].model0A, a->model0);
        CPR(e->formData0ASize, tbl[3].formData0A, a->formData0);
        CPR(e->model1ASize, tbl[3].model1A, a->model1);
        CPR(e->formData1ASize, tbl[3].formData1A, a->formData1);
        CPR(e->model3ASize, e->model3A, a->model3);
        CPR(e->formData3ASize, e->formData3A, a->formData3);
    }
    CPR(e->hitSetASize, e->hitSetA, a->hitSetA);
    if (a->hitSetB) colSetEnable((s32)a->hitSetB, 1);
    if (a->bodySet) colSetEnable((s32)a->bodySet, 1);
    if (b->hitSetB) colSetEnable((s32)b->hitSetB, 0);
    if (b->bodySet) colSetEnable((s32)b->bodySet, 0);
    CPR(e->scriptBSize, e->scriptB, b->script->work);
    if ((b->form & 0xF) == 0) {
        CPR(e->model0BSize, e->model0B, b->model0);
        CPR(e->formData0BSize, e->formData0B, b->formData0);
        CPR(e->model1BSize, tbl[3].model1B, b->model1);
        CPR(e->formData1BSize, tbl[3].formData1B, b->formData1);
        if (b->model3 && b->model0 != b->model3) {
            CPR(e->model3BSize, tbl[3].model3B, b->model3);
            CPR(e->formData3BSize, tbl[3].formData3B, b->formData3);
        }
    } else if (b->model == b->model0) {
        CPR(e->model0BSize, e->model0B, b->model0);
        CPR(e->formData0BSize, e->formData0B, b->formData0);
        CPR(e->model1BSize, tbl[3].model1B, b->model1);
        CPR(e->formData1BSize, tbl[3].formData1B, b->formData1);
    } else if (b->model == b->model1) {
        CPR(e->model0BSize, tbl[3].model0B, b->model0);
        CPR(e->formData0BSize, tbl[3].formData0B, b->formData0);
        CPR(e->model1BSize, e->model1B, b->model1);
        CPR(e->formData1BSize, e->formData1B, b->formData1);
        if (b->model3 && b->model0 != b->model3) {
            CPR(e->model3BSize, tbl[3].model3B, b->model3);
            CPR(e->formData3BSize, tbl[3].formData3B, b->formData3);
        }
    } else {
        CPR(e->model0BSize, tbl[3].model0B, b->model0);
        CPR(e->formData0BSize, tbl[3].formData0B, b->formData0);
        CPR(e->model1BSize, tbl[3].model1B, b->model1);
        CPR(e->formData1BSize, tbl[3].formData1B, b->formData1);
        CPR(e->model3BSize, e->model3B, b->model3);
        CPR(e->formData3BSize, e->formData3B, b->formData3);
    }
    CPR(e->hitSetBSize, e->hitSetB, b->hitSetA);
    if (b->hitSetB) colSetEnable((s32)b->hitSetB, 1);
    if (b->bodySet) colSetEnable((s32)b->bodySet, 1);
    if (c) {
        CPR(e->stageScriptSize, e->stageScript, c->script->work);
        CPR(e->wallsSize, e->walls, c->walls);
        CPR(e->chunksSize, e->chunks, c->chunks);
        CPR(e->stageHitSetASize, e->stageHitSetA, c->hitSetA);
        CPR(e->stageHitSetBSize, e->stageHitSetB, c->hitSetB);
    }
    replayUpdateModels((void *)a, (void *)b, (void *)c);
    p->unk30->unk10 = e->fightTime;
    return e->frame;
}

void replaySaveAll(s32 idx, s32 a, s32 unused, s32 b) {
    extern S8003F018Dst replayData[];
    extern u8 replayCtrl[];
    S8003F018Dst *e = &replayData[idx];
    S8003F018Src *p0 = (S8003F018Src *)RP((u8 *)&gameWork, 0x668);
    S8003F018Src *p1 = (S8003F018Src *)RP((u8 *)&gameWork, 0x66c);
    u8 *q = RP(RP(replayCtrl, 0x30), 0x2c);
    u8 pad[8];
    e->f0 = b;
    e->frame = a;
    e->fightTime = *(s32 *)(RP(replayCtrl, 0x30) + 0x10);
    CPR(e->scriptASize, p0->script->work, e->scriptA);
    CPR(e->model0ASize, p0->model0, e->model0A);
    CPR(e->model1ASize, p0->model1, e->model1A);
    if (p0->model3 != 0 && p0->model3 != p0->model0) {
        CPR(e->model3ASize, p0->model3, e->model3A);
    }
    CPR(e->formData0ASize, p0->formData0, e->formData0A);
    CPR(e->formData1ASize, p0->formData1, e->formData1A);
    if (p0->formData3 != 0 && p0->formData3 != p0->formData0) {
        CPR(e->formData3ASize, p0->formData3, e->formData3A);
    }
    CPR(e->hitSetASize, p0->hitSetA, e->hitSetA);
    CPR(e->scriptBSize, p1->script->work, e->scriptB);
    CPR(e->model0BSize, p1->model0, e->model0B);
    CPR(e->model1BSize, p1->model1, e->model1B);
    if (p1->model3 != 0 && p1->model3 != p1->model0) {
        CPR(e->model3BSize, p1->model3, e->model3B);
    }
    CPR(e->formData0BSize, p1->formData0, e->formData0B);
    CPR(e->formData1BSize, p1->formData1, e->formData1B);
    if (p1->formData3 != 0 && p1->formData3 != p1->formData0) {
        CPR(e->formData3BSize, p1->formData3, e->formData3B);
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
    FnObj *b = ((FnA *)&gameWork)->chrB;
    FnObj *a = ((FnA *)&gameWork)->chrA;
    FnSub2C *c = ((FnD *)replayData)->unk440->unk2C;
    FnC *p = (FnC *)((char *)replayData + 0x410);
    if (a->hitSetB) colSetEnable((s32)a->hitSetB, 0);
    if (a->bodySet) colSetEnable((s32)a->bodySet, 0);
    FN_CP(a->script->work, e->scriptA, e->scriptASize);
    FN_CP(a->model0, e->model0A, e->model0ASize);
    FN_CP(a->model1, e->model1A, e->model1ASize);
    if (a->model3 && a->model3 != a->model0) FN_CP(a->model3, e->model3A, e->model3ASize);
    FN_CP(a->formData0, e->formData0A, e->formData0ASize);
    FN_CP(a->formData1, e->formData1A, e->formData1ASize);
    if (a->formData3 && a->formData3 != a->formData0) FN_CP(a->formData3, e->formData3A, e->formData3ASize);
    FN_CP(a->hitSetA, e->hitSetA, e->hitSetASize);
    if (a->hitSetB) colSetEnable((s32)a->hitSetB, 1);
    if (a->bodySet) colSetEnable((s32)a->bodySet, 1);
    if (b->hitSetB) colSetEnable((s32)b->hitSetB, 0);
    if (b->bodySet) colSetEnable((s32)b->bodySet, 0);
    FN_CP(b->script->work, e->scriptB, e->scriptBSize);
    FN_CP(b->model0, e->model0B, e->model0BSize);
    FN_CP(b->model1, e->model1B, e->model1BSize);
    if (b->model3 && b->model3 != b->model0) FN_CP(b->model3, e->model3B, e->model3BSize);
    FN_CP(b->formData0, e->formData0B, e->formData0BSize);
    FN_CP(b->formData1, e->formData1B, e->formData1BSize);
    if (b->formData3 && b->formData3 != b->formData0) FN_CP(b->formData3, e->formData3B, e->formData3BSize);
    FN_CP(b->hitSetA, e->hitSetB, e->hitSetBSize);
    if (b->hitSetB) colSetEnable((s32)b->hitSetB, 1);
    if (b->bodySet) colSetEnable((s32)b->bodySet, 1);
    if (c) {
        FN_CP(c->script->work, e->stageScript, e->stageScriptSize);
        FN_CP(c->walls, e->walls, e->wallsSize);
        FN_CP(c->chunks, e->chunks, e->chunksSize);
        FN_CP(c->hitSetA, e->stageHitSetA, e->stageHitSetASize);
        FN_CP(c->hitSetB, e->stageHitSetB, e->stageHitSetBSize);
    }
    replayUpdateModels((void *)a, (void *)b, (void *)c);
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
    FnObj *a = ((FnA *)&gameWork)->chrA;
    FnObj *b = ((FnA *)&gameWork)->chrB;
    FnSub2C *c = *(FnSub2C **)(p + 0x2C);

    for (i = 0; i < 5; i++) {
        e = &tbl[i];
        e->frame = -1;
        if (e->scriptA == NULL) {
            e->scriptASize = heapGetBlockSize(mainHeap, (s32)a->script->work);
            e->scriptA = heapAllocEnd(mainHeap, e->scriptASize);
        }
        if (e->model0A == NULL) {
            e->model0ASize = heapGetBlockSize(mainHeap, (s32)a->model0);
            e->model0A = heapAllocEnd(mainHeap, e->model0ASize);
        }
        if (e->model1A == NULL) {
            e->model1ASize = heapGetBlockSize(mainHeap, (s32)a->model1);
            e->model1A = heapAllocEnd(mainHeap, e->model1ASize);
        }
        if (e->model3A == NULL && a->model3 != NULL && a->model3 != a->model0) {
            e->model3ASize = heapGetBlockSize(mainHeap, (s32)a->model3);
            e->model3A = heapAllocEnd(mainHeap, e->model3ASize);
        }
        if (e->formData0A == NULL) {
            e->formData0ASize = heapGetBlockSize(mainHeap, (s32)a->formData0);
            e->formData0A = heapAllocEnd(mainHeap, e->formData0ASize);
        }
        if (e->formData1A == NULL) {
            e->formData1ASize = heapGetBlockSize(mainHeap, (s32)a->formData1);
            e->formData1A = heapAllocEnd(mainHeap, e->formData1ASize);
        }
        if (e->formData3A == NULL && a->formData3 != NULL && a->formData3 != a->formData0) {
            e->formData3ASize = heapGetBlockSize(mainHeap, (s32)a->formData3);
            e->formData3A = heapAllocEnd(mainHeap, e->formData3ASize);
        }
        if (e->hitSetA == NULL) {
            e->hitSetASize = heapGetBlockSize(mainHeap, (s32)a->hitSetA);
            e->hitSetA = heapAllocEnd(mainHeap, e->hitSetASize);
        }
        if (e->scriptB == NULL) {
            e->scriptBSize = heapGetBlockSize(mainHeap, (s32)b->script->work);
            e->scriptB = heapAllocEnd(mainHeap, e->scriptBSize);
        }
        if (e->model0B == NULL) {
            e->model0BSize = heapGetBlockSize(mainHeap, (s32)b->model0);
            e->model0B = heapAllocEnd(mainHeap, e->model0BSize);
        }
        if (e->model1B == NULL) {
            e->model1BSize = heapGetBlockSize(mainHeap, (s32)b->model1);
            e->model1B = heapAllocEnd(mainHeap, e->model1BSize);
        }
        if (e->model3B == NULL && b->model3 != NULL && b->model3 != b->model0) {
            e->model3BSize = heapGetBlockSize(mainHeap, (s32)b->model3);
            e->model3B = heapAllocEnd(mainHeap, e->model3BSize);
        }
        if (e->formData0B == NULL) {
            e->formData0BSize = heapGetBlockSize(mainHeap, (s32)b->formData0);
            e->formData0B = heapAllocEnd(mainHeap, e->formData0BSize);
        }
        if (e->formData1B == NULL) {
            e->formData1BSize = heapGetBlockSize(mainHeap, (s32)b->formData1);
            e->formData1B = heapAllocEnd(mainHeap, e->formData1BSize);
        }
        if (e->formData3B == NULL && b->formData3 != NULL && b->formData3 != b->formData0) {
            e->formData3BSize = heapGetBlockSize(mainHeap, (s32)b->formData3);
            e->formData3B = heapAllocEnd(mainHeap, e->formData3BSize);
        }
        if (e->hitSetB == NULL) {
            e->hitSetBSize = heapGetBlockSize(mainHeap, (s32)b->hitSetA);
            e->hitSetB = heapAllocEnd(mainHeap, e->hitSetBSize);
        }
        if (c != NULL) {
            if (e->stageScript == NULL) {
                e->stageScriptSize = heapGetBlockSize(mainHeap, (s32)c->script->work);
                e->stageScript = heapAllocEnd(mainHeap, e->stageScriptSize);
            }
            if (e->walls == NULL) {
                e->wallsSize = c->wallCount * 0x10;
                e->walls = heapAllocEnd(mainHeap, e->wallsSize);
            }
            if (e->chunks == NULL) {
                e->chunksSize = c->chunkCount * 0x34;
                e->chunks = heapAllocEnd(mainHeap, e->chunksSize);
            }
            if (e->stageHitSetA == NULL) {
                e->stageHitSetASize = heapGetBlockSize(mainHeap, (s32)c->hitSetA);
                e->stageHitSetA = heapAllocEnd(mainHeap, e->stageHitSetASize);
            }
            if (e->stageHitSetB == NULL) {
                e->stageHitSetBSize = heapGetBlockSize(mainHeap, (s32)c->hitSetB);
                e->stageHitSetB = heapAllocEnd(mainHeap, e->stageHitSetBSize);
            }
        }
    }
    return 0;
}

void replaySaveState(s32, s32, s32, s32);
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

u16 replayInput(s32 a, u16 v) {
    extern s32 replayCtrl[];
    extern u16 *replayBuffers[2];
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
    extern void replaySaveAll(s32, s32, s32, s32);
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
    extern u8 replayData[];
    extern void replaySaveAll(s32, s32, s32, s32);
    extern s32 replayLoadState(s32, s32);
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

extern s32 replayLoadAll(s32, s32);
extern s32 replayLoadState(s32, s32);
extern u32 HSD_Rand();
extern s16 lbl_8017F0F4[16];
void randShuffle();

E3E358Entry replayData[5];
E3E358Ctrl replayCtrl;

void replayRestart(s32 arg0, s32 arg1) {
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
    PadSt *pad;
    s32 i;
    if (g->mode != 4 && g->mode != 7 && g->debugOn != 0) {
        if (((PadSys *)optionData)->unlocks2 & 1) {
            pad = (PadSt *)padStates;
            if (pad[a->index].held & 0x40) {
                a->chrFlags &= 0xF;
                a->chrFlags |= 0x10;
            }
        }
        if (((PadSys *)optionData)->unlocks2 & 2) {
            pad = (PadSt *)padStates;
            if (pad[a->index].held & 0x20) {
                a->chrFlags &= 0xF;
                a->chrFlags |= 0x20;
            }
        }
        if (((PadSys *)optionData)->unlocks2 & 4) {
            pad = (PadSt *)padStates;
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

void opponentsInitSurvival(void *arg) {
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

void randShuffle();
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

extern u32 HSD_Rand();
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
    case 5: opponentsInitSurvival(arg0); break;
    case 6: opponentsInitTimeAttack(arg0); break;
    case 9: opponentsInitTeamBattle(arg0, arg1); break;
    case 0: case 1: case 3: case 4: case 7: case 8: case 10: case 11: case 12: case 13:
    default: opponentsInitOther(arg0); break;
    }
}

void opponentsSetCurrent(s32 arg0) {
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
    extern s32 opponentIsFinal(void);
    extern s32 fn_80024928(void);
    extern void opponentsInitSurvival(C800410A0 *, s32);
    extern void opponentsInitTeam(C800410A0 *, s32);
    extern s16 optionData[];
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

void cpuInitLevel(void) {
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

void cmdResetStates(s16 *p) {
    int i;
    for (i = 0; i < 6; i++) {
        p[0] = 0; p[1] = 0; p[2] = 0; p[3] = 0; p[4] = 0; p[5] = 0; p[6] = 0; p[7] = 0;
        p[8] = 0; p[9] = 0; p[10] = 0; p[11] = 0; p[12] = 0; p[13] = 0; p[14] = 0; p[15] = 0;
        p[16] = 0; p[17] = 0; p[18] = 0; p[19] = 0; p[20] = 0; p[21] = 0; p[22] = 0; p[23] = 0;
        p[24] = 0; p[25] = 0; p[26] = 0; p[27] = 0; p[28] = 0; p[29] = 0; p[30] = 0; p[31] = 0;
        p += 32;
    }
}

void chrClearSpAtk(u8 *a) {
    s16 *p = (s16 *)a;
    int i;
    *(s32 *)(a + 0x500) = 0;
    *(s16 *)(a + 0x504) = 0;
    *(s16 *)(a + 0x506) = 0;
    for (i = 0; i < 6; i++) {
        p[0x37c/2] = 0; p[0x37e/2] = 0; p[0x380/2] = 0; p[0x382/2] = 0;
        p[0x384/2] = 0; p[0x386/2] = 0; p[0x388/2] = 0; p[0x38a/2] = 0;
        p[0x38c/2] = 0; p[0x38e/2] = 0; p[0x390/2] = 0; p[0x392/2] = 0;
        p[0x394/2] = 0; p[0x396/2] = 0; p[0x398/2] = 0; p[0x39a/2] = 0;
        p[0x39c/2] = 0; p[0x39e/2] = 0; p[0x3a0/2] = 0; p[0x3a2/2] = 0;
        p[0x3a4/2] = 0; p[0x3a6/2] = 0; p[0x3a8/2] = 0; p[0x3aa/2] = 0;
        p[0x3ac/2] = 0; p[0x3ae/2] = 0; p[0x3b0/2] = 0; p[0x3b2/2] = 0;
        p[0x3b4/2] = 0; p[0x3b6/2] = 0; p[0x3b8/2] = 0; p[0x3ba/2] = 0;
        p += 32;
    }
}

void chrClearThrow(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x7D8) = 0;
    M2C_FIELD(arg0, s16 *, 0x7DC) = -1;
    M2C_FIELD(arg0, s16 *, 0x7DE) = 0;
    M2C_FIELD(arg0, s16 *, 0x7E4) = -1;
}

void chrClearJpAtk(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x7E8) = 0;
    M2C_FIELD(arg0, s16 *, 0x7EC) = -1;
    M2C_FIELD(arg0, s16 *, 0x7EE) = 0;
    M2C_FIELD(arg0, f32 *, 0x7F0) = 0.0f;
}

void cmdSetList(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0x4FC) = arg1;
}
