/* 0x8003DD68-0x800415EC. Original file name unknown; boundaries from constant pools. */
#include "common.h"

typedef struct E800410A0 { s16 w[6]; } E800410A0;
typedef struct C800410A0 { u8 pad0[0x10]; s16 f10; u8 pad1[0x22]; s16 idx; u8 pad2[0x18]; s32 f50; u8 pad3[0x58]; E800410A0 e[1]; } C800410A0;
extern u32 HSD_Rand();

#define FN_CP(d, s, n) do { u32 _n = (n); void *_s = (s); memcpy((d), _s, _n); } while (0)

typedef struct FnSub30 { char pad0[0x18]; void *unk18; } FnSub30;
typedef struct FnObj {
    char pad0[0x20]; u32 form; char pad24[0xC]; FnSub30 *script;
    char pad34[0x48 - 0x34]; void *model0;
    char pad4C[4]; void *formData0;
    char pad54[0x78 - 0x54]; void *model1;
    char pad7C[4]; void *formData1;
    char pad84[0xD8 - 0x84]; void *model3;
    char padDC[4]; void *formData3;
    char padE4[0x108 - 0xE4]; void *model;
    char pad10C[0x148 - 0x10C]; void *unk148;
    void *hitSetB; void *bodySet;
} FnObj;
typedef struct FnSub2C { char pad0[0xC]; FnSub30 *unkC; char pad10[0x38 - 0x10]; s32 unk38; void *unk3C; s32 unk40; void *unk44; void *unk48; void *unk4C; } FnSub2C;
typedef struct FnA { char pad0[0x668]; FnObj *unk668; FnObj *unk66C; } FnA;
typedef struct FnEnt { char pad0[4]; s16 unk4; s16 unk6; void *unk8; u32 unkC; void *unk10; void *unk14; void *unk18; u32 unk1C; u32 unk20; u32 unk24; void *unk28; void *unk2C; void *unk30; u32 unk34; u32 unk38; u32 unk3C; void *unk40; char pad44[8]; u32 unk4C; char pad50[8]; void *unk58; u32 unk5C; void *unk60; void *unk64; void *unk68; u32 unk6C; u32 unk70; u32 unk74; void *unk78; void *unk7C; void *unk80; u32 unk84; u32 unk88; u32 unk8C; void *unk90; char pad94[8]; u32 unk9C; char padA0[8]; void *unkA8; u32 unkAC; void *unkB0; void *unkB4; u32 unkB8; u32 unkBC; void *unkC0; void *unkC4; u32 unkC8; u32 unkCC; } FnEnt;
typedef struct FnC { char pad0[0x30]; struct { char pad[0x10]; s32 unk10; } *unk30; } FnC;
typedef struct FnD { char pad0[0x440]; struct { char pad[0x2C]; FnSub2C *unk2C; } *unk440; } FnD;
extern void *memcpy(void *, const void *, unsigned long);
typedef struct S8003F018Sub { u8 pad0[0x18]; void *f18; } S8003F018Sub;
typedef struct S8003F018Src {
    u8 pad0[0x30]; S8003F018Sub *script; u8 pad34[0x14]; void *model0; u8 pad4c[4]; void *formData0;
    u8 pad54[0x24]; void *model1; u8 pad7c[4]; void *formData1; u8 pad84[0x54]; void *model3; u8 padDC[4]; void *formData3;
    u8 pade4[0x64]; void *f148;
} S8003F018Src;
typedef struct S8003F018Dst {
    u32 f0; s16 f4; s16 f6; void *f8; u32 fc; void *f10; void *f14; void *f18; u32 f1c; u32 f20; u32 f24;
    void *f28; void *f2c; void *f30; u32 f34; u32 f38; u32 f3c; void *f40; u8 pad44[8]; u32 f4c;
    u8 pad50[8]; void *f58; u32 f5c; void *f60; void *f64; void *f68; u32 f6c; u32 f70; u32 f74;
    void *f78; void *f7c; void *f80; u32 f84; u32 f88; u32 f8c; void *f90; u8 pad94[8]; u32 f9c;
    u8 padA0[8]; void *fa8; u32 fac; void *fb0; void *fb4; u32 fb8; u32 fbc; void *fc0; void *fc4; u32 fc8; u32 fcc;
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
typedef struct { u8 pad0[0x10]; void *p10; void *p14; void *p18; void *p1C; void *p20; void *p24; u8 pad1[0x84]; f32 fAC; } FnObjB;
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
    u32 f148;
} S8003E6FCSrc;
typedef struct PadSt { u8 pad0[0x24]; u32 held; u8 pad28[0x18]; } PadSt;
typedef struct PlEnt { u32 flags; s16 stage; s16 chr; s16 f8; s16 fA; } PlEnt;
typedef struct PlSt { u8 pad0[4]; s16 index; u8 pad6[4]; s16 chr; u8 padC[0x10]; u32 chrFlags; u8 pad20[0x8C]; PlEnt ent[16]; s32 f16C; } PlSt;
typedef struct GMode { u8 pad0[0x10]; s32 mode; u8 pad14[0x2C]; s32 opponentCount; u8 pad44[0x18]; s32 f5C; u8 pad60[0x14]; s32 f74[16]; u8 padB4[0x5D8]; s32 debugOn; } GMode;
typedef struct StageTbl { s16 a[8]; s16 b[8]; s16 c[12]; s16 d[14]; s16 e[16]; s16 f[12]; s16 g[12]; s16 h[12]; s16 i[12]; } StageTbl;
typedef struct PadSys { u8 pad0[0x28]; u32 f28; } PadSys;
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
    s32 unk0;
    s32 unk4;
    s32 unk8[3];
    s32 unk14[3];
    s32 unk20[3];
    s32 unk2C[3];
    s32 unk38;
    s32 unk3C;
    s32 unk40;
    s32 unk44[3];
} E3E358Sub; /* size 0x50 */

