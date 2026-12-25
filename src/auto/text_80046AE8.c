/* 0x80046AE8-0x80048C78. Original file name unknown; boundaries from constant pools. */
#include "common.h"

extern f32 PSVECMag(void *);
extern f32 PSVECMag(void *);
typedef struct ArE { u32 flags; s16 group; s16 pad6; s16 maxDamage; s16 damage; u8 padC[0xA]; s16 f16; s16 f18; u8 pad1A[6]; s16 breakTime; u8 pad22[2]; f32 shakeX, shakeY, shakeZ; u32 pad30; } ArE;
typedef struct ArT { u8 pad[0x3C]; f32 *shapes; } ArT;
typedef struct ArO { u32 flags; u8 pad4[0x3C]; s32 count; ArE *ents; u8 pad48[4]; ArT *hitSetB; } ArO;
extern s32 shardCreate(void *, void *, s32);
extern void PSMTXConcat(void *, void *, void *);
extern f32 PSVECMag(void *);
extern void PSMTXConcat(void *, void *, void *);
extern f32 PSVECMag(void *);
/* debug report, compiled out: the arguments are still evaluated */
#define STAGE_REPORT (void)
typedef struct Ent48BA8 { u32 flags; s32 unk4; s32 unk8; s32 unkC; } Ent48BA8;
typedef struct Obj48BA8 { u8 pad[0x38]; s32 count38; Ent48BA8 *ents3C; s32 count40; ArE *ents44; } Obj48BA8;
typedef struct Sub17 { u32 flags; u8 pad[0x18]; f32 depth; u8 pad2[0x20]; } Sub17;
typedef struct Node17 { u8 pad[0xC]; struct Node17 *next; u8 pad2[0x24]; s32 count; u8 pad3[4]; Sub17 *items; } Node17;
typedef struct { u32 flags; char pad4[0xA4]; char *obj; char padAC[8]; } Fn48764Ent;
typedef struct { char pad[0x38]; Fn48764Ent *ents; } Fn48764Ctx;
typedef struct EntA { u32 flags; f32 pos[3]; u8 pad2[0x98]; void *obj; u8 pad3[8]; } EntA;
typedef struct MgrA { u8 pad[0x38]; EntA *ents; } MgrA;
typedef struct OwnA { u32 flags; u8 pad[0x14]; MgrA *m18; u8 pad2[4]; MgrA *m20; } OwnA;
typedef struct InA { u32 flags; u8 pad[4]; s16 maxDamage; s16 damage; s16 jointWhole; s16 jointCracked; s16 jointBroken; u8 pad2[0xa]; s16 jointIntact; s16 jointRubble; u8 pad3[0xc]; f32 shakeZ; } InA;
typedef struct OutA { s32 pad; void *mtx; } OutA;
typedef struct LstHead { s32 pad0; s32 pad4; struct LstNode *list; struct LstEnt *res; s32 cnt; } LstHead;
typedef struct LstNode { struct LstEnt *ent; s32 pad4; struct LstNode *next; } LstNode;
typedef struct LstEnt { s32 pad0[3]; struct LstEnt *chain; s32 pad10[8]; s32 flags; } LstEnt;
s32 taskSendAll(s32 n);
s32 sndRequest(s32, s32, s32, s32);
extern char btlHitWork[];
typedef struct GSt { s32 pad0[4]; s32 mode; u8 pad14[0x40]; s32 playerMax; } GSt;
extern GSt gameWork;
extern u8 sysWork[];
extern s16 optionData[];
extern s16 pauseState[];
extern void PSMTXIdentity(void *);
extern void __assert(void *, int, void *);
extern void HSD_JObjSetupMatrixSub(void *);
typedef struct EVt { u8 pad[0x40]; void *f40; } EVt;
typedef struct EObj { EVt *vt; u8 pad4[0x10]; u32 flags; void *dobj; u8 pad1C[0x68]; void *id; } EObj;
extern char lbl_801FE128, lbl_801FE130;

static inline s32 eobj_check2(EObj *o) {
    s32 r;
    if (o == NULL) {
        __assert(&lbl_801FE128, 0x232, &lbl_801FE130);
    }
    r = 0;
    if (!(o->flags & 0x800000) && (o->flags & 0x40)) {
        r = 1;
    }
    return r;
}

static inline void eobj_setup_matrix(EObj *o) {
    if (o != NULL && eobj_check2(o)) {
        HSD_JObjSetupMatrixSub(o);
    }
}

static inline void *cam_pos_slot(u8 **pp) {
    u8 *p = *pp;
    if (p == NULL) {
        return sysWork;
    }
    return p + 0x7C;
}

