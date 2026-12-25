/* 0x80048C78-0x8004A0F4. Original file name unknown; boundaries from constant pools. */
#include "common.h"
#include "auto/text_80006680.h"
#include "auto/text_8000709C.h"
#include "auto/text_8000984C.h"
#include "auto/text_80010120.h"
#include "auto/text_80016DE4.h"
#include "auto/text_80046AE8.h"
#include "auto/text_80048C78.h"
#include "auto/text_8008DFB4.h"
#include "auto/text_800C5380.h"
#include "sysdolphin/baselib/gobj.h"
#include "sysdolphin/baselib/gobjgxlink.h"
#include "sysdolphin/baselib/gobjobject.h"
#include "sysdolphin/baselib/gobjplink.h"
#include "sysdolphin/baselib/jobj.h"
#include "sysdolphin/baselib/psinterpret.h"
#include "sysdolphin/baselib/random.h"
#include "dolphin/mtx.h"

extern s32 shardTask();
typedef struct {
    u32 flags;
    u8 *mtx;
    u8 pad8[0x14];
    f32 depth;
    f32 x, y, z, w;
    u8 pad30[0x10];
} ShardEntry;
typedef struct ShardHit {
    u8 pad0[0xC];
    struct ShardHit *next;
    u8 pad10[0x24];
    s32 num;
    s32 unk38;
    ShardEntry *entries;
} ShardHit;
typedef struct {
    u8 pad0[0x18];
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    ShardHit *hits;
    s32 unk28;
} ShardHitWork;
typedef struct {
    s32 state;
    s32 unk4;
    s32 flags;
    s32 num;
    s32 timer;
    s32 frame;
    char *owner;
    Model *model;
    s32 unk20;
    u8 node[0x30];
    s32 hitFlags;
    s32 hitCount;
    s32 unk5C;
    ShardEntry *entries;
    ShardEntry entryBuf[32];
    s32 unk864;
    s32 bounces[32];
    f32 gravity[32];
    f32 rotX[32];
    f32 rotZ[32];
    ShardVec unkA68[32];
    ShardVec vel[32];
} ShardWork;

static inline void getMtxPos(f32 *mtx, ShardVec *pos) {
    pos->x = mtx[3];
    pos->y = mtx[7];
    pos->z = mtx[11];
}

static inline void subVec(ShardVec *dst, ShardVec *src) {
    dst->x -= src->x;
    dst->y -= src->y;
    dst->z -= src->z;
}

static inline void addVec(ShardVec *dst, ShardVec *src) {
    dst->x += src->x;
    dst->y += src->y;
    dst->z += src->z;
}

static inline f32 getVecLength(ShardVec *vec) {
    return PSVECMag((Vec *) vec);
}

static inline f32 limitShardDist(f32 dist) {
    f32 result = dist;
    if (dist > 40.0) {
        result = 30.0f;
    }
    return result;
}

static inline void initShardVel(ShardWork *work, s32 n, s32 type, f32 len) {
    switch (type) {
    case 0:
    case 1:
    case 2:
        work->vel[n].x = -(f32)(-0.2 + (0.4 * (s32)HSD_Rand()) / 65536.0);
        work->vel[n].y = -((-0.1 / 30.0) * len + (f32)(-0.7000000000000001 + ((-0.5 - -0.7000000000000001) * (s32)HSD_Rand()) / 65536.0));
        work->vel[n].z = -((0.2 / 30.0) * len + (f32)(0.4 + (0.6 * (s32)HSD_Rand()) / 65536.0));
        break;
    case 3:
        work->vel[n].x = -(f32)(-0.5 + (s32)HSD_Rand() / 65536.0);
        work->vel[n].y = -((-0.5 / 30.0) * len + (f32)(-1.0 + (0.5 * (s32)HSD_Rand()) / 65536.0));
        work->vel[n].z = -((0.5 / 30.0) * len + (f32)(0.5 + (4.5 * (s32)HSD_Rand()) / 65536.0));
        break;
    }
}