typedef struct {
    s32 unk0;
    s16 unk4;
    s16 unk6;
    E3E358Sub unk8[2];
    s32 unkA8;
    s32 unkAC;
    s32 unkB0;
    s32 unkB4;
    s32 unkB8;
    s32 unkBC;
    s32 unkC0;
    s32 unkC4;
    s32 unkC8;
    s32 unkCC;
} E3E358Entry; /* size 0xD0 */

typedef struct {
    s32 unk0[8];
    s32 unk20;
    s32 unk24[3];
    s32 *unk30;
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
    replayData.ctrl.unk30 = arg0;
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
            entry->unk4 = -1;
            entry->unkA8 = 0;
            entry->unkB0 = 0;
            entry->unkB4 = 0;
            entry->unkC0 = 0;
            entry->unkC4 = 0;
            for (j = 0; j < 2; j++) {
                entry->unk8[j].unk0 = 0;
                entry->unk8[j].unk38 = 0;
                entry->unk8[j].unk3C = 0;
                entry->unk8[j].unk40 = 0;
                entry->unk8[j].unk8[0] = 0;
                entry->unk8[j].unk20[0] = 0;
                entry->unk8[j].unk8[1] = 0;
                entry->unk8[j].unk20[1] = 0;
                entry->unk8[j].unk8[2] = 0;
                entry->unk8[j].unk20[2] = 0;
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
        if ((u32)entry->unkA8 != 0) heapFree(mainHeap, entry->unkA8);
        if ((u32)entry->unkB0 != 0) heapFree(mainHeap, entry->unkB0);
        if ((u32)entry->unkB4 != 0) heapFree(mainHeap, entry->unkB4);
        if ((u32)entry->unkC0 != 0) heapFree(mainHeap, entry->unkC0);
        if ((u32)entry->unkC4 != 0) heapFree(mainHeap, entry->unkC4);
        for (j = 0; j < 2; j++) {
            if ((u32)entry->unk8[j].unk0 != 0) heapFree(mainHeap, entry->unk8[j].unk0);
            if ((u32)entry->unk8[j].unk38 != 0) heapFree(mainHeap, entry->unk8[j].unk38);
            if ((u32)entry->unk8[j].unk3C != 0) heapFree(mainHeap, entry->unk8[j].unk3C);
            if ((u32)entry->unk8[j].unk40 != 0) heapFree(mainHeap, entry->unk8[j].unk40);
            for (k = 0; k < 3; k++) {
                if ((u32)entry->unk8[j].unk8[k] != 0) heapFree(mainHeap, entry->unk8[j].unk8[k]);
                if ((u32)entry->unk8[j].unk20[k] != 0) heapFree(mainHeap, entry->unk8[j].unk20[k]);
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
    CPR(e[19], (void *)p0->f148, (void *)e[16]);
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
    CPR(e[39], (void *)p1->f148, (void *)e[36]);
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
        if (c->p10 != NULL) {
            if (*(u32 *)c->p10 & 0x40) modelReqAnimAt(c->p10, c->fAC);
            modelUpdateAll(c->p10);
        }
        if (c->p14 != NULL) modelUpdateAll(c->p14);
        if (c->p18 != NULL) modelUpdateAll(c->p18);
        if (c->p1C != NULL) modelUpdateAll(c->p1C);
        if (c->p20 != NULL) modelUpdateAll(c->p20);
        if (c->p24 != NULL) modelUpdateAll(c->p24);
    }
    seSetModelSounds(0);
}

s32 replayLoadState(s32 idx, s32 unused) {
    extern FnEnt replayData[];
    FnEnt *e = &replayData[idx];
    FnEnt *tbl = replayData;
    FnObj *b = ((FnA *)&gameWork)->unk66C;
    FnObj *a = ((FnA *)&gameWork)->unk668;
    FnSub2C *c = ((FnD *)replayData)->unk440->unk2C;
    FnC *p = (FnC *)((char *)replayData + 0x410);

    if (a->hitSetB) colSetEnable((s32)a->hitSetB, 0);
    if (a->bodySet) colSetEnable((s32)a->bodySet, 0);
    CPR(e->unkC, e->unk8, a->script->unk18);
    if ((a->form & 0xF) == 0) {
        CPR(e->unk1C, e->unk10, a->model0);
        CPR(e->unk34, e->unk28, a->formData0);
        CPR(e->unk20, tbl[3].unk14, a->model1);
        CPR(e->unk38, tbl[3].unk2C, a->formData1);
        if (a->model3 && a->model0 != a->model3) {
            CPR(e->unk24, tbl[3].unk18, a->model3);
            CPR(e->unk3C, tbl[3].unk30, a->formData3);
        }
    } else if (a->model == a->model0) {
        CPR(e->unk1C, e->unk10, a->model0);
        CPR(e->unk34, e->unk28, a->formData0);
        CPR(e->unk20, tbl[3].unk14, a->model1);
        CPR(e->unk38, tbl[3].unk2C, a->formData1);
    } else if (a->model == a->model1) {
        CPR(e->unk1C, tbl[3].unk10, a->model0);
        CPR(e->unk34, tbl[3].unk28, a->formData0);
        CPR(e->unk20, e->unk14, a->model1);
        CPR(e->unk38, e->unk2C, a->formData1);
        if (a->model3 && a->model0 != a->model3) {
            CPR(e->unk24, tbl[3].unk18, a->model3);
            CPR(e->unk3C, tbl[3].unk30, a->formData3);
        }
    } else {
        CPR(e->unk1C, tbl[3].unk10, a->model0);
        CPR(e->unk34, tbl[3].unk28, a->formData0);
        CPR(e->unk20, tbl[3].unk14, a->model1);
        CPR(e->unk38, tbl[3].unk2C, a->formData1);
        CPR(e->unk24, e->unk18, a->model3);
        CPR(e->unk3C, e->unk30, a->formData3);
    }
    CPR(e->unk4C, e->unk40, a->unk148);
    if (a->hitSetB) colSetEnable((s32)a->hitSetB, 1);
    if (a->bodySet) colSetEnable((s32)a->bodySet, 1);
    if (b->hitSetB) colSetEnable((s32)b->hitSetB, 0);
    if (b->bodySet) colSetEnable((s32)b->bodySet, 0);
    CPR(e->unk5C, e->unk58, b->script->unk18);
    if ((b->form & 0xF) == 0) {
        CPR(e->unk6C, e->unk60, b->model0);
        CPR(e->unk84, e->unk78, b->formData0);
        CPR(e->unk70, tbl[3].unk64, b->model1);
        CPR(e->unk88, tbl[3].unk7C, b->formData1);
        if (b->model3 && b->model0 != b->model3) {
            CPR(e->unk74, tbl[3].unk68, b->model3);
            CPR(e->unk8C, tbl[3].unk80, b->formData3);
        }
    } else if (b->model == b->model0) {
        CPR(e->unk6C, e->unk60, b->model0);
        CPR(e->unk84, e->unk78, b->formData0);
        CPR(e->unk70, tbl[3].unk64, b->model1);
        CPR(e->unk88, tbl[3].unk7C, b->formData1);
    } else if (b->model == b->model1) {
        CPR(e->unk6C, tbl[3].unk60, b->model0);
        CPR(e->unk84, tbl[3].unk78, b->formData0);
        CPR(e->unk70, e->unk64, b->model1);
        CPR(e->unk88, e->unk7C, b->formData1);
        if (b->model3 && b->model0 != b->model3) {
            CPR(e->unk74, tbl[3].unk68, b->model3);
            CPR(e->unk8C, tbl[3].unk80, b->formData3);
        }
    } else {
        CPR(e->unk6C, tbl[3].unk60, b->model0);
        CPR(e->unk84, tbl[3].unk78, b->formData0);
        CPR(e->unk70, tbl[3].unk64, b->model1);
        CPR(e->unk88, tbl[3].unk7C, b->formData1);
        CPR(e->unk74, e->unk68, b->model3);
        CPR(e->unk8C, e->unk80, b->formData3);
    }
    CPR(e->unk9C, e->unk90, b->unk148);
    if (b->hitSetB) colSetEnable((s32)b->hitSetB, 1);
    if (b->bodySet) colSetEnable((s32)b->bodySet, 1);
    if (c) {
        CPR(e->unkAC, e->unkA8, c->unkC->unk18);
        CPR(e->unkB8, e->unkB0, c->unk3C);
        CPR(e->unkBC, e->unkB4, c->unk44);
        CPR(e->unkC8, e->unkC0, c->unk48);
        CPR(e->unkCC, e->unkC4, c->unk4C);
    }
    replayUpdateModels((void *)a, (void *)b, (void *)c);
    p->unk30->unk10 = e->unk6;
    return e->unk4;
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
    e->f4 = a;
    e->f6 = *(s32 *)(RP(replayCtrl, 0x30) + 0x10);
    CPR(e->fc, p0->script->f18, e->f8);
    CPR(e->f1c, p0->model0, e->f10);
    CPR(e->f20, p0->model1, e->f14);
    if (p0->model3 != 0 && p0->model3 != p0->model0) {
        CPR(e->f24, p0->model3, e->f18);
    }
    CPR(e->f34, p0->formData0, e->f28);
    CPR(e->f38, p0->formData1, e->f2c);
    if (p0->formData3 != 0 && p0->formData3 != p0->formData0) {
        CPR(e->f3c, p0->formData3, e->f30);
    }
    CPR(e->f4c, p0->f148, e->f40);
    CPR(e->f5c, p1->script->f18, e->f58);
    CPR(e->f6c, p1->model0, e->f60);
    CPR(e->f70, p1->model1, e->f64);
    if (p1->model3 != 0 && p1->model3 != p1->model0) {
        CPR(e->f74, p1->model3, e->f68);
    }
    CPR(e->f84, p1->formData0, e->f78);
    CPR(e->f88, p1->formData1, e->f7c);
    if (p1->formData3 != 0 && p1->formData3 != p1->formData0) {
        CPR(e->f8c, p1->formData3, e->f80);
    }
    CPR(e->f9c, p1->f148, e->f90);
    if (q != 0) {
        CPR(e->fac, RP(RP(q, 0xc), 0x18), e->fa8);
        CPR(e->fb8, RP(q, 0x3c), e->fb0);
        CPR(e->fbc, RP(q, 0x44), e->fb4);
        CPR(e->fc8, RP(q, 0x48), e->fc0);
        CPR(e->fcc, RP(q, 0x4c), e->fc4);
    }
}

s32 replayLoadAll(s32 arg0, s32 arg1) {
    extern s32 replayData[];
    FnEnt *e = (FnEnt *)((char *)replayData + arg0 * 0xD0);
    FnObj *b = ((FnA *)&gameWork)->unk66C;
    FnObj *a = ((FnA *)&gameWork)->unk668;
    FnSub2C *c = ((FnD *)replayData)->unk440->unk2C;
    FnC *p = (FnC *)((char *)replayData + 0x410);
    if (a->hitSetB) colSetEnable((s32)a->hitSetB, 0);
    if (a->bodySet) colSetEnable((s32)a->bodySet, 0);
    FN_CP(a->script->unk18, e->unk8, e->unkC);
    FN_CP(a->model0, e->unk10, e->unk1C);
    FN_CP(a->model1, e->unk14, e->unk20);
    if (a->model3 && a->model3 != a->model0) FN_CP(a->model3, e->unk18, e->unk24);
    FN_CP(a->formData0, e->unk28, e->unk34);
    FN_CP(a->formData1, e->unk2C, e->unk38);
    if (a->formData3 && a->formData3 != a->formData0) FN_CP(a->formData3, e->unk30, e->unk3C);
    FN_CP(a->unk148, e->unk40, e->unk4C);
    if (a->hitSetB) colSetEnable((s32)a->hitSetB, 1);
    if (a->bodySet) colSetEnable((s32)a->bodySet, 1);
    if (b->hitSetB) colSetEnable((s32)b->hitSetB, 0);
    if (b->bodySet) colSetEnable((s32)b->bodySet, 0);
    FN_CP(b->script->unk18, e->unk58, e->unk5C);
    FN_CP(b->model0, e->unk60, e->unk6C);
    FN_CP(b->model1, e->unk64, e->unk70);
    if (b->model3 && b->model3 != b->model0) FN_CP(b->model3, e->unk68, e->unk74);
    FN_CP(b->formData0, e->unk78, e->unk84);
    FN_CP(b->formData1, e->unk7C, e->unk88);
    if (b->formData3 && b->formData3 != b->formData0) FN_CP(b->formData3, e->unk80, e->unk8C);
    FN_CP(b->unk148, e->unk90, e->unk9C);
    if (b->hitSetB) colSetEnable((s32)b->hitSetB, 1);
    if (b->bodySet) colSetEnable((s32)b->bodySet, 1);
    if (c) {
        FN_CP(c->unkC->unk18, e->unkA8, e->unkAC);
        FN_CP(c->unk3C, e->unkB0, e->unkB8);
        FN_CP(c->unk44, e->unkB4, e->unkBC);
        FN_CP(c->unk48, e->unkC0, e->unkC8);
        FN_CP(c->unk4C, e->unkC4, e->unkCC);
    }
    replayUpdateModels((void *)a, (void *)b, (void *)c);
    p->unk30->unk10 = e->unk6;
    return e->unk4;
}

s32 replayAlloc(void) {
    extern FnEnt replayData[];
    extern u8 replayCtrl[];
    FnEnt *tbl = replayData;
    FnEnt *e;
    s32 i;
    u8 *p = *(u8 **)(replayCtrl + 0x30);
    FnObj *a = ((FnA *)&gameWork)->unk668;
    FnObj *b = ((FnA *)&gameWork)->unk66C;
    FnSub2C *c = *(FnSub2C **)(p + 0x2C);

    for (i = 0; i < 5; i++) {
        e = &tbl[i];
        e->unk4 = -1;
        if (e->unk8 == NULL) {
            e->unkC = heapGetBlockSize(mainHeap, (s32)a->script->unk18);
            e->unk8 = heapAllocEnd(mainHeap, e->unkC);
        }
        if (e->unk10 == NULL) {
            e->unk1C = heapGetBlockSize(mainHeap, (s32)a->model0);
            e->unk10 = heapAllocEnd(mainHeap, e->unk1C);
        }
        if (e->unk14 == NULL) {
            e->unk20 = heapGetBlockSize(mainHeap, (s32)a->model1);
            e->unk14 = heapAllocEnd(mainHeap, e->unk20);
        }
        if (e->unk18 == NULL && a->model3 != NULL && a->model3 != a->model0) {
            e->unk24 = heapGetBlockSize(mainHeap, (s32)a->model3);
            e->unk18 = heapAllocEnd(mainHeap, e->unk24);
        }
        if (e->unk28 == NULL) {
            e->unk34 = heapGetBlockSize(mainHeap, (s32)a->formData0);
            e->unk28 = heapAllocEnd(mainHeap, e->unk34);
        }
        if (e->unk2C == NULL) {
            e->unk38 = heapGetBlockSize(mainHeap, (s32)a->formData1);
            e->unk2C = heapAllocEnd(mainHeap, e->unk38);
        }
        if (e->unk30 == NULL && a->formData3 != NULL && a->formData3 != a->formData0) {
            e->unk3C = heapGetBlockSize(mainHeap, (s32)a->formData3);
            e->unk30 = heapAllocEnd(mainHeap, e->unk3C);
        }
        if (e->unk40 == NULL) {
            e->unk4C = heapGetBlockSize(mainHeap, (s32)a->unk148);
            e->unk40 = heapAllocEnd(mainHeap, e->unk4C);
        }
        if (e->unk58 == NULL) {
            e->unk5C = heapGetBlockSize(mainHeap, (s32)b->script->unk18);
            e->unk58 = heapAllocEnd(mainHeap, e->unk5C);
        }
        if (e->unk60 == NULL) {
            e->unk6C = heapGetBlockSize(mainHeap, (s32)b->model0);
            e->unk60 = heapAllocEnd(mainHeap, e->unk6C);
        }
        if (e->unk64 == NULL) {
            e->unk70 = heapGetBlockSize(mainHeap, (s32)b->model1);
            e->unk64 = heapAllocEnd(mainHeap, e->unk70);
        }
        if (e->unk68 == NULL && b->model3 != NULL && b->model3 != b->model0) {
            e->unk74 = heapGetBlockSize(mainHeap, (s32)b->model3);
            e->unk68 = heapAllocEnd(mainHeap, e->unk74);
        }
        if (e->unk78 == NULL) {
            e->unk84 = heapGetBlockSize(mainHeap, (s32)b->formData0);
            e->unk78 = heapAllocEnd(mainHeap, e->unk84);
        }
        if (e->unk7C == NULL) {
            e->unk88 = heapGetBlockSize(mainHeap, (s32)b->formData1);
            e->unk7C = heapAllocEnd(mainHeap, e->unk88);
        }
        if (e->unk80 == NULL && b->formData3 != NULL && b->formData3 != b->formData0) {
            e->unk8C = heapGetBlockSize(mainHeap, (s32)b->formData3);
            e->unk80 = heapAllocEnd(mainHeap, e->unk8C);
        }
        if (e->unk90 == NULL) {
            e->unk9C = heapGetBlockSize(mainHeap, (s32)b->unk148);
            e->unk90 = heapAllocEnd(mainHeap, e->unk9C);
        }
        if (c != NULL) {
            if (e->unkA8 == NULL) {
                e->unkAC = heapGetBlockSize(mainHeap, (s32)c->unkC->unk18);
                e->unkA8 = heapAllocEnd(mainHeap, e->unkAC);
            }
            if (e->unkB0 == NULL) {
                e->unkB8 = c->unk38 * 0x10;
                e->unkB0 = heapAllocEnd(mainHeap, e->unkB8);
            }
            if (e->unkB4 == NULL) {
                e->unkBC = c->unk40 * 0x34;
                e->unkB4 = heapAllocEnd(mainHeap, e->unkBC);
            }
            if (e->unkC0 == NULL) {
                e->unkC8 = heapGetBlockSize(mainHeap, (s32)c->unk48);
                e->unkC0 = heapAllocEnd(mainHeap, e->unkC8);
            }
            if (e->unkC4 == NULL) {
                e->unkCC = heapGetBlockSize(mainHeap, (s32)c->unk4C);
                e->unkC4 = heapAllocEnd(mainHeap, e->unkCC);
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
            if (entry->unk4 >= 0) {
                break;
            }
            entry--;
            idx--;
        }
        ctrl->unk0[3] = replayLoadState(idx, 0) + 1;
        ctrl->unk30[4]--;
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
        if (((PadSys *)optionData)->f28 & 1) {
            pad = (PadSt *)padStates;
            if (pad[a->index].held & 0x40) {
                a->chrFlags &= 0xF;
                a->chrFlags |= 0x10;
            }
        }
        if (((PadSys *)optionData)->f28 & 2) {
            pad = (PadSt *)padStates;
            if (pad[a->index].held & 0x20) {
                a->chrFlags &= 0xF;
                a->chrFlags |= 0x20;
            }
        }
        if (((PadSys *)optionData)->f28 & 4) {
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