void vecGetYaw(void *arg0);
s32 taskSendAll(s32 arg0);
void modelFreeTree(u32 arg0);
extern void modelFreeTree(u32);
void PSMTXIdentity(void *);
s32 modelGetAnimFrame(void *arg0, f32 *arg1, f32 *arg2);
void colSetFree(u8 *arg0, u8 *arg1);
void colSetEnable(s32 a0, s32 arg1);
f32 colFindGround(char *arg0, Node17 *arg1, f32 lim);
void *colTestShapeList(s32 *arg0, s32 arg1, s32 arg2, LstHead *arg3);
void modelEnableJointShadow(char *arg0, int arg1);
extern s16 optionData[];
extern s32 taskSendAll(s32);
extern void *stageGetCenterMtx(void);
extern f32 PSVECMag(void *);
extern f32 stageGetGroundY(s32);
extern void *stageGetCenterMtx();
f32 PSVECMag(void *);
extern s32 camGetAngleY();
extern s32 camGetCObj();
s32 camGetCObj();
s32 camGetAngleY(s32 unused);
f32 stageGetFighterDepth(void *arg0, s32 arg1);
void stageInit(s32 *p) {
    s32 pad[4];
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    p[4] = 0;
    p[5] = 0;
    p[6] = 0;
    p[7] = 0;
    p[8] = 0;
    p[9] = 0;
    p[14] = 0;
    p[15] = 0;
    p[16] = 0;
    p[17] = 0;
    p[18] = 0;
    p[19] = 0;
    p[20] = 0;
    p[21] = 2;
    p[22] = 0;
    p[23] = 0;
    p[24] = 0;
    p[25] = 0;
    ((f32 *)p)[26] = 0.0f;
    p[27] = 0;
    p[28] = -1;
    p[29] = -1;
    p[30] = -1;
    PSMTXIdentity((u8 *)p + 0x7C);
    p[10] = 0;
    p[11] = 0;
    p[12] = 0;
    p[13] = 0;
}

void stageFree(u32 *p) {
    extern char btlHitWork[];
    extern void modelFreeTree(u32);
    extern void colSetFree(u8 *, u8 *);
    int i;
    if (p[4] != 0) { modelFreeTree(p[4]); }
    p[4] = 0;
    if (p[5] != 0) { modelFreeTree(p[5]); }
    p[5] = 0;
    if (p[6] != 0) { modelFreeTree(p[6]); }
    p[6] = 0;
    if (p[7] != 0) { modelFreeTree(p[7]); }
    p[7] = 0;
    if (p[8] != 0) { modelFreeTree(p[8]); }
    p[8] = 0;
    if (p[9] != 0) { modelFreeTree(p[9]); }
    p[9] = 0;
    for (i = 0; i < 4; i++) {
        modelFreeTree(p[10 + i]);
        p[10 + i] = 0;
    }
    if (p[18] != 0) { colSetFree((u8 *)p[18], (u8 *)btlHitWork + 0x18); }
    p[18] = 0;
    if (p[19] != 0) { colSetFree((u8 *)p[19], (u8 *)btlHitWork + 0x18); }
    p[19] = 0;
    if (p[20] != 0) { colSetFree((u8 *)p[20], (u8 *)btlHitWork + 0x18); }
    p[20] = 0;
}

extern f32 __fabsf(f32);
static inline f32 fabsf80047BEC(f32 x) {
    return __fabsf(x);
}

typedef struct Entry46D0C {
    u32 flags;
    u8 pad4[4];
    s16 count;
    s16 pos;
    s16 idC;
    s16 idE;
    s16 id10;
    u8 pad12[0xE];
    s16 unk20;
    u8 pad22[2];
    f32 vel[3];
    u8 pad30[4];
} Entry46D0C;

static inline void set80046D0C(f32 *v, f32 x, f32 y, f32 z) {
    v[0] = x;
    v[1] = y;
    v[2] = z;
}

static inline void release80046D0C(char *p, Entry46D0C *e) {
    if (e->flags & 0x20) {
        if (e->idC >= 0) modelEnableJointShadow(p, e->idC);
        if (e->idE >= 0) modelEnableJointShadow(p, e->idE);
        if (e->id10 >= 0) modelEnableJointShadow(p, e->id10);
    }
}

