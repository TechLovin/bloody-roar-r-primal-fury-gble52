/* 0x800C9390-0x800C9C24. Original file name, from an assert; boundaries from constant pools. */
#include "common.h"

extern u32 HSD_Rand();
typedef struct PoolEnt { s32 a; f32 *p; f32 x, y, z; } PoolEnt;
typedef struct ParVec { f32 x, y, z; } ParVec;
typedef struct FollowEnt { s32 time; f32 (*mtx)[4]; ParVec pos; } FollowEnt;
typedef struct Obj88 { u8 pad[0x10]; u8 *m10; } Obj88;
typedef struct Obj90 { u8 pad0[0x20]; u8 *m20; u8 pad24[6]; u16 m2A; u8 pad2C[0x14]; ParVec pos; u8 pad4C[0x3C]; Obj88 *m88; u8 pad8c[4]; PoolEnt *m90; } Obj90;
typedef struct GSt { s32 pad0[4]; s32 f10; u8 pad14[0x40]; s32 f54; } GSt;
extern GSt lbl_801AAFF8;
extern f32 lbl_802013A8;
typedef struct BndA { u8 p0[0x30]; f32 f30; u8 p34[0x10]; f32 f44; } BndA;
typedef struct BndB { u8 p0[0x154]; f32 f154; } BndB;
typedef struct BndD { u8 p0[0x28]; f32 *f28; } BndD;
typedef struct BndC { u8 p0[0x20]; u8 *f20; u8 p24[0x64]; BndD *f88; u8 p8c[4]; f32 *f90; } BndC;
extern s32 GObj_Create(s32, s32, s32);
extern void gobjSetObj(s32, s32, s32);
extern char lbl_801A8760[];
extern int heapAlloc();
s32 *taskCreate(s32, void *, s32);
extern void parTaskFree(void);
void parKillGame(void);
typedef struct { int pad; int state; } St588;
extern u8 lbl_801A8D78[];
extern s16 lbl_801AA1F8[];
void *memset(void *, int, unsigned long);
void heapFree();
int heapAlloc();
s32 *taskCreate(s32 arg0, void *arg1, s32 arg2);
s32 taskSendList(s32 arg0, s32 arg1, s32 arg2);
void taskDelete();
extern void heapFree(void *, s32);
extern M2C_UNK GObj_InitUserData(void *, s32, void *, void *);
extern void *memset(void *, int, u32);
extern u32 HSD_Rand();
extern u32 HSD_Rand();
extern u8 lbl_8020000B;
extern void taskDelete();
extern s32 *taskCreate(s32, void *, s32);
void parInit(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 lbl_801FF828;
    extern s32 *lbl_801FF82C;
    extern char lbl_8019A860[];
    M2C_UNK psInit();
    M2C_UNK psInitGenerators(s32);
    M2C_UNK psInitAppSRT(s32, s32);
    M2C_UNK psSetCallbackTable(void *);
    M2C_UNK HSD_JObjSetSPtclCallback(void *);
    M2C_UNK HSD_JObjSetDPtclCallback(void *);
    M2C_UNK jobjSetPtclTargetCallback(void *);
    M2C_UNK psStartGeneratorJObjDelayed();
    M2C_UNK psStartGeneratorJObj();
    M2C_UNK psSetTargetJObj();
    M2C_UNK parTask();
    void *taskCreate(s32, void *, s32);
    void *memset(void *, s32, u32);
    lbl_801FF828 = 1;
    psInit();
    psInitGenerators(arg1);
    psInitAppSRT(arg2, 0xA4);
    psSetCallbackTable(lbl_8019A860);
    HSD_JObjSetSPtclCallback(psStartGeneratorJObjDelayed);
    HSD_JObjSetDPtclCallback(psStartGeneratorJObj);
    jobjSetPtclTargetCallback(psSetTargetJObj);
    lbl_801FF82C = taskCreate(0x10, parTask, 0x14);
    memset(lbl_801FF82C, 0, 0x14);
    lbl_801FF82C[0] = 1;
    lbl_801FF82C[1] = 0;
}

void parDraw(char *arg0) {
    extern s32 lbl_801FF828;
    extern void psDispParticles(int, int);
    if (lbl_801FF828 != 0 && (*(unsigned long long *)(arg0 + 0x20) & 0x40000000ULL) != 0) {
        psDispParticles(0xFFFF, 0);
        psDispParticles(0xFFFF, 1);
        psDispParticles(0xFFFF, 2);
    }
}

void parExit(void) {
    extern s32 lbl_801FF82C;
    M2C_UNK parTaskFree(s32);
    M2C_UNK psKillAllParticles();
    M2C_UNK psKillAllGenerators();
    M2C_UNK psExit();
    M2C_UNK psFreeGenerators();
    M2C_UNK psFreeAppSRT();
    parTaskFree(lbl_801FF82C);
    psKillAllParticles();
    psKillAllGenerators();
    psExit();
    psFreeGenerators();
    psFreeAppSRT();
}