s32 shardCreate(ShardOwner *owner, ShardParam *param, s32 type) {
    ShardVec v;
    f32 base[3];
    ModelJoint *part;
    Model *model;
    Model *src;
    ShardWork *work;
    s32 i;
    s32 partNo;
    HSD_JObj *bone;
    s32 n;
    ShardEntry *entry;
    f32 len;
    u8 link;

    if (owner->shardModels[param->modelNo] == NULL) {
        return 0;
    }
    model = modelGetChild(owner->shardModels[param->modelNo], -1);
    if (model == NULL) {
        return 0;
    }
    owner->shardCount++;
    work = (ShardWork *)taskCreate(6, shardTask, 0xD68);
    if (work == NULL) {
        return 0;
    }
    model->flags |= 0x20000;
    model->flags |= 0x20;
    if (model->gobj == 0) {
        model->gobj = GObj_Create(0x8000, 0x1E, 0x80);
        link = gobjKindJObj;
        gobjSetObj(model->gobj, link, model->jobj);
        GObj_SetupGXLink(model->gobj, modelGXProc, 0x14, 0x80);
        modelSetGObjData((void *)model->gobj, model);
    }
    work->state = 0;
    work->unk4 = 0;
    work->frame = 0;
    work->timer = 0x258;
    work->owner = (char *)owner;
    work->model = model;
    work->flags = param->flags;
    work->unk20 = (s32)param;
    src = owner->model;
    if (param->flags & 0x10) {
        src = owner->altModel;
    }
    partNo = param->partNo;
    HSD_JObjClearFlagsAll(work->model->jobj, 0x10);
    work->num = work->model->count;
    colSetLink((F7NodeA *)work->node, (F7ListA *)&btlHitWork[1]);
    colSetUnlink((G16 *) work->node, (O16 *) &btlHitWork[1]);
    work->hitFlags = 0x2004;
    work->hitCount = 0x20;
    work->entries = work->entryBuf;
    colSetEnable((F7Set *) ((s32)work->node), 2);
    getMtxPos(src->joints[partNo].jobj->mtx[0], (ShardVec *)&base);
    PSMTXCopy(src->joints[partNo].jobj->mtx, work->model->joints[0].mtx);
    work->model->joints[0].flags |= 0x1E0;
    modelUpdate(work->model);
    n = 0;
    for (i = 1; i < work->num; i++) {
        part = &work->model->joints[i];
        bone = part->jobj;
        if (bone != NULL) {
            HSD_JObjClearFlags(bone, 0x10);
            part->flags |= 4;
            part->translate.x = 0.0f;
            part->translate.y = 0.0f;
            part->translate.z = 0.0f;
            part->rotate.x = 0.0f;
            part->rotate.y = 0.0f;
            part->rotate.z = 0.0f;
            work->bounces[n] = 0;
            entry = &work->entries[n];
            entry->flags = 4;
            entry->flags |= 0x800;
            if (bone->mtx != NULL) {
                entry->mtx = (u8 *) bone->mtx;
            }
            entry->x = 0.0f;
            entry->y = 0.0f;
            entry->z = 0.0f;
            entry->w = 4.0f;
            getMtxPos(bone->mtx[0], &v);
            subVec(&v, (ShardVec *)&base);
            len = getVecLength(&v);
            work->vel[n].x = 0.0f;
            work->vel[n].y = 0.0f;
            work->vel[n].z = 0.0f;
            len = limitShardDist(len);
            initShardVel(work, n, type, len);
            work->gravity[n] = -(0.05 + (0.5 / 30.0) * (30.0 - len));
            work->rotX[n] = 2.0f + (3.0f * (f32)(s32)HSD_Rand()) / 65536.0f;
            work->rotZ[n] = 2.0f + (3.0f * (f32)(s32)HSD_Rand()) / 65536.0f;
            if (HSD_Rand() & 1) {
                work->rotX[n] = -work->rotX[n];
            }
            if (HSD_Rand() & 1) {
                work->rotZ[n] = -work->rotZ[n];
            }
            part->flags |= 0x1C0;
            n++;
        }
    }
    modelUpdate(work->model);
    return 0;
}

