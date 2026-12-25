/* 0x80165028-0x80166074. File name from an assert. */
#include "common.h"
#include "sysdolphin/baselib/generator.h"

extern s32 *tbl;
typedef struct RelocEnt {
    u32 count;
    u32 type;
    u8 pad[0xC];
    u16 unk14;
    u16 unk16;
    u32 slots[1];
} RelocEnt;
typedef struct Obj801657 {
    u8 pad0[4];
    u32 kind;
    u8 u8_;
    u8 texGroup;
    u8 poseNum;
    u8 palNum;
    s16 sizeCount;
    s16 primColCount;
    s16 envColCount;
    u8 primColR, primColG, primColB, primColA, envColR, envColG, envColB, envColA;
    u16 cmdWait;
    u8 pad1C;
    u8 linkNo;
    u16 idnum;
    u32 cmdList;
    s16 cmdPtr;
    s16 cmdMarkPtr;
    s16 pad28;
    s16 life;
    f32 vx, vy, vz, grav, fric, x, y, z, size, rotate;
    s16 u54;
    u8 u56, u57, u58, u59;
    s16 u5A, u5C, u5E;
    u8 pad60[4];
    f32 u64;
    s16 u68, u6A;
    u8 pad6C[8];
    s16 u74, u76, u78;
    u8 pad7A[2];
    u8 u7C, u7D, u7E, u7F;
    f32 u80x;
    f32 u84;
    void *gen;
    s32 u8C;
    s32 u90;
    s32 u94;
} Obj801657;
typedef struct Par801657 {
    u8 pad[0x1C];
    u16 idnum;
    u8 pad1E[0x32];
    s32 numChild;
    void *appsrt;
    void (**userfunc)(void *);
} Par801657;
typedef struct RefObj { u8 pad[4]; u16 refs; } RefObj;
extern u16 psParticlePeak;
extern u16 psParticleCount;
s32 psGetParticleList(s32 arg0);
typedef struct VT58 { s32 pad0; void (*cb)(void *); } VT58;
typedef struct Own { u8 pad0[0x50]; s32 cnt; u8 pad54[4]; VT58 *vt; } Own;
typedef struct Emitter { struct Emitter *next; u8 pad4[0x19]; u8 id; u8 pad1e[0x6A]; Own *own; void *x8c; } Emitter;
void HSD_JObjUnref(void *arg0);
void __assert(void *a, int b, void *c);
extern void OSPanic(void *, int, void *, ...);

/* The particle banks: reference numbers, texture groups, form groups and command lists of each. */
s32 *lbl_801FC678[64];
s32 lbl_801FC778[64];
HSD_psTexGroup **psTexBanks[64];
void **psFormBanks[64];
s32 psCmdCounts[64];
HSD_psCmdList **psCmdBanks[64];
RefObj *psPointJObjs[8];

void psInitDataBankLoad(s32 arg0, u16 *arg1, s32 *arg2, s32 *arg3, s32 *arg4) {
    if (arg4 != NULL && *arg4 != *arg2) {
        OSPanic("particle.c", 0x56, "illigal form data (strange number of group)\n");
    }
    lbl_801FC678[arg0] = arg3;
    lbl_801FC778[arg0] = *arg2;
    psTexBanks[arg0] = (HSD_psTexGroup **)(arg2 + 1);
    if (arg4 != NULL) {
        psFormBanks[arg0] = (void **)(arg4 + 1);
    } else {
        psFormBanks[arg0] = NULL;
    }
    switch (*arg1) {
    case 0:
        psCmdCounts[arg0] = ((s32 *)arg1)[1];
        psCmdBanks[arg0] = (HSD_psCmdList **)((u8 *)arg1 + 8);
        break;
    case 0x40: case 0x41: case 0x42: case 0x43: {
        s32 a = ((s32 *)arg1)[1];
        psCmdCounts[arg0] = ((s32 *)arg1)[2] + a;
        psCmdBanks[arg0] = (HSD_psCmdList **)((u8 *)arg1 + 0xC - a * 4);
        break;
    }
    default:
        OSPanic("particle.c", 0x74, "psInitDataBanks: unknown version\n");
        break;
    }
}