extern void *lbl_801FCDC8[16];
void psKillParticle();
void parKillRange(u32 lo, u32 hi) {
    void *next;
    void *n;
    s32 i;
    for (i = 0; i < 16; i++) {
        n = lbl_801FCDC8[i];
        while (n != NULL) {
            u8 k = *(u8 *)((u8 *)n + 8);
            next = *(void **)n;
            if (k >= lo && k <= hi) {
                psKillParticle();
            }
            n = next;
        }
    }
}

s32 parTask(St588 *arg0, u32 arg1) {
    if (arg1 != 0) {
        if (arg1 & 1) {
            arg0->state = 0xF0;
            return 1;
        }
        if ((arg1 & 0x800) && *(s32 *)(lbl_801A8D78 + 0x58) == 0x3E9) {
            parKillGame();
            return 1;
        }
        return 0;
    }
    switch (arg0->state) {
    case 0:
        arg0->state = 1;
    case 1:
        if (lbl_801AA1F8[0] != 0) {
            return 0;
        }
        psRunParticles(0);
        psRunGenerators(0);
        break;
    case 0xF0:
    case 0xF1:
        parTaskFree();
        break;
    }
    return 0;
}

extern void *lbl_801FCDC8[];
extern void *lbl_8020007C;
extern void psKillParticle();
extern void psKillGenerator();
extern void parTaskFree(void);
void parKillGame(void) {
    void *next;
    void *nextGen;
    int i;
    void *n;
    void *gen;
    for (i = 0; i < 16; i++) {
        for (n = lbl_801FCDC8[i]; n != NULL; n = next) {
            next = *(void **)n;
            if (*((u8 *)n + 8) < 0x1C) {
                psKillParticle(n);
            }
        }
    }
    for (gen = lbl_8020007C; gen != NULL; gen = nextGen) {
        nextGen = *(void **)gen;
        if (*((u8 *)gen + 0x18) < 0x1C) {
            psKillGenerator(gen);
        }
    }
}

void parTaskFree(void) {
    M2C_UNK taskDelete();
    extern s32 lbl_801FF828;
    if ((s32) lbl_801FF828 != 0) {
        taskDelete();
        lbl_801FF828 = 0;
    }
}

s32 parFollowInit(Obj90 *arg0) {
    extern void **lbl_801FF838;
    void **pool = lbl_801FF838;
    void **head = (void **)*pool;
    PoolEnt *e;
    if (head == NULL) {
        e = NULL;
    } else {
        e = (PoolEnt *)(head + 1);
        *pool = *head;
    }
    if (e != NULL) {
        u8 *t;
        f32 *q;
        arg0->m90 = e;
        t = arg0->m20;
        t[0] = 0xE1;
        t[1] = 2;
        e->a = arg0->m2A;
        e->p = (f32 *)(arg0->m88->m10 + 0x44);
        q = e->p;
        e->x = q[3];
        e->y = q[7];
        e->z = q[11];
    }
    return 0;
}

static inline void fl_push(s32 **head, s32 *n) {
    *--n = (s32)*head;
    *head = n;
}

s32 parFollowFree(Obj90 *arg0) {
    extern s32 **lbl_801FF838;
    s32 *e = (s32 *)arg0->m90;
    s32 **head;
    if (e != NULL) {
        head = lbl_801FF838;
        fl_push(head, e);
        arg0->m90 = NULL;
    }
    return 0;
}

s32 parFollowSet(BndC *a, u8 idx, f32 val) {
    if (a->f90 != NULL) {
        *(f32 *)((u8 *)a->f90 + idx) = val;
    }
    return 0;
}

s32 parUseJoint(BndC *a) {
    u8 *q;
    a->f90 = a->f88->f28;
    q = a->f20;
    q[0] = 0xE1;
    q[1] = 4;
    return 0;
}

s32 parBounceGround1(BndA *a) {
    BndB *p = *(BndB **)((char *)&lbl_801AAFF8 + 0x668);
    f32 v;
    if (p == NULL) {
        v = 0.0f;
    } else {
        v = p->f154;
    }
    if (a->f44 < v) {
        a->f44 = v;
        a->f30 = -a->f30;
    }
    return 0;
}

extern f32 lbl_802013A8;
s32 parBounceGround2(BndA *a) {
    BndB *p = *(BndB **)((char *)&lbl_801AAFF8 + 0x66c);
    f32 v;
    if (p == NULL) {
        v = 0.0f;
    } else {
        v = p->f154;
    }
    if (a->f44 < v) {
        a->f44 = v;
        a->f30 = -a->f30;
    }
    return 0;
}

#define VEC_AT(v, i) (((f32 *)(v))[i])
#define VEC_COPY(dst, a) \
    (VEC_AT(dst, 0) = VEC_AT(a, 0), VEC_AT(dst, 1) = VEC_AT(a, 1), VEC_AT(dst, 2) = VEC_AT(a, 2))
#define VEC_ADD(dst, a, b) \
    (VEC_AT(dst, 0) = VEC_AT(a, 0) + VEC_AT(b, 0), \
     VEC_AT(dst, 1) = VEC_AT(a, 1) + VEC_AT(b, 1), \
     VEC_AT(dst, 2) = VEC_AT(a, 2) + VEC_AT(b, 2))