typedef struct {
    u8 pad0[0x54];
    s32 msgTarget;
    s32 msg;
    s32 unk5C;
    s32 msgArg0;
    s32 msgArg1;
    u8 pad68[0x3F8];
    f32 msgArgF0;
    u8 pad464[4];
    f32 msgArgF2;
    u8 pad46C[0x3F8];
    u8 *unk864;
    u8 pad868[0x6F8];
    ShardVec hitDir;
} ShardGame;

static inline u32 isLandingHit(u32 flags) {
    return !(flags & 0x4000) && (flags & 0x8000);
}

static inline void normalizeVec(ShardVec *dst, ShardVec *src) {
    f32 len = PSVECMag((Vec *) src);
    if (0.0f != len) {
        f32 scale = 1.0f / len;
        dst->x = src->x * scale;
        dst->y = src->y * scale;
        dst->z = src->z * scale;
    }
}

s32 shardTask(ShardWork *work, u32 arg1) {
    extern void *psStartGenerator(s32, s32, s32);
    s32 state;
    f32 mtx[3][4];
    ShardVec push;
    ShardVec dir;
    HSD_JObj *first;
    ModelJoint *part;
    s32 i;
    s32 n;
    HSD_JObj *bone;
    u32 flags;

    if (arg1 != 0) {
        if (arg1 & 1) {
            work->state = 0xF0;
            return 1;
        }
        if ((arg1 & 0x800) && sysWork.msg == 0x3E9) {
            work->state = 0xF0;
            return 1;
        }
        return 0;
    }
    state = work->state;
    switch (state) {
    case 0:
        work->state++;
    case 1:
        if (pauseState[0] == 0) {
            ShardHitWork *hitWork;
            ShardGame *game;

            work->timer--;
            if (work->timer <= 0) {
                work->state = 0xF0;
            }
            n = 0;
            first = work->model->joints[0].jobj;
            if (first == NULL) {
                break;
            }
            hitWork = (ShardHitWork *)btlHitWork;
            game = (ShardGame *)&sysWork;
            for (i = 1; i < work->num; i++) {
                flags = 0;
                part = &work->model->joints[i];
                bone = part->jobj;
                if (bone != NULL) {
                    HSD_JObjClearFlags(bone, 0x10);
                    if (work->frame > 2 && colTestShape((char *)work->node, n, 4, 0, (LstHead *)&btlHitWork[1]) != NULL) {
                        ShardHit *hit;
                        ShardEntry *entry;
                        s32 k;
                        for (hit = hitWork->hits; hit != NULL; hit = hit->next) {
                            entry = hit->entries;
                            for (k = 0; k < hit->num; k++, entry++) {
                                if ((entry->flags & 3) == 0 && 0.0f != entry->depth) {
                                    flags |= entry->flags & 0xF000;
                                }
                            }
                        }
                        if (!isLandingHit(flags)) {
                            colSumPush((LstHead *)&btlHitWork[1]);
                            PSMTXInverse(first->mtx, mtx);
                            normalizeVec(&dir, (ShardVec *)((u8 *)&sysWork + 0xF60));
                            PSMTXMultVecSR(mtx, (Vec *) ((u8 *)&sysWork + 0xF60), (Vec *) &push);
                            PSMTXMultVecSR(mtx, (Vec *) &dir, (Vec *) &dir);
                            vecBounce(&work->vel[n].x, &dir.x, 0.2f);
                            part->translate.x += push.x;
                            part->translate.y += push.y;
                            part->translate.z += push.z;
                            if (dir.y > 0.8f) {
                                if ((n == 1 || n == 4) && work->bounces[n] < 4) {
                                    stagePlayWallSound((void *) work->unk20, 3);
                                }
                                work->bounces[n]++;
                            }
                            work->rotX[n] = -work->rotX[n];
                            work->rotZ[n] = -work->rotZ[n];
                        } else if (work->bounces[n] != 0x3E8) {
                            char *e;
                            work->bounces[n] = 0x3E8;
                            e = psStartGenerator(0, 0, 0xE);
                            *(f32 *)(e + 0x24) = bone->mtx[0][3];
                            *(f32 *)(e + 0x28) = bone->mtx[1][3];
                            *(f32 *)(e + 0x2C) = bone->mtx[2][3];
                            *(f32 *)(e + 8) = -6.0f;
                            psSetUserFunc((void *) ((s32)e), parUserFuncs[1]);
                            game->msgTarget = 0;
                            game->msg = 0x16;
                            game->unk864 = (u8 *) bone->mtx;
                            game->msgArg1 = 3;
                            game->msgArgF2 = 1.4f;
                            taskSendList(0x10, 0x800, 1);
                            if (n == 1 || n == 4) {
                                stageShake(5);
                            }
                        }
                    }
                    if (work->bounces[n] > 4) {
                        if (work->bounces[n] >= 8) {
                            HSD_JObjSetFlags(bone, 0x10);
                            if (work->timer > 0x3C) {
                                work->timer = 0x3C;
                            }
                        } else if (work->frame & 1) {
                            HSD_JObjSetFlags(bone, 0x10);
                        }
                    }
                    if (work->bounces[n] < 0x3E8) {
                        part->rotate.x += 0.017453292f * work->rotX[n];
                        part->rotate.z += 0.017453292f * work->rotZ[n];
                        work->vel[n].y += work->gravity[n];
                        part->translate.x += work->vel[n].x;
                        part->translate.y += work->vel[n].y;
                        part->translate.z += work->vel[n].z;
                        work->vel[n].x *= 0.99f;
                        work->vel[n].y *= 0.99f;
                        work->vel[n].z *= 0.99f;
                        part->flags |= 0x1C0;
                    }
                    n++;
                }
            }
            work->frame++;
        }
        modelUpdate(work->model);
        break;
    case 0xF0:
        if (work->model != NULL) {
            HSD_JObjSetFlagsAll(work->model->jobj, 0x10);
            work->model->flags &= ~0x20000;
        }
        work->state = 0xF1;
    case 0xF1:
        *(s32 *)(work->owner + 0x60) -= 1;
        taskDelete(work);
        break;
    }
    return 0;
}

