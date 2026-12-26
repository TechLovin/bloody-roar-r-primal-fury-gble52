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


/* what a particle needs to follow its generator's joint, from parFollowPool */
typedef struct ParFollow {
    /* 0x00 */ s32 life; /* the particle's life at the start */
    /* 0x04 */ f32 (*mtx)[4];
    /* 0x08 */ Vec pos;
} ParFollow; /* size 0x14 */
/* only state is used */
typedef struct ParTask {
    /* 0x00 */ int unk0;
    /* 0x04 */ int state;
    /* 0x08 */ int unk8[3];
} ParTask; /* size 0x14 */
static s32 parActive;
static s32 *parTaskWork;

s32 parFollowInit(HSD_Particle *pp);
s32 parFollowFree(HSD_Particle *pp);
s32 parFollowSet(HSD_Particle *pp, u8 idx, f32 val);
s32 parSetFloor(HSD_Particle *pp);
s32 parBounceGround1(HSD_Particle *pp);
s32 parBounceGround2(HSD_Particle *pp);
s32 parFollow(HSD_Particle *pp);
s32 parSplash(HSD_Particle *pp);

static HSD_psUserFunc parFollowFuncs = {parFollowInit, parFollowFree, parFollowSet};
static HSD_psUserFunc parFloorFuncs = {parSetFloor, NULL, NULL};
HSD_psUserFunc *parUserFuncs[] = {&parFollowFuncs, &parFloorFuncs};
static s32 (*parCallbackTable[4])(HSD_Particle *) = {parBounceGround1, parBounceGround2, parFollow, parSplash};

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

void parInit(s32 numParticles, s32 numGenerators, s32 num) {
    s32 parTask(); /* keeps it from being inlined */
    parActive = 1;
    psInit(numParticles);
    psInitGenerators(numGenerators);
    psInitAppSRT(num, sizeof(HSD_psAppSRT));
    psSetCallbackTable(parCallbackTable);
    HSD_JObjSetSPtclCallback(psStartGeneratorJObjDelayed);
    HSD_JObjSetDPtclCallback(psStartGeneratorJObj);
    jobjSetPtclTargetCallback(psSetTargetJObj);
    parTaskWork = taskCreate(0x10, parTask, sizeof(ParTask));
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
    parTaskFree(parTaskWork);
    psKillAllParticles();
    psKillAllGenerators();
    psExit();
    psFreeGenerators();
    psFreeAppSRT();
}

void parKillRange(u32 lo, u32 hi) {
    HSD_Particle *next;
    HSD_Particle *n;
    s32 i;
    for (i = 0; i < 16; i++) {
        n = psParticleLists[i];
        while (n != NULL) {
            u8 bank = n->bank;
            next = n->next;
            if (bank >= lo && bank <= hi) {
                psKillParticle(n);
            }
            n = next;
        }
    }
}

s32 parTask(ParTask *task, u32 msg) {
    if (msg != 0) {
        if (msg & 1) {
            task->state = 0xF0;
            return 1;
        }
        if ((msg & 0x800) && sysWork.msg == 0x3E9) {
            parKillGame();
            return 1;
        }
        return 0;
    }
    switch (task->state) {
    case 0:
        task->state = 1;
    case 1:
        if (pauseState.active != 0) {
            return 0;
        }
        psRunParticles(0);
        psRunGenerators(0);
        break;
    case 0xF0:
    case 0xF1:
        parTaskFree(task);
        break;
    }
    return 0;
}

void parKillGame(void) {
    HSD_Particle *next;
    HSD_Generator *nextGen;
    int i;
    HSD_Particle *n;
    HSD_Generator *gen;
    for (i = 0; i < 16; i++) {
        for (n = psParticleLists[i]; n != NULL; n = next) {
            next = n->next;
            if (n->bank < 0x1C) {
                psKillParticle(n);
            }
        }
    }
    for (gen = psGenerators; gen != NULL; gen = nextGen) {
        nextGen = gen->next;
        if (gen->bank < 0x1C) {
            psKillGenerator(gen);
        }
    }
}

