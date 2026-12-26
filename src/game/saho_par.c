/* 0x800C9390-0x800C9A70. Original file name, from an assert; boundaries from constant pools. */
#include "common.h"
#include "auto/text_80006680.h"
#include "auto/text_80007778.h"
#include "auto/text_8000A300.h"
#include "auto/text_80022F58.h"
#include "auto/text_8003CC08.h"
#include "game/eft_main.h"
#include "game/saho_par.h"
#include "sysdolphin/baselib/cobj.h"
#include "sysdolphin/baselib/displayfunc.h"
#include "sysdolphin/baselib/generator.h"
#include "sysdolphin/baselib/gobj.h"
#include "sysdolphin/baselib/gobjgxlink.h"
#include "sysdolphin/baselib/gobjobject.h"
#include "sysdolphin/baselib/gobjplink.h"
#include "sysdolphin/baselib/gobjuserdata.h"
#include "sysdolphin/baselib/jobj.h"
#include "sysdolphin/baselib/particle.h"
#include "sysdolphin/baselib/psappsrt.h"
#include "sysdolphin/baselib/psdisp.h"
#include "sysdolphin/baselib/psinterpret.h"
#include "sysdolphin/baselib/pslist.h"
#include "sysdolphin/baselib/state.h"
#include "dolphin/os.h"
#include "string.h"


typedef struct PoolEnt { s32 a; f32 *p; f32 x, y, z; } PoolEnt;
typedef struct ParVec { f32 x, y, z; } ParVec;
typedef struct FollowEnt { s32 time; f32 (*mtx)[4]; ParVec pos; } FollowEnt;
typedef struct Obj88 { u8 pad[0x10]; u8 *m10; } Obj88;
typedef struct Obj90 { u8 pad0[0x20]; u8 *m20; u8 pad24[6]; u16 m2A; u8 pad2C[0x14]; ParVec pos; u8 pad4C[0x3C]; Obj88 *m88; u8 pad8c[4]; PoolEnt *m90; } Obj90;
typedef struct BndA { u8 p0[0x30]; f32 f30; u8 p34[0x10]; f32 f44; } BndA;
typedef struct BndD { u8 p0[0x28]; f32 *f28; } BndD;
typedef struct BndC { u8 p0[0x20]; u8 *f20; u8 p24[0x64]; BndD *f88; u8 p8c[4]; f32 *f90; } BndC;
typedef struct { int pad; int state; } St588;
static s32 parActive;
static s32 *parTaskWork;

s32 parFollowInit(Obj90 *arg0);
s32 parFollowFree(Obj90 *arg0);
s32 parFollowSet(BndC *a, u8 idx, f32 val);
s32 parUseJoint(BndC *a);
s32 parBounceGround1(BndA *a);
s32 parBounceGround2(BndA *a);
s32 parFollow(Obj90 *arg0);
s32 parSplash(f32 *arg0);

static ParUserFuncs parFollowFuncs = {parFollowInit, parFollowFree, (s32 (*)()) parFollowSet};
static ParUserFuncs parUseJointFuncs = {parUseJoint, NULL, NULL};
ParUserFuncs *parUserFuncs[] = {&parFollowFuncs, &parUseJointFuncs};
static s32 (*parCallbackTable[4])() = {parBounceGround1, parBounceGround2, parFollow, parSplash};

/* not in the game, but its strings are; GUESS: name and code */
void parLoad(void *ptl, void *txg, void *ref) {
    if (ptl == NULL) {
        OSPanic("saho_par.c", 0, ".ptl\203t\203@\203C\203\213\202\252\212J\202\257\202\310\202\242\n");
    }
    if (txg == NULL) {
        OSPanic("saho_par.c", 0, ".txg\203t\203@\203C\203\213\202\252\212J\202\257\202\310\202\242\n");
    }
    if (ref == NULL) {
        OSPanic("saho_par.c", 0, ".ref\203t\203@\203C\203\213\202\252\212J\202\257\202\310\202\242\n");
    }
}