s32 shardReset(ShardWork *work, s32 hide) {
    s32 i;
    for (i = 1; i < work->num; i++) {
        ModelJoint *part = &work->model->joints[i];
        HSD_JObj *bone = part->jobj;
        if (bone != NULL) {
            if (hide != 0) {
                HSD_JObjSetFlags(bone, 0x10);
            } else {
                HSD_JObjClearFlags(bone, 0x10);
            }
            part->translate.x = 0.0f;
            part->translate.y = 0.0f;
            part->translate.z = 0.0f;
            part->rotate.x = 0.0f;
            part->rotate.y = 0.0f;
            part->rotate.z = 0.0f;
            part->flags |= 0x1C0;
        }
    }
    return 0;
}

typedef struct {
    f32 x, y, z;
} Vec498EC;
typedef struct {
    u32 flags;
    u8 *mtx;
    u8 pad8[0x18];
    f32 x, y, z, w;
    u8 pad30[0x10];
} Entry498EC;
typedef struct {
    s32 unk0;
    s32 unk4;
    s32 flags;
    s32 num;
    s32 timer;
    s32 frame;
    char *owner;
    Model *model;
    s32 unk20;
    u8 node[0x30];
    s32 hitFlags;
    s32 hitCount;
    s32 unk5C;
    Entry498EC *entries;
    Entry498EC entryBuf[32];
    s32 unk864;
    s32 bounces[32];
    f32 gravity[32];
    f32 rotX[32];
    f32 rotZ[32];
    Vec498EC unkA68[32];
    Vec498EC vel[32];
} Fx498EC;
static inline f32 absf(f32 x) {
    f32 result = __fabsf(x);
    return result;
}