void psInitDataBankLocate(u8 *arg0, s32 *arg1, s32 *arg2) {
    s32 start;
    u32 *e;
    s32 n;
    s32 i;
    u32 j;
    u32 *p;
    s32 end;
    u32 *tbl;
    RelocEnt **ents;
    u32 palette;

    switch (*(u16 *)arg0) {
    case 0:
        tbl = (u32 *)(arg0 + 8);
        end = *(s32 *)(arg0 + 4);
        start = 0;
        for (i = 0; i < end; i++) {
            ((u32 *)arg0)[i + 2] += (u32)arg0;
        }
        break;
    case 0x40:
    case 0x41:
    case 0x42:
    case 0x43:
        start = *(s32 *)(arg0 + 4);
        end = *(s32 *)(arg0 + 8) + start;
        tbl = (u32 *)(arg0 + 0xC) - start;
        for (i = 0; i < *(s32 *)(arg0 + 8); i++) {
            s32 *q = (s32 *)arg0 + i;
            if (q[3] != 0) {
                q[3] += (s32)arg0;
            }
        }
        break;
    }
    for (i = start; i < end; i++) {
        if (tbl[i] != 0) {
            *(u32 *)(tbl[i] + 8) &= 0xF1FFFFFF;
            *(u32 *)(tbl[i] + 8) |= 0x08000000;
        }
    }
    n = arg1[0];
    ents = (RelocEnt **)(arg1 + 1);
    for (i = 1; i <= n; i++) {
        if (arg1[i] != 0) {
            arg1[i] += (s32)arg1;
        }
    }
    for (i = 0; i < n; i++) {
        if (ents[i] != NULL) {
            for (j = 0; j < ents[i]->count; j++) {
                e = &ents[i]->slots[j];
                if (*e != 0) {
                    *e += (u32)arg1;
                }
            }
            if (ents[i]->type == 8 || ents[i]->type - 9 <= 1) {
                if (ents[i]->unk16 & 1) {
                    j = ents[i]->count;
                    palette = ents[i]->slots[j];
                    if (palette != 0) {
                        ents[i]->slots[j] = palette + (u32)arg1;
                    }
                } else if (ents[i]->unk14 != 0) {
                    for (j = ents[i]->count; j < ents[i]->count + ents[i]->unk14; j++) {
                        e = &ents[i]->slots[j];
                        if (*e != 0) {
                            *e += (u32)arg1;
                        }
                    }
                } else {
                    for (j = ents[i]->count; j < ents[i]->count * 2; j++) {
                        e = &ents[i]->slots[j];
                        if (*e != 0) {
                            *e += (u32)arg1;
                        }
                    }
                }
            }
        }
    }
    if (arg2 != 0) {
        for (i = 1; i <= n; i++) {
            if (arg2[i] != 0) {
                arg2[i] += (s32)arg2;
                p = (u32 *)arg2[i];
                for (j = 0; j < p[0]; j++) {
                    if (p[j + 1] != 0) {
                        p[j + 1] += (u32)arg2;
                    }
                }
            }
        }
    }
}

void psInitDataBank(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    M2C_UNK psInitDataBankLoad(s32, s32, s32, s32, s32);
    M2C_UNK psInitDataBankLocate(s32, s32, s32);
    if (arg0 < 0x40) {
        psInitDataBankLocate(arg1, arg2, arg4);
        psInitDataBankLoad(arg0, arg1, arg2, arg3, arg4);
    }
}

void psInit(s32 n) {
    extern s32 psInitParticleList(s32);
    extern s32 psCallbackTable;
    int i;
    int j;

    psInitParticleList(n);
    psParticlePeak = psParticleCount = 0;
    for (i = 0; i < 64; i++) {
        psCmdCounts[i] = 0;
        lbl_801FC778[i] = 0;
        psCmdBanks[i] = NULL;
        psTexBanks[i] = NULL;
        psFormBanks[i] = NULL;
        lbl_801FC678[i] = NULL;
    }
    psCallbackTable = 0;
    for (j = 0; j < 8; j++) {
        psPointJObjs[j] = NULL;
    }
}