void parInit(s32 arg0, s32 arg1, s32 arg2) {
    M2C_UNK parTask();
    parActive = 1;
    psInit(arg0);
    psInitGenerators(arg1);
    psInitAppSRT(arg2, 0xA4);
    psSetCallbackTable((s32) parCallbackTable);
    HSD_JObjSetSPtclCallback(psStartGeneratorJObjDelayed);
    HSD_JObjSetDPtclCallback(psStartGeneratorJObj);
    jobjSetPtclTargetCallback(psSetTargetJObj);
    parTaskWork = taskCreate(0x10, parTask, 0x14);
    memset(parTaskWork, 0, 0x14);
    parTaskWork[0] = 1;
    parTaskWork[1] = 0;
}

void parDraw(HSD_GObj *gobj) {
    if (parActive != 0 && (gobj->gxlink_prios & 0x40000000ULL) != 0) {
        psDispParticles(0xFFFF, 0);
        psDispParticles(0xFFFF, 1);
        psDispParticles(0xFFFF, 2);
    }
}

void parExit(void) {
    parTaskFree((s32) parTaskWork);
    psKillAllParticles();
    psKillAllGenerators();
    psExit();
    psFreeGenerators();
    psFreeAppSRT();
}

void parKillRange(u32 lo, u32 hi) {
    extern void psKillParticle(); /* used differently here than in its header */
    void *next;
    void *n;
    s32 i;
    for (i = 0; i < 16; i++) {
        n = (void *) psParticleLists[i];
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
        if ((arg1 & 0x800) && sysWork.msg == 0x3E9) {
            parKillGame();
            return 1;
        }
        return 0;
    }
    switch (arg0->state) {
    case 0:
        arg0->state = 1;
    case 1:
        if (pauseState.active != 0) {
            return 0;
        }
        psRunParticles(0);
        psRunGenerators(0);
        break;
    case 0xF0:
    case 0xF1:
        parTaskFree((s32) arg0);
        break;
    }
    return 0;
}

void parKillGame(void) {
    extern void psKillParticle(); /* used differently here than in its header */
    void *next;
    void *nextGen;
    int i;
    void *n;
    void *gen;
    for (i = 0; i < 16; i++) {
        for (n = (void *) psParticleLists[i]; n != NULL; n = next) {
            next = *(void **)n;
            if (*((u8 *)n + 8) < 0x1C) {
                psKillParticle(n);
            }
        }
    }
    for (gen = psGenerators; gen != NULL; gen = nextGen) {
        nextGen = *(void **)gen;
        if (*((u8 *)gen + 0x18) < 0x1C) {
            psKillGenerator(gen);
        }
    }
}

void parTaskFree(s32 unused0) {
    if ((s32) parActive != 0) {
        taskDelete();
        parActive = 0;
    }
}

s32 parFollowInit(Obj90 *arg0) {
    void **pool = (void **) parFollowPool;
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
    s32 *e = (s32 *)arg0->m90;
    s32 **head;
    if (e != NULL) {
        head = (s32 **) parFollowPool;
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
    Chr *p = gameWork.chrs[0];
    f32 v;
    if (p == NULL) {
        v = 0.0f;
    } else {
        v = p->groundY;
    }
    if (a->f44 < v) {
        a->f44 = v;
        a->f30 = -a->f30;
    }
    return 0;
}

s32 parBounceGround2(BndA *a) {
    Chr *p = gameWork.chrs[1];
    f32 v;
    if (p == NULL) {
        v = 0.0f;
    } else {
        v = p->groundY;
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
            sysWork.msgTarget = 0;
            sysWork.msg = 0x17;
            sysWork.msgFloats[1] = 2.0f;
            sysWork.workVec[0].x = arg0[0x40 / 4];
            sysWork.workVec[0].y = arg0[0x44 / 4];
            sysWork.workVec[0].z = arg0[0x48 / 4];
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