extern s32 stageBreakTask();
s32 stageBreakCreate(char *arg0, Model *model, f32 *arg2) {
    Fx498EC *work;
    s32 i;
    s32 n;
    void *t = taskFind((u32)stageBreakTask);

    if (t != NULL) {
        (*(Model **)((char *)t + 0x18))->flags &= ~0x100;
        *(s32 *)((char *)t + 0x10) = 0x1E0;
        return -1;
    }
    work = (Fx498EC *)taskCreate(6, (void *)stageBreakTask, 0xD68);
    if (work == NULL) {
        return 0;
    }
    n = 0;
    work->unk0 = 0;
    work->unk4 = 1;
    work->frame = 0;
    work->timer = 0x1E0;
    work->owner = arg0;
    work->model = model;
    model->flags |= 0x20;
    work->num = work->model->count;
    colSetLink((F7NodeA *)work->node, (F7ListA *)&btlHitWork[1]);
    colSetUnlink((G16 *) work->node, (O16 *) &btlHitWork[1]);
    work->hitFlags = 0x2004;
    work->hitCount = 0x20;
    work->entries = work->entryBuf;
    colSetEnable((F7Set *) ((s32)work->node), 2);
    shardReset((void *)work, 0);
    modelUpdate(work->model);
    for (i = 1; i < work->num; i++) {
        ModelJoint *part = &work->model->joints[i];
        HSD_JObj *bone = part->jobj;
        if (bone != NULL) {
            Entry498EC *entry;
            Vec498EC v;
            f32 len;

            part->flags |= 4;
            work->bounces[n] = 0;
            entry = &work->entries[n];
            entry->flags = 4;
            entry->flags |= 0x800;
            if (bone->mtx != NULL) {
                entry->mtx = (u8 *) bone->mtx;
            }
            entry->x = 0.0f;
            entry->y = 0.0f;
            entry->z = 0.0f;
            entry->w = 2.0f;
            v.x = bone->mtx[0][3];
            v.y = bone->mtx[1][3];
            v.z = bone->mtx[2][3];
            v.x -= arg2[0];
            v.y -= arg2[1];
            v.z -= arg2[2];
            v.y = 0.0f;
            len = PSVECMag((Vec *) &v);
            v.x *= 0.01f;
            v.y *= 0.01f;
            v.z *= 0.01f;
            work->vel[n].x = v.x;
            work->vel[n].y = v.y;
            work->vel[n].z = v.z;
            if (len > 40.0) {
                len = 40.0f;
            }
            work->vel[n].y = 0.0125 * len;
            work->gravity[n] = -0.1f;
            part->translate.x = 0.0f;
            part->translate.y = 0.0f;
            part->translate.z = 0.0f;
            part->rotate.x = 0.0f;
            part->rotate.y = 0.0f;
            part->rotate.z = 0.0f;
            work->rotX[n] = 0.1f + (1.9f * (f32)(s32)HSD_Rand()) / 65536.0f;
            work->rotZ[n] = 0.1f + (1.9f * (f32)(s32)HSD_Rand()) / 65536.0f;
            if (HSD_Rand() & 1) {
                work->rotX[n] = -work->rotX[n];
            }
            if (HSD_Rand() & 1) {
                work->rotZ[n] = -work->rotZ[n];
            }
            part->flags |= 0x1C0;
            n++;
        }
    }
    modelUpdate(work->model);
    return 0;
}