void parTaskFree(void *data) {
    if ((s32) parActive != 0) {
        taskDelete(data);
        parActive = 0;
    }
}

s32 parFollowInit(HSD_Particle *pp) {
    void **pool = (void **) parFollowPool;
    void **head = (void **)*pool;
    ParFollow *follow;
    if (head == NULL) {
        follow = NULL;
    } else {
        follow = (ParFollow *) (head + 1);
        *pool = *head;
    }
    if (follow != NULL) {
        u8 *cmd;
        f32 (*mtx)[4];
        pp->userdata = follow;
        cmd = pp->cmdList;
        cmd[0] = 0xE1;
        cmd[1] = 2;
        follow->life = pp->life;
        follow->mtx = pp->gen->jobj->mtx;
        mtx = follow->mtx;
        follow->pos.x = mtx[0][3];
        follow->pos.y = mtx[1][3];
        follow->pos.z = mtx[2][3];
    }
    return 0;
}

static inline void fl_push(s32 **head, s32 *n) {
    *--n = (s32)*head;
    *head = n;
}

s32 parFollowFree(HSD_Particle *pp) {
    s32 *follow = pp->userdata;
    s32 **head;
    if (follow != NULL) {
        head = (s32 **) parFollowPool;
        fl_push(head, follow);
        pp->userdata = NULL;
    }
    return 0;
}

s32 parFollowSet(HSD_Particle *pp, u8 offset, f32 value) {
    if (pp->userdata != NULL) {
        *(f32 *) ((u8 *) pp->userdata + offset) = value;
    }
    return 0;
}

/* The generator's height is the floor for parSplash; userdata holds it itself, not a pointer. */
s32 parSetFloor(HSD_Particle *pp) {
    u8 *cmd;
    *(u32 *) &pp->userdata = *(u32 *) &pp->gen->pos.y;
    cmd = pp->cmdList;
    cmd[0] = 0xE1;
    cmd[1] = 4;
    return 0;
}

s32 parBounceGround1(HSD_Particle *pp) {
    Chr *p = gameWork.chrs[0];
    f32 v;
    if (p == NULL) {
        v = 0.0f;
    } else {
        v = p->groundY;
    }
    if (pp->pos.y < v) {
        pp->pos.y = v;
        pp->vel.y = -pp->vel.y;
    }
    return 0;
}

s32 parBounceGround2(HSD_Particle *pp) {
    Chr *p = gameWork.chrs[1];
    f32 v;
    if (p == NULL) {
        v = 0.0f;
    } else {
        v = p->groundY;
    }
    if (pp->pos.y < v) {
        pp->pos.y = v;
        pp->vel.y = -pp->vel.y;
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

static inline void mtxGetPos(f32 (*mtx)[4], Vec *pos) {
    VEC_AT(pos, 0) = mtx[0][3];
    VEC_AT(pos, 1) = mtx[1][3];
    VEC_AT(pos, 2) = mtx[2][3];
}

s32 parFollow(HSD_Particle *pp) {
    ParFollow *follow = pp->userdata;
    f32 t = (f32) pp->life / (f32) follow->life;
    Vec cur;
    Vec d;

    mtxGetPos(follow->mtx, &cur);
    VEC_SUB(&d, &cur, &follow->pos);
    VEC_SCALE(&d, &d, t);
    VEC_ADD(&pp->pos, &pp->pos, &d);
    VEC_COPY(&follow->pos, &cur);
    return 0;
}

s32 parSplash(HSD_Particle *pp) {
    u16 HSD_Rand();
    if (pp->pos.y < *(f32 *) &pp->userdata) {
        if ((s32) (HSD_Rand() * 0x64) / 65536 < 0x28) {
            sysWork.msgTarget = 0;
            sysWork.msg = 0x17;
            sysWork.msgFloats[1] = 2.0f;
            sysWork.workVec[0].x = pp->pos.x;
            sysWork.workVec[0].y = pp->pos.y;
            sysWork.workVec[0].z = pp->pos.z;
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