void stageSetWalls(u8 *obj, s32 mode) {
    extern void stageFindGround(f32 *, void *, s32);
    extern s16 optionData[];
    s32 i;
    if (*(u32 *)(obj + 0x44) != 0) {
        f32 v[3];
        set80046D0C(v, *(f32 *)(obj + 0x88), 1000.0f, *(f32 *)(obj + 0xA8));
        stageFindGround(v, obj + 0x68, 0);
        *(u32 *)obj &= ~3;
        if (*(s32 *)((u8 *)&gameWork + 0x68C) != 0 && (*(u32 *)((u8 *)optionData + 0x54) & 8)) {
            mode = 3;
        }
        if (*(s32 *)((u8 *)&gameWork + 0x68C) != 0 && (*(u32 *)((u8 *)optionData + 0x54) & 0x10)) {
            mode = 0;
        }
        if (*(s32 *)((u8 *)&gameWork + 0x68C) != 0 && (*(u32 *)((u8 *)optionData + 0x54) & 0x20)) {
            mode = 2;
        }
        switch (mode) {
        case 0:
            *(u32 *)obj |= 3;
            break;
        case 4:
            *(u32 *)obj |= 0x43;
            break;
        case 5:
            *(u32 *)obj |= 0x83;
            break;
        case 6:
            colSetEnable(*(s32 *)(obj + 0x48), 0);
            for (i = 0; i < *(s32 *)(*(u8 **)(obj + 0x48) + 0x34); i++) {
                *(u32 *)(*(u8 **)(*(u8 **)(obj + 0x48) + 0x3C) + i * 0x40) |= 3;
            }
            break;
        case 7:
            *(u32 *)obj |= 0x1000;
            break;
        }
        if (gameWork.mode == 4) {
            *(u32 *)obj = 0x1000;
            mode = 1;
        }
        if (gameWork.mode == 1) {
            *(u32 *)obj = 0x1000;
            mode = 1;
        }
        if (gameWork.mode == 8 || gameWork.mode == 9) {
            if (**(u32 **)((u8 *)&gameWork + 0x664) & 0x100000) {
                *(u32 *)obj = 3;
            } else {
                *(u32 *)obj = 0x2000;
            }
            mode = 1;
        }
        for (i = 0; i < *(s32 *)(obj + 0x40); i++) {
            Entry46D0C *e = &(*(Entry46D0C **)(obj + 0x44))[i];
            switch (mode) {
            case 0:
            case 4:
            case 5:
                e->pos = 0;
                break;
            case 1:
                e->pos = 0;
                break;
            case 2:
                if (!(e->flags & 8)) {
                    e->pos = e->count - 1;
                }
                break;
            case 3:
                if (!(e->flags & 8)) {
                    e->pos = -1;
                    e->unk20 = 0;
                }
                break;
            case 6:
                if (!(e->flags & 8)) {
                    e->pos = -1;
                }
                break;
            case 7:
                e->pos = 0;
                break;
            }
            if (!(e->flags & 0x10)) {
                release80046D0C(*(char **)(obj + 0x18), e);
            }
            if (e->flags & 0x10) {
                release80046D0C(*(char **)(obj + 0x20), e);
            }
        }
    }
}

void stageShake(s32 arg0) {
    *(s32 *)(sysWork + 0x60) = 7;
    *(s32 *)(sysWork + 0x64) = arg0;
    taskSendAll(0x200);
}

void fn_800470B0(s32 arg0) {
    *(s32 *)(sysWork + 0x60) = 6;
    *(s32 *)(sysWork + 0x64) = arg0;
    taskSendAll(0x200);
}

extern s32 stageCheckWall(Fn48764Ctx *, s32, s32, s32);

static inline void *getEntMtx(void *obj) {
    return (char *)obj + 0x44;
}

void stageShowWall(OwnA *o, InA *in, OutA *out, s32 unused_arg) {
    MgrA *m;
    s32 st = 0;
    s32 idx = in->jointWhole;
    void *obj;
    u32 t = in->flags & 0x10;
    if (t == 0) {
        m = o->m18;
    }
    if (t != 0) {
        m = o->m20;
    }
    if (in->damage < 0) {
        idx = in->jointBroken;
        st = 2;
    } else if (in->damage > in->maxDamage / 2) {
        st = 1;
        idx = in->jointCracked;
    }
    if (in->jointWhole >= 0) {
        set80046D0C(m->ents[in->jointWhole].pos, 0.0f, 0.0f, 0.0f);
        m->ents[in->jointWhole].flags |= 0x40;
        m->ents[in->jointWhole].flags &= ~6;
        obj = m->ents[in->jointWhole].obj;
        m->ents[in->jointWhole].flags &= ~0x30000;
        HSD_JObjSetFlagsAll(obj, 0x10);
        if (idx != in->jointWhole) {
            out->mtx = getEntMtx(m->ents[in->jointWhole].obj);
        }
    }
    if (in->jointCracked >= 0) {
        set80046D0C(m->ents[in->jointCracked].pos, 0.0f, 0.0f, 0.0f);
        m->ents[in->jointCracked].flags |= 0x40;
        m->ents[in->jointCracked].flags &= ~6;
        obj = m->ents[in->jointCracked].obj;
        m->ents[in->jointCracked].flags &= ~0x30000;
        HSD_JObjSetFlagsAll(obj, 0x10);
        if (idx != in->jointCracked) {
            out->mtx = getEntMtx(m->ents[in->jointCracked].obj);
        }
    }
    if (in->jointBroken >= 0) {
        obj = m->ents[in->jointBroken].obj;
        m->ents[in->jointBroken].flags &= ~0x30000;
        HSD_JObjSetFlagsAll(obj, 0x10);
    }
    if (in->jointIntact >= 0) {
        obj = m->ents[in->jointIntact].obj;
        HSD_JObjClearFlagsAll(obj, 0x10);
        if (((o->flags & 0x10) && !(in->flags & 0x10)) || st == 2) {
            HSD_JObjSetFlagsAll(obj, 0x10);
        }
    }
    if (in->jointRubble >= 0) {
        obj = m->ents[in->jointRubble].obj;
        HSD_JObjClearFlagsAll(obj, 0x10);
        if (st < 2) {
            HSD_JObjSetFlagsAll(obj, 0x10);
        }
    }
    if (idx >= 0) {
        obj = m->ents[idx].obj;
        m->ents[idx].flags &= ~0x30000;
        HSD_JObjClearFlagsAll(obj, 0x10);
        set80046D0C(m->ents[idx].pos, 0.0f, 0.0f, 0.0f);
        if (st != 2) {
            if (in->shakeZ < 0.0f) {
                m->ents[idx].pos[2] = 1.5 * in->shakeZ;
            }
        }
        m->ents[idx].flags |= 0x40;
        m->ents[idx].flags &= ~6;
        if (!(in->flags & 0x100)) {
            if (!(o->flags & 0x80)) {
                s32 r = 0;
                if (o->flags & 0x40) {
                    r |= 1;
                }
                if (in->flags & 0x80) {
                    r |= 0x10;
                }
                stageCheckWall((Fn48764Ctx *)m, idx, 0x38E3, r);
            }
        }
    }
}