s32 stageBreakTask(ShardWork *work, u32 arg1) {
    ModelJoint *part;
    s32 active;
    s32 i;
    s32 n;
    HSD_JObj *bone;

    if (arg1 != 0) {
        if (arg1 & 1) {
            work->state = 0xF0;
            return 1;
        }
        if ((arg1 & 0x800) && sysWork.msg == 0x3E9) {
            shardReset((void *)work, 0);
            modelUpdate(work->model);
            work->state = 0xF0;
            return 1;
        }
        return 0;
    }
    switch (work->state) {
    case 0:
        work->state++;
        work->frame = 0;
    case 1:
        if (pauseState[0] == 0) {
            work->timer--;
            if (work->timer <= 0) {
                shardReset((void *)work, 1);
                modelUpdate(work->model);
                *(u32 *)work->owner |= 0x100;
                work->state = 0xF0;
                break;
            }
            if (*(u32 *)work->owner & 0x10) {
                sysWork.msgArg0 = 9;
                sysWork.msgArgF0 = 1.5f;
                taskSendAll(0x400);
            }
            active = 0;
            n = 0;
            for (i = 1; i < work->num; i++) {
                part = &work->model->joints[i];
                bone = part->jobj;
                if (bone != NULL) {
                    HSD_JObjClearFlags(bone, 0x10);
                    if (*(u32 *)work->owner & 0x10) {
                        if (work->frame > 30) {
                            if (colTestShape((char *)work->node, n, 4, 0, (LstHead *)&btlHitWork[1]) != NULL) {
                                if (n == 0) {
                                    sndRequest(0x300, 0x403, 0x7F00, 0);
                                }
                                work->bounces[n]++;
                                if (work->bounces[n] < 3) {
                                    active = 1;
                                }
                                colSumPush((LstHead *)&btlHitWork[1]);
                                addVec((ShardVec *) &part->translate, (ShardVec *)((u8 *)&sysWork + 0xF60));
                                work->vel[n].y = 0.6f * -work->vel[n].y;
                                work->rotX[n] = -work->rotX[n];
                                work->rotZ[n] = -work->rotZ[n];
                                if (work->timer > 0x3C) {
                                    work->timer = 0x3C;
                                }
                            } else {
                                active = 1;
                            }
                        } else {
                            active = 1;
                        }
                        if (work->bounces[n] != 0 && (work->frame & 1)) {
                            HSD_JObjSetFlags(bone, 0x10);
                        }
                        part->rotate.x += 0.017453292f * work->rotX[n];
                        part->rotate.z += 0.017453292f * work->rotZ[n];
                        work->vel[n].y += work->gravity[n];
                        part->translate.x += work->vel[n].x;
                        part->translate.y += work->vel[n].y;
                        part->translate.z += work->vel[n].z;
                    } else {
                        active = 1;
                        part->rotate.x += 0.017453292f * (work->rotX[n] / 4.0f);
                        part->rotate.z += 0.017453292f * (work->rotZ[n] / 4.0f);
                        if (absf(part->rotate.x) > 0.017453292f) {
                            work->rotX[n] = -work->rotX[n];
                        }
                        if (absf(part->rotate.z) > 0.017453292f) {
                            work->rotZ[n] = -work->rotZ[n];
                        }
                    }
                    part->flags |= 0x1C0;
                    n++;
                }
            }
            if (active == 0) {
                *(u32 *)work->owner |= 0x100;
                shardReset((void *)work, 1);
                work->state = 0xF0;
            }
            if (*(u32 *)work->owner & 0x10) {
                work->frame++;
            }
        }
        modelUpdate(work->model);
        break;
    case 0xF0:
        sysWork.msgArg0 = 9;
        sysWork.msgArgF0 = 1.0f;
        taskSendAll(0x400);
        work->state = 0xF1;
    case 0xF1:
        taskDelete(work);
        break;
    }
    return 0;
}