void psExit(void) {
    extern void psKillAllParticles(void);
    extern void psKillAllGenerators(void);
    extern void psFreeParticleList(void);
    extern void psClearTargetJObjs(void);
    s32 pad[2];
    s32 i;
    s32 *e, *b, *f, *c, *d, *a;
    a = (s32 *)lbl_801FC678;
    psKillAllParticles();
    psKillAllGenerators();
    psFreeParticleList();
    e = (s32 *)lbl_801FC678 + 0x100; b = (s32 *)lbl_801FC678 + 0x40; f = (s32 *)lbl_801FC678 + 0x140; c = (s32 *)lbl_801FC678 + 0x80; d = (s32 *)lbl_801FC678 + 0xC0;
    for (i = 0; i < 8; i++) {
        e[0] = 0; b[0] = 0; f[0] = 0; c[0] = 0; d[0] = 0; a[0] = 0;
        e[1] = 0; b[1] = 0; f[1] = 0; c[1] = 0; d[1] = 0; a[1] = 0;
        e[2] = 0; b[2] = 0; f[2] = 0; c[2] = 0; d[2] = 0; a[2] = 0;
        e[3] = 0; b[3] = 0; f[3] = 0; c[3] = 0; d[3] = 0; a[3] = 0;
        e[4] = 0; b[4] = 0; f[4] = 0; c[4] = 0; d[4] = 0; a[4] = 0;
        e[5] = 0; b[5] = 0; f[5] = 0; c[5] = 0; d[5] = 0; a[5] = 0;
        e[6] = 0; b[6] = 0; f[6] = 0; c[6] = 0; d[6] = 0; a[6] = 0;
        e[7] = 0; b[7] = 0; f[7] = 0; c[7] = 0; d[7] = 0; a[7] = 0;
        e += 8; b += 8; f += 8; c += 8; d += 8; a += 8;
    }
    psClearTargetJObjs();
}

Obj801657 *psGenerateParticle0(void **list, s32 linkNo, s32 bank, s32 a3, s32 a4, u32 a5, s32 a6, s32 a7, f32 f0, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5, f32 f6, f32 f7, f32 f8, Par801657 *par, s32 flag) {
    extern void **psAllocParticle(void **, s32);
    extern u16 psGetNewIDNum(void);
    extern void psAttachParticleAppSRT(void *, void *);
    extern void psInterpretParticle(void *, s32);
    Obj801657 *o = (Obj801657 *)psAllocParticle(list, linkNo);
    if (o == NULL) {
        return NULL;
    }
    if (par != NULL) {
        o->idnum = par->idnum;
    } else {
        o->idnum = psGetNewIDNum();
    }
    o->u8C = 0;
    if (par != NULL && par->appsrt != NULL) {
        psAttachParticleAppSRT(o, par->appsrt);
    }
    o->u8_ = bank;
    o->linkNo = linkNo;
    o->kind = a3;
    o->texGroup = a4;
    o->x = f0;
    o->y = f1;
    o->z = f2;
    o->vx = f3;
    o->vy = f4;
    o->vz = f5;
    o->size = f6;
    o->grav = f7;
    o->fric = f8;
    o->life = a6 + 1;
    o->cmdList = a5;
    o->cmdMarkPtr = 0;
    o->cmdPtr = 0;
    if (a7 != 0) {
        o->kind |= 0x10;
    }
    o->cmdWait = (a5 != 0) ? 1 : 0;
    o->poseNum = 0;
    o->palNum = 0xFF;
    o->primColA = 0xFF;
    o->primColB = 0xFF;
    o->primColG = 0xFF;
    o->primColR = 0xFF;
    o->envColA = 0;
    o->envColB = 0;
    o->envColG = 0;
    o->envColR = 0;
    o->envColCount = 0;
    o->primColCount = 0;
    o->sizeCount = 0;
    o->u6A = 0;
    o->u68 = 0;
    o->u56 = 0x33;
    o->u57 = 1;
    o->u58 = 0xFF;
    o->u78 = 0;
    o->u54 = 0;
    o->u5E = 0;
    o->rotate = o->u64 = 0.0f;
    o->gen = par;
    if (par != NULL) {
        par->numChild = par->numChild + 1;
    }
    o->u59 = 0;
    o->u74 = 0;
    o->u5A = 0;
    o->u7C = 0xFF;
    o->u7D = 0xFF;
    o->u76 = 0;
    o->u5C = 0;
    o->u7E = 0xFF;
    o->u7F = 0xFF;
    o->u84 = 1.0f;
    o->u90 = 0;
    if (par != NULL && par->userfunc != NULL && *par->userfunc != NULL) {
        (*par->userfunc)(o);
    }
    o->u94 = 0;
    if (flag != 0) {
        psInterpretParticle(o, 0);
    }
    return o;
}