f32 stageGetGroundY(s32 unused) {
    u8 *p = *(u8 **)(*(u8 **)((u8 *)&gameWork + 0x664) + 0x2C);
    if (p == NULL) {
        return 0.0f;
    }
    return *(f32 *)(p + 0x68);
}

void *stageGetCenterMtx(void) {
    u8 *p = *(u8 **)(*(u8 **)((u8 *)&gameWork + 0x664) + 0x2C);
    if (p == NULL) {
        return sysWork;
    }
    return p + 0x7C;
}

typedef struct Vec474AC { f32 x, y, z; } Vec474AC;
typedef struct Hit474AC {
    u32 flags;
    void *mtx;
    s32 unk8;
    void *mtx2;
    s32 pad10[4];
    f32 top[4];
    f32 bottom[4];
} Hit474AC;

static inline void copyVec800474AC(Vec474AC *dst, Vec474AC *src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

s32 stageFindGround(f32 *arg0, f32 *arg1, s32 arg2) {
    extern char btlHitWork[];
    Hit474AC hit;
    Hit474AC *p;
    s32 r = 0;
    if (*(u32 *)(*(char **)((char *)&gameWork + 0x664) + 0x2C) == 0) {
        return 0;
    }
    p = &hit;
    p->flags = 8;
    p->mtx = sysWork;
    p->mtx2 = sysWork;
    copyVec800474AC((Vec474AC *)hit.top, (Vec474AC *)arg0);
    copyVec800474AC((Vec474AC *)hit.bottom, (Vec474AC *)arg0);
    hit.top[1] = -1000.0f;
    hit.bottom[1] = 1000.0f;
    hit.top[3] = 0.0f;
    hit.bottom[3] = 0.0f;
    *arg1 = 0.0f;
    if (colTestShapeList((s32 *)&hit, 2, 0, (LstHead *)(btlHitWork + 0x18)) != NULL) {
        if (colFindGround((char *)arg0, (Node17 *)(btlHitWork + 0x18), 1000.0f) > 0.0f) {
            r = 0;
            *arg1 = *(f32 *)(*(char **)(sysWork + 0x864) + 0x14);
        }
    } else if (colTestShapeList((s32 *)&hit, 4, 0, (LstHead *)(btlHitWork + 0x18)) != NULL) {
        if (colFindGround((char *)arg0, (Node17 *)(btlHitWork + 0x18), arg0[1]) > 0.0f) {
            r = 1;
            *arg1 = *(f32 *)(*(char **)(sysWork + 0x864) + 0x14);
        }
    }
    if (arg2 != 0) {
        Node17 *n = *(Node17 **)(btlHitWork + 0x24);
        for (; n != NULL; n = n->next) {
            Sub17 *s = n->items;
            s32 i;
            for (i = 0; i < n->count; i++, s++) {
                if (!(s->flags & 3) && 0.0f != s->depth) {
                    r |= s->flags & 0xC000F000;
                }
            }
        }
    }
    return r;
}

void stagePlayWallSound(void *arg0, s32 arg1) {
    s16 a = *(s16 *)((char *)arg0 + 0x18);
    s16 b;
    if (a >= 0 && *(s16 *)((char *)arg0 + 0x1A) >= 0) {
        sndRequest(0x300, a, 0x7F00, 0);
        return;
    }
    if (a >= 0) {
        sndRequest(0x300, a + arg1, 0x7F00, 0);
    }
    b = *(s16 *)((char *)arg0 + 0x1A);
    if (b >= 0) {
        switch (arg1) {
        case 0: arg1 = 0; break;
        case 1: arg1 = 1; break;
        case 2: arg1 = 1; break;
        case 3: arg1 = 2; break;
        }
        sndRequest(0x300, b + arg1, 0x7F00, 0);
    }
}

void stageDamageWalls(ArO *o, s32 a, s32 mode) {
    s32 i;
    if (o->hitSetB != NULL) {
        for (i = 0; i < o->count; i++) {
            ArE *e = &o->ents[i];
            if (e->damage >= 0) {
                if (0.0f != *(f32 *)((u8 *)o->hitSetB->shapes + i * 0x40 + 0x1C)) {
                    if (o->flags & 0x2000000) {
                        o->flags &= ~0x2000000;
                        stagePlayWallSound(e, 0);
                    }
                    switch (mode) {
                    case 0:
                        if (!(e->flags & 1)) {
                            if (!(e->flags & 8) && e->damage >= 0) {
                                if (a >= 0x14) {
                                    s32 n = e->damage + a;
                                    if (n < e->maxDamage) {
                                        if (n <= e->maxDamage / 2) {
                                            stagePlayWallSound(e, 0);
                                        } else {
                                            stagePlayWallSound(e, 1);
                                        }
                                    }
                                }
                                if (!(o->flags & 0x2000)) {
                                    e->damage += a;
                                }
                                if (e->damage >= e->maxDamage) {
                                    if (e->flags & 4) {
                                        e->damage = -1;
                                        e->breakTime = 0x1E;
                                    } else {
                                        e->damage = e->maxDamage - 1;
                                    }
                                }
                            }
                            if (!(e->flags & 2)) {
                                if (a > 0x64) {
                                    a = 0x64;
                                }
                                e->shakeX = 0.0f;
                                e->shakeY = 0.0f;
                                e->shakeZ = 0.1 * (f32)a;
                                e->flags |= 1;
                            }
                        }
                        break;
                    case 1:
                        if (!(e->flags & 1)) {
                    case 2:
                            if (!(e->flags & 8) && e->damage >= 0) {
                                stagePlayWallSound(e, 1);
                                if (!(o->flags & 0x2000)) {
                                    e->damage += a;
                                }
                                if (e->flags & 4) {
                                    e->damage = -1;
                                    e->breakTime = 0x1E;
                                } else if (e->damage >= e->maxDamage) {
                                    if ((o->flags & 0x1000) || (o->flags & 1) || (e->flags & 0x40)) {
                                        e->damage = e->maxDamage - 1;
                                    } else {
                                        e->damage = -1;
                                        e->breakTime = 0x1E;
                                    }
                                }
                            }
                            if (!(e->flags & 2)) {
                                a *= 2;
                                if (a > 0x64) {
                                    a = 0x64;
                                }
                                e->shakeX = 0.0f;
                                e->shakeY = 0.0f;
                                e->shakeZ = 0.1 * (f32)a;
                                e->flags |= 1;
                            }
                        }
                        break;
                    case 3:
                        if (!(e->flags & 8) && e->damage >= 0) {
                            stagePlayWallSound(e, 1);
                            if (!(o->flags & 0x2000)) {
                                e->damage += a;
                            }
                            if (e->flags & 4) {
                                e->damage = -1;
                                e->breakTime = 0x1E;
                            } else if (e->damage >= e->maxDamage) {
                                if (o->flags & 0x1000) {
                                    e->damage = e->maxDamage - 1;
                                } else {
                                    e->damage = -1;
                                    e->breakTime = 0;
                                }
                            }
                        }
                        break;
                    }
                    if (e->damage < 0) {
                        s32 j;
                        stagePlayWallSound(e, 2);
                        e->shakeX = 0.0f;
                        e->shakeY = 0.0f;
                        e->shakeZ = 0.0f;
                        if (e->f16 >= 0) {
                            shardCreate(o, e, mode);
                        }
                        if (e->flags & 0x200) {
                            for (j = 0; j < o->count; j++) {
                                ArE *f = &o->ents[j];
                                if (e != f && e->group == f->group && !(f->flags & 8) && f->damage >= 0) {
                                    f->flags |= 0x400;
                                }
                            }
                        }
                    }
                }
                if (e->flags & 0x400) {
                    e->damage = -1;
                    e->breakTime = 0x1E;
                    e->shakeX = 0.0f;
                    e->shakeY = 0.0f;
                    e->shakeZ = 0.0f;
                    if (e->f16 >= 0) {
                        shardCreate(o, e, mode);
                    }
                }
            }
        }
    }
}

void stageUpdateWalls(u8 *o, s32 arg1) {
    extern s32 stageCamCObj;
    extern s32 stageCamAngle;
    extern f32 stageFighterDepth;
    extern s32 stageBreakCreate(s32, s32 *, f32 *);
    extern s32 stageFindGround(f32 *, f32 *, s32);
    ArO *ar = (ArO *)o;
    f32 pos[3];
    f32 a, b;
    f32 *py;
    f32 *pz;
    s32 i;
    if (ar->flags & 0x4000) {
        return;
    }
    if (*(u32 *)*(u8 **)(o + 0x10) & 0x40) {
        modelGetAnimFrame(*(void **)(o + 0x10), &a, &b);
        *(f32 *)(o + 0xAC) = a;
    }
    stageCamCObj = camGetCObj(0);
    stageCamAngle = camGetAngleY(0);
    if (pauseState[0] == 0) {
        if (*(s32 *)(o + 0x58) == 0) {
            *(s32 *)(o + 0x58) = *(s32 *)(o + 0x54);
            for (i = 0; i < ar->count; i++) {
                ArE *e = &ar->ents[i];
                if (e->flags & 1) {
                    py = &e->shakeY;
                    pz = &e->shakeZ;
                    e->shakeX *= -0.8f;
                    *py *= -0.8f;
                    *pz *= -0.8f;
                    if (fabsf80047BEC(e->shakeX) < 0.1 * 0.1f && fabsf80047BEC(e->shakeY) < 0.1 * 0.1f && fabsf80047BEC(e->shakeZ) < 0.1 * 0.1f) {
                        e->flags &= ~1;
                        e->shakeX = 0.0f;
                        *py = 0.0f;
                        *pz = 0.0f;
                    }
                }
            }
        } else {
            *(s32 *)(o + 0x58) -= 1;
        }
    }
    stageFighterDepth = stageGetFighterDepth(*(void **)(*(u8 **)((u8 *)&gameWork + 0x664) + 0x30), arg1);
    for (i = 0; i < ar->count; i++) {
        ArE *e = &ar->ents[i];
        Sub17 *f = &((Sub17 *)ar->hitSetB->shapes)[i];
        f->flags &= ~1;
        stageShowWall((OwnA *)o, (InA *)e, (OutA *)f, 0);
        if (e->damage < 0) {
            if (e->breakTime > 0) {
                e->breakTime--;
            }
            if (e->breakTime == 0) {
                f->flags |= 1;
            }
        }
    }
    if (pauseState[0] == 0 && !(ar->flags & 0x10) && *(s32 *)(o + 0x5C) >= 0x7D0) {
        u8 *p1 = *(u8 **)((u8 *)&gameWork + 0x668);
        u8 *p2 = *(u8 **)((u8 *)&gameWork + 0x66C);
        s32 r1 = 0;
        s32 r2 = 0;
        f32 mid[3];
        if (p1 == NULL) {
            return;
        }
        if (p2 == NULL) {
            return;
        }
        if (!(*(u32 *)(p1 + 0x120) & 0x40100000) && ((*(u32 *)(p1 + 0x124) & 0x10000000) || (*(u32 *)(p1 + 0x124) & 0x80) || (*(u32 *)(p1 + 0x120) & 0x8000))) {
            r1 = 1;
        }
        if (!(*(u32 *)(p2 + 0x120) & 0x40100000) && ((*(u32 *)(p2 + 0x124) & 0x10000000) || (*(u32 *)(p2 + 0x124) & 0x80) || (*(u32 *)(p2 + 0x120) & 0x8000))) {
            r2 = 1;
        }
        if (*(u32 *)(p1 + 0x128) & 0x810000) {
            r1 = 0;
        }
        if (*(u32 *)(p2 + 0x128) & 0x810000) {
            r2 = 0;
        }
        if (*(u32 *)(p1 + 0x124) & 0x80000) {
            r1 = 0;
        }
        if (*(u32 *)(p2 + 0x124) & 0x80000) {
            r2 = 0;
        }
        mid[0] = 0.5f * (*(f32 *)(p1 + 0x17C) - *(f32 *)(p2 + 0x17C)) + *(f32 *)(p2 + 0x17C);
        mid[1] = 0.5f * (*(f32 *)(p1 + 0x180) - *(f32 *)(p2 + 0x180)) + *(f32 *)(p2 + 0x180);
        mid[2] = 0.5f * (*(f32 *)(p1 + 0x184) - *(f32 *)(p2 + 0x184)) + *(f32 *)(p2 + 0x184);
        stageBreakCreate((s32)o, *(s32 **)(o + 0x14), mid);
        if (r1 != 0 && r2 != 0) {
            ar->flags |= 0x10;
            ar->flags |= 0x60000;
            *(u32 *)(*(u8 **)(*(u8 **)(o + 0x48) + 0x3C) + 0x140) &= ~1;
            **(u32 **)(*(u8 **)(o + 0x48) + 0x3C) |= 1;
            sndRequest(0x300, 0x406, 0x7F00, 0);
        }
    }
    set80046D0C(pos, *(f32 *)(o + 0x88), 1000.0f, *(f32 *)(o + 0xA8));
    stageFindGround(pos, (f32 *)(o + 0x68), 0);
}

void fn_80047FB8(s32 *p, s32 arg1) {
    u32 flags = p[0];
    if (flags & 0x20) {
        return;
    }
    if (p[23] >= 0x7D0) {
        return;
    }
    if (!(flags & 0x2000)) {
        p[23] = p[23] + arg1;
    }
    if (p[23] >= 0x7D0) {
        p[0] |= 0x20;
    }
}

s32 fn_80047FFC(void) {
    s32 *p = *(s32 **)(*(u8 **)((u8 *)&gameWork + 0x664) + 0x2C);
    s32 f;
    if (p == NULL) {
        return 0;
    }
    f = *p;
    if (!(f & 0x20)) {
        return 0;
    }
    if (f & 0x10) {
        if (f & 0x20000) {
            return 1;
        }
        return 0;
    }
    return 1;
}

void fn_80048058(void) {

}

s32 stageCheckBehindFlag(Fn48764Ctx *arg0, s32 arg1) {
    extern char *stageCamCObj;
    f32 buf[16];
    s32 var_r31;
    char *p;

    var_r31 = 0;
    if (arg1 < 0) {
        return 0;
    }
    eobj_setup_matrix((EObj *)arg0->ents[arg1].obj);
    p = arg0->ents[arg1].obj + 0x44;
    PSMTXConcat(stageCamCObj + 0x54, p, &buf[3]);
    if (buf[14] >= 0.0f) {
        var_r31 = 1;
    }
    if (var_r31 != 0) {
        *(u32 *)arg0 |= 2;
    } else {
        *(u32 *)arg0 &= ~2;
    }
    return var_r31;
}

s32 stageCheckBehind(Fn48764Ctx *arg0, s32 arg1) {
    extern void HSD_JObjSetFlagsAll(void *, s32);
    extern void HSD_JObjClearFlagsAll(void *, s32);
    extern char *stageCamCObj;
    f32 buf[16];
    s32 var_r30;
    EObj *o;
    char *p;

    var_r30 = 0;
    if (arg1 < 0) {
        return 0;
    }
    if ((o = (EObj *)arg0->ents[arg1].obj) != NULL) {
        if (eobj_check2(o)) {
            HSD_JObjSetupMatrixSub(o);
        }
    }
    p = arg0->ents[arg1].obj + 0x44;
    PSMTXConcat(stageCamCObj + 0x54, p, &buf[3]);
    if (buf[14] >= 0.0f) {
        var_r30 = 1;
    }
    if (var_r30 != 0) {
        HSD_JObjSetFlagsAll(arg0->ents[arg1].obj, 0x10);
    } else {
        HSD_JObjClearFlagsAll(arg0->ents[arg1].obj, 0x10);
    }
    return var_r30;
}

static inline void normalizeVec(Vec474AC *v) {
    f32 len = PSVECMag(v);
    if (0.0f != len) {
        len = 1.0f / len;
        v->x *= len;
        v->y *= len;
        v->z *= len;
    }
}

static inline void subVec80048284(Vec474AC *dst, Vec474AC *a, Vec474AC *b) {
    dst->x = a->x - b->x;
    dst->y = a->y - b->y;
    dst->z = a->z - b->z;
}

static inline f32 *getObjMtx(char *obj) {
    return (f32 *)(obj + 0x44);
}

static inline void getObjPos(char *obj, Vec474AC *pos) {
    f32 *mtx = getObjMtx(obj);
    pos->x = mtx[3];
    pos->y = mtx[7];
    pos->z = mtx[11];
}

static inline void getCamPosArray(f32 *v) {
    u8 *stage = *(u8 **)((u8 *)&gameWork + 0x664);
    u8 **pp = (u8 **)(stage + 0x2C);
    v[0] = *(f32 *)((u8 *)cam_pos_slot(pp) + 0xC);
    v[1] = 0.0f;
    v[2] = *(f32 *)((u8 *)cam_pos_slot(pp) + 0x2C);
}

static inline s32 getDirAngle(f32 *dir) {
    extern s32 vecGetYaw(void *);
    return ((-vecGetYaw(dir) + 0x4000) << 16) >> 16;
}

static inline s32 angle_diff(s32 a, s32 b) {
    s32 d = ((a - b) << 16) >> 16;
    return __abs(d);
}

s32 stageCheckAngleFlag(Fn48764Ctx *arg0, s32 arg1, s32 arg2) {
    extern char *stageCamCObj;
    extern s32 stageCamAngle;
    f32 m[3][4];
    f32 pos[3];
    f32 cam[3];
    s32 var_r30;
    s32 angle;
    f32 *mtx;

    var_r30 = 0;
    if (arg1 < 0) {
        return 0;
    }
    eobj_setup_matrix((EObj *)arg0->ents[arg1].obj);
    mtx = getObjMtx(arg0->ents[arg1].obj);
    PSMTXConcat(stageCamCObj + 0x54, mtx, m);
    if (m[2][3] >= 0.0f) {
        var_r30 = 1;
    }
    if (var_r30 == 0) {
        getObjPos(arg0->ents[arg1].obj, (Vec474AC *)pos);
        if (0.0f == pos[0] && 0.0f == pos[1] && 0.0f == pos[2]) {
            return var_r30;
        }
        getCamPosArray(cam);
        subVec80048284((Vec474AC *)pos, (Vec474AC *)pos, (Vec474AC *)cam);
        normalizeVec((Vec474AC *)pos);
        angle = getDirAngle(pos);
        if (angle_diff(angle, stageCamAngle) < arg2) {
            var_r30 = 1;
        }
    }
    if (var_r30 != 0) {
        *(u32 *)arg0 |= 2;
    } else {
        *(u32 *)arg0 &= ~2;
    }
    return var_r30;
}

s32 stageCheckAngle(Fn48764Ctx *arg0, s32 arg1, s32 arg2) {
    extern void HSD_JObjSetFlagsAll(void *, s32);
    extern void HSD_JObjClearFlagsAll(void *, s32);
    extern char *stageCamCObj;
    extern s32 stageCamAngle;
    f32 m[3][4];
    f32 pos[3];
    f32 cam[3];
    s32 var_r30;
    s32 angle;
    f32 *mtx;

    var_r30 = 0;
    if (arg1 < 0) {
        return 0;
    }
    eobj_setup_matrix((EObj *)arg0->ents[arg1].obj);
    mtx = getObjMtx(arg0->ents[arg1].obj);
    PSMTXConcat(stageCamCObj + 0x54, mtx, m);
    if (m[2][3] >= 0.0f) {
        var_r30 = 1;
    }
    if (var_r30 == 0) {
        getObjPos(arg0->ents[arg1].obj, (Vec474AC *)pos);
        if (0.0f == pos[0] && 0.0f == pos[1] && 0.0f == pos[2]) {
            return var_r30;
        }
        getCamPosArray(cam);
        subVec80048284((Vec474AC *)pos, (Vec474AC *)pos, (Vec474AC *)cam);
        normalizeVec((Vec474AC *)pos);
        angle = getDirAngle(pos);
        if (angle_diff(angle, stageCamAngle) < arg2) {
            var_r30 = 1;
        }
    }
    if (var_r30 != 0) {
        HSD_JObjSetFlagsAll(arg0->ents[arg1].obj, 0x10);
    } else {
        HSD_JObjClearFlagsAll(arg0->ents[arg1].obj, 0x10);
    }
    return var_r30;
}

s32 stageCheckDir(Fn48764Ctx *arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern void HSD_JObjSetFlagsAll(void *, s32);
    extern void HSD_JObjClearFlagsAll(void *, s32);
    extern s32 stageCamAngle;
    s32 var_r30 = 0;
    EObj *o;

    if (arg1 < 0) {
        return 0;
    }
    if ((o = (EObj *)arg0->ents[arg1].obj) != NULL) {
        if (eobj_check2(o)) {
            HSD_JObjSetupMatrixSub(o);
        }
    }
    if (angle_diff(((arg2 + 0x4000) << 16) >> 16, stageCamAngle) < arg3) {
        var_r30 = 1;
    }
    if (var_r30 != 0) {
        HSD_JObjSetFlagsAll(arg0->ents[arg1].obj, 0x10);
    } else {
        HSD_JObjClearFlagsAll(arg0->ents[arg1].obj, 0x10);
    }
    return var_r30;
}

s32 stageCheckWall(Fn48764Ctx *arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern void HSD_JObjSetFlagsAll(void *, s32);
    extern void HSD_JObjClearFlagsAll(void *, s32);
    extern char *stageCamCObj;
    extern s32 stageCamAngle;
    extern f32 stageFighterDepth;
    extern s32 vecGetYaw(void *);
    f32 m[3][4];
    f32 limit;
    f32 pos[3];
    f32 cam[3];
    s32 var_r30;
    s32 var_r29;
    s32 angle;
    s32 diff;
    f32 *mtx;

    var_r30 = 0;
    var_r29 = 0;
    if (arg1 < 0) {
        return 0;
    }
    eobj_setup_matrix((EObj *)arg0->ents[arg1].obj);
    mtx = getObjMtx(arg0->ents[arg1].obj);
    PSMTXConcat(stageCamCObj + 0x54, mtx, m);
    if (m[2][3] >= 0.0f) {
        var_r30 = 1;
    }
    if (var_r30 == 0) {
        if (arg3 & 0x10) {
            getObjPos(arg0->ents[arg1].obj, (Vec474AC *)pos);
            if (0.0f == pos[0] && 0.0f == pos[1] && 0.0f == pos[2]) {
                return 0;
            }
            getCamPosArray(cam);
            subVec80048284((Vec474AC *)pos, (Vec474AC *)pos, (Vec474AC *)cam);
            normalizeVec((Vec474AC *)pos);
            angle = ((-vecGetYaw(pos) + 0x4000) << 16) >> 16;
        } else {
            pos[0] = getObjMtx(arg0->ents[arg1].obj)[2];
            pos[1] = getObjMtx(arg0->ents[arg1].obj)[6];
            pos[2] = getObjMtx(arg0->ents[arg1].obj)[10];
            angle = ((-vecGetYaw(pos) - 0x4000) << 16) >> 16;
        }
        diff = angle_diff(angle, stageCamAngle);
        if (diff < arg2) {
            var_r29 = 1;
        }
        if (!(arg3 & 1)) {
            limit = stageFighterDepth - 10.0f;
            if (m[2][3] < limit) {
                var_r29 = 0;
            }
        }
    }
    if (var_r30 != 0 || var_r29 != 0) {
        HSD_JObjSetFlagsAll(arg0->ents[arg1].obj, 0x10);
        if (!(arg3 & 1)) {
            arg0->ents[arg1].flags |= 0x10000;
        }
    } else {
        HSD_JObjClearFlagsAll(arg0->ents[arg1].obj, 0x10);
        if (!(arg3 & 1)) {
            arg0->ents[arg1].flags |= 0x20000;
        }
    }
    return var_r29;
}

void stageCheckValues(Obj48BA8 *obj) {
    s32 i;
    for (i = 0; i < obj->count38; i++) {
        STAGE_REPORT(obj->ents3C[i].flags);
        STAGE_REPORT(obj->ents3C[i].unk4);
    }
    for (i = 0; i < obj->count40; i++) {
        STAGE_REPORT(obj->ents44[i].maxDamage);
    }
}