#define VEC_SUB(dst, a, b) \
    (VEC_AT(dst, 0) = VEC_AT(a, 0) - VEC_AT(b, 0), \
     VEC_AT(dst, 1) = VEC_AT(a, 1) - VEC_AT(b, 1), \
     VEC_AT(dst, 2) = VEC_AT(a, 2) - VEC_AT(b, 2))
#define VEC_SCALE(dst, a, s) \
    (VEC_AT(dst, 0) = VEC_AT(a, 0) * (s), \
     VEC_AT(dst, 1) = VEC_AT(a, 1) * (s), \
     VEC_AT(dst, 2) = VEC_AT(a, 2) * (s))

static inline void mtxGetPos(f32 (*mtx)[4], ParVec *pos) {
    VEC_AT(pos, 0) = mtx[0][3];
    VEC_AT(pos, 1) = mtx[1][3];
    VEC_AT(pos, 2) = mtx[2][3];
}

s32 parFollow(Obj90 *arg0) {
    FollowEnt *e = (FollowEnt *)arg0->m90;
    f32 t = (f32)arg0->m2A / (f32)e->time;
    ParVec cur;
    ParVec d;

    mtxGetPos(e->mtx, &cur);
    VEC_SUB(&d, &cur, &e->pos);
    VEC_SCALE(&d, &d, t);
    VEC_ADD(&arg0->pos, &arg0->pos, &d);
    VEC_COPY(&e->pos, &cur);
    return 0;
}

s32 parSplash(f32 *arg0) {
    u16 HSD_Rand();
    if (arg0[0x44 / 4] < arg0[0x90 / 4]) {
        if ((s32) (HSD_Rand() * 0x64) / 65536 < 0x28) {
            *(s32 *)(lbl_801A8D78 + 0x54) = 0;
            *(s32 *)(lbl_801A8D78 + 0x58) = 0x17;
            *(f32 *)(lbl_801A8D78 + 0x464) = 2.0f;
            *(f32 *)(lbl_801A8D78 + 0xF60) = arg0[0x40 / 4];
            *(f32 *)(lbl_801A8D78 + 0xF64) = arg0[0x44 / 4];
            *(f32 *)(lbl_801A8D78 + 0xF68) = arg0[0x48 / 4];
            taskSendList(0x10, 0x800, 1);
        }
        return -1;
    }
    return 0;
}

void fn_800C9A68(void) {

}

void fn_800C9A6C(void) {

}

void fxInit(void) {
    M2C_UNK parInit(M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK fxCamCreate();
    M2C_UNK fxPoolInit();
    fxPoolInit();
    parInit(0x4B0, 0x78, 0x78);
    fxCamCreate();
}

void fxExit(void) {
    M2C_UNK parExit();
    M2C_UNK fxPoolFree();
    extern void *lbl_801FF830;
    HSD_GObjFree(M2C_FIELD(lbl_801FF830, s32 *, 4));
    parExit();
    fxPoolFree();
}

void fxCamCreate(void) {
    extern char lbl_8019A8F0[];
    extern char lbl_801A8760[];
    extern s32 *lbl_801FF830;
    extern u8 lbl_8020000B;
    s32 *a;
    s32 *b;
    s32 n;
    void *GObj_Create(s32, s32, s32);
    s32 HSD_CObjLoadDesc(void *);
    M2C_UNK gobjSetObj(void *, u8, s32);
    M2C_UNK GObj_SetupGXLinkMax(void *, void *, s32);
    M2C_UNK fxCamGXProc();
    M2C_UNK fxCamFree();
    void *heapAlloc(void *, s32);
    M2C_UNK GObj_InitUserData(void *, s32, void *, void *);
    void *memset(void *, s32, u32);
    a = GObj_Create(0xA06E, 0xA, 0);
    n = HSD_CObjLoadDesc(lbl_8019A8F0);
    gobjSetObj(a, lbl_8020000B, n);
    GObj_SetupGXLinkMax(a, fxCamGXProc, 0xE);
    a[9] = 0;
    a[8] = 0x1000;
    b = heapAlloc(lbl_801A8760, 8);
    memset(b, 0, 8);
    b[1] = (s32)a;
    GObj_InitUserData(a, 0x14, fxCamFree, b);
    lbl_801FF830 = b;
}

void fxCamGXProc(void *arg0) {
    M2C_UNK HSD_StateInvalidate(M2C_UNK);
    s32 HSD_CObjSetCurrent(s32);
    M2C_UNK HSD_CObjEndCurrent();
    M2C_UNK gobjRunGXLinks(void *, M2C_UNK);
    s32 temp_r31;
    s32 pad[2];

    temp_r31 = M2C_FIELD(arg0, s32 *, 0x28);
    HSD_StateInvalidate(-1);
    if (HSD_CObjSetCurrent(temp_r31) != 0) {
        gobjRunGXLinks(arg0, 7);
        HSD_CObjEndCurrent();
    }
}

void fxCamFree(s32 arg0) {
    extern char lbl_801A8760[];
    void heapFree(void *, s32);
    heapFree(lbl_801A8760, arg0);
}