Obj801657 *psStartParticleSub(void **list, s32 linkNo, s32 bank, s32 id, s32 flag) {
    HSD_psCmdList *cmd;
    HSD_psTexGroup *group;
    s32 palnum;

    if (linkNo >= 8) {
        return NULL;
    }
    if (bank >= 64) {
        return NULL;
    }
    if (id >= psCmdCounts[bank]) {
        return NULL;
    }
    cmd = psCmdBanks[bank][id];
    if (cmd == NULL) {
        return NULL;
    }
    group = psTexBanks[bank][cmd->texGroup];
    if (group != NULL) {
        palnum = group->palnum;
    } else {
        palnum = 0;
    }
    return psGenerateParticle0(list, linkNo, bank, cmd->kind, cmd->texGroup, (u32)cmd->cmdList, cmd->life, palnum,
                               0.0f, 0.0f, 0.0f, cmd->vx, cmd->vy, cmd->vz, cmd->size, cmd->grav, cmd->fric,
                               NULL, flag);
}

void psEmitParticle(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5, f32 f6, f32 f7, f32 f8, f32 f) {
    extern void psGenerateParticle0(s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32, f32, s32, s32);
    psGenerateParticle0(0, a0, a1, a2, a3, a4, a5, a6, f1, f2, f3, f4, f5, f6, f7, f8, f, a7, 1);
}

Obj801657 *psStartParticle(s32 linkNo, s32 bank, s32 id) {
    return psStartParticleSub(NULL, linkNo, bank, id, 1);
}

void psKillParticle(Emitter *arg0) {
    extern Emitter *psGetParticleList(u8);
    extern void psClearPointJObj(void *);
    extern void psRemoveParticleAppSRT(void *);
    extern void psRemoveParticle(void *, void *);
    Emitter *prev = NULL;
    Emitter *cur;
    for (cur = psGetParticleList(arg0->id); cur != NULL; prev = cur, cur = cur->next) {
        if (cur == arg0) {
            if (arg0->own != NULL) {
                arg0->own->cnt--;
            }
            if (arg0->x8c != NULL) {
                psRemoveParticleAppSRT(arg0);
            }
            psClearPointJObj(cur);
            psRemoveParticle(cur, prev);
            if (arg0->own != NULL && arg0->own->vt != NULL && arg0->own->vt->cb != NULL) {
                arg0->own->vt->cb(arg0);
            }
            return;
        }
    }
}

void psKillAllParticles(void) {
    void **next;
    void **p;
    int i;
    int tmp[2];
    for (i = 0; i < 16; i++) {
        p = (void **)psGetParticleList(i);
        while (p != NULL) {
            next = (void **)*p;
            psKillParticle((Emitter *)p);
            p = next;
        }
    }
}

void psSetPointJObj(s32 idx, RefObj *obj) {
    s32 i;
    if (idx < 0 || idx > 8) {
        return;
    }
    if (idx != 0) {
        if (psPointJObjs[idx - 1] != obj) {
            if (psPointJObjs[idx - 1] != NULL) {
                HSD_JObjUnref(obj);
            }
            psPointJObjs[idx - 1] = obj;
            if (obj != NULL) {
                obj->refs++;
                if (obj->refs == 0xFFFF) {
                    __assert("object.h", 0x5D, "HSD_OBJ(o)->ref_count != HSD_OBJ_NOREF");
                }
            }
        }
    } else {
        for (i = 0; i < 8; i++) {
            if (psPointJObjs[i] == obj) {
                HSD_JObjUnref(psPointJObjs[i]);
                psPointJObjs[i] = NULL;
            }
        }
    }
}

void psSetTargetJObj(RefObj *obj, s32 idx) {
    s32 i;
    if (idx < 0 || idx > 8) {
        return;
    }
    for (i = 0; i < 8; i++) {
        if (psPointJObjs[i] == obj) {
            HSD_JObjUnref(psPointJObjs[i]);
            psPointJObjs[i] = NULL;
        }
    }
    if (idx != 0) {
        psPointJObjs[idx - 1] = obj;
        if (obj != NULL) {
            obj->refs++;
            if (obj->refs == 0xFFFF) {
                __assert("object.h", 0x5D, "HSD_OBJ(o)->ref_count != HSD_OBJ_NOREF");
            }
        }
    }
}

void psClearTargetJObjs(void) {
    s32 i;
    for (i = 0; i < 8; i++) {
        if (psPointJObjs[i] != NULL) {
            HSD_JObjUnref(psPointJObjs[i]);
            psPointJObjs[i] = NULL;
        }
    }
}

void psClearPointJObj(u8 *arg0) {
    u32 flags = *(u32 *)(arg0 + 4);
    if (flags & 0x8000) {
        RefObj **slot = (RefObj **)((u8 *)psPointJObjs + ((flags >> 10) & 0x1C));
        if (*slot != NULL) {
            HSD_JObjUnref(*slot);
            *slot = NULL;
        }
    }
}
