/* 0x80165028-0x80166074. File name from an assert. */
#include "common.h"
#include "sysdolphin/baselib/debug.h"
#include "sysdolphin/baselib/generator.h"
#include "sysdolphin/baselib/jobj.h"
#include "sysdolphin/baselib/particle.h"
#include "sysdolphin/baselib/psappsrt.h"
#include "sysdolphin/baselib/psinterpret.h"
#include "sysdolphin/baselib/pslist.h"
#include "dolphin/os.h"

/* The particle banks: reference numbers, texture groups, form groups and command lists of each. */
s32 *psRefBanks[64];
s32 psTexGroupCounts[64];
HSD_psTexGroup **psTexBanks[64];
HSD_psFormGroup **psFormBanks[64];
s32 psCmdCounts[64];
HSD_psCmdList **psCmdBanks[64];
HSD_JObj *psPointJObjs[8];

u16 psParticleCount;
u16 psGeneratorCount;
u16 psAppSRTCount;
u16 psParticlePeak;
u16 psGeneratorPeak;
u16 psAppSRTPeak;
s32 (**psCallbackTable)(HSD_Particle *);

void psInitDataBankLoad(s32 bank, PsCmdFile *file, s32 *tex, s32 *refs, s32 *forms) {
    if (forms != NULL && *forms != *tex) {
        OSPanic("particle.c", 0x56, "illigal form data (strange number of group)\n");
    }
    psRefBanks[bank] = refs;
    psTexGroupCounts[bank] = *tex;
    psTexBanks[bank] = (HSD_psTexGroup **)(tex + 1);
    if (forms != NULL) {
        psFormBanks[bank] = (HSD_psFormGroup **)(forms + 1);
    } else {
        psFormBanks[bank] = NULL;
    }
    switch (file->version) {
    case 0:
        psCmdCounts[bank] = file->u.all.count;
        psCmdBanks[bank] = file->u.all.lists;
        break;
    case 0x40: case 0x41: case 0x42: case 0x43: {
        s32 first = file->u.part.first;
        psCmdCounts[bank] = file->u.part.count + first;
        psCmdBanks[bank] = file->u.part.lists - first;
        break;
    }
    default:
        OSPanic("particle.c", 0x74, "psInitDataBanks: unknown version\n");
        break;
    }
}

void psInitDataBankLocate(PsCmdFile *file, s32 *tex, s32 *forms) {
    s32 start;
    u32 *e;
    s32 n;
    s32 i;
    u32 j;
    u32 *p;
    s32 end;
    HSD_psCmdList **tbl;
    HSD_psTexGroup **ents;
    u32 palette;

    switch (file->version) {
    case 0:
        tbl = file->u.all.lists;
        end = file->u.all.count;
        start = 0;
        for (i = 0; i < end; i++) {
            ((u32 *) file)[i + 2] += (u32) file;
        }
        break;
    case 0x40:
    case 0x41:
    case 0x42:
    case 0x43:
        start = file->u.part.first;
        end = file->u.part.count + start;
        tbl = file->u.part.lists - start;
        for (i = 0; i < file->u.part.count; i++) {
            s32 *q = (s32 *) file + i;
            if (q[3] != 0) {
                q[3] += (s32) file;
            }
        }
        break;
    }
    for (i = start; i < end; i++) {
        if (tbl[i] != NULL) {
            tbl[i]->kind &= 0xF1FFFFFF;
            tbl[i]->kind |= 0x08000000;
        }
    }
    n = tex[0];
    ents = (HSD_psTexGroup **)(tex + 1);
    for (i = 1; i <= n; i++) {
        if (tex[i] != 0) {
            tex[i] += (s32)tex;
        }
    }
    for (i = 0; i < n; i++) {
        if (ents[i] != NULL) {
            for (j = 0; j < ents[i]->num; j++) {
                e = (u32 *) &ents[i]->texTable[j];
                if (*e != 0) {
                    *e += (u32)tex;
                }
            }
            if ((u32) ents[i]->fmt == GX_TF_C4 || (u32) ents[i]->fmt - GX_TF_C8 <= 1) { /* GX_TF_C4, C8 and C14X2; as three comparisons it does not match */
                if (ents[i]->palflag & 1) {
                    j = ents[i]->num;
                    palette = (u32) ents[i]->texTable[j];
                    if (palette != 0) {
                        ents[i]->texTable[j] = (void *) (palette + (u32)tex);
                    }
                } else if (ents[i]->palnum != 0) {
                    for (j = ents[i]->num; j < ents[i]->num + ents[i]->palnum; j++) {
                        e = (u32 *) &ents[i]->texTable[j];
                        if (*e != 0) {
                            *e += (u32)tex;
                        }
                    }
                } else {
                    for (j = ents[i]->num; j < ents[i]->num * 2; j++) {
                        e = (u32 *) &ents[i]->texTable[j];
                        if (*e != 0) {
                            *e += (u32)tex;
                        }
                    }
                }
            }
        }
    }
    if (forms != 0) {
        for (i = 1; i <= n; i++) {
            if (forms[i] != 0) {
                forms[i] += (s32)forms;
                p = (u32 *)forms[i];
                for (j = 0; j < p[0]; j++) {
                    if (p[j + 1] != 0) {
                        p[j + 1] += (u32)forms;
                    }
                }
            }
        }
    }
}

void psInitDataBank(s32 bank, PsCmdFile *file, s32 *tex, s32 *refs, s32 *forms) {
    if (bank < 0x40) {
        psInitDataBankLocate(file, tex, forms);
        psInitDataBankLoad(bank, file, tex, refs, forms);
    }
}

void psInit(s32 n) {
    int i;
    int j;

    psInitParticleList(n);
    psParticlePeak = psParticleCount = 0;
    for (i = 0; i < 64; i++) {
        psCmdCounts[i] = 0;
        psTexGroupCounts[i] = 0;
        psCmdBanks[i] = NULL;
        psTexBanks[i] = NULL;
        psFormBanks[i] = NULL;
        psRefBanks[i] = NULL;
    }
    psCallbackTable = NULL;
    for (j = 0; j < 8; j++) {
        psPointJObjs[j] = NULL;
    }
}

void psExit(void) {
    int i;

    psKillAllParticles();
    psKillAllGenerators();
    psFreeParticleList();
    for (i = 0; i < 64; i++) {
        psCmdCounts[i] = 0;
        psTexGroupCounts[i] = 0;
        psCmdBanks[i] = NULL;
        psTexBanks[i] = NULL;
        psFormBanks[i] = NULL;
        psRefBanks[i] = NULL;
    }
    psClearTargetJObjs();
}

HSD_Particle *psGenerateParticle0(HSD_Particle *prev, s32 linkNo, s32 bank, s32 a3, s32 a4, u8 *cmdList, s32 a6, s32 a7, f32 f0, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5, f32 f6, f32 f7, f32 f8, HSD_Generator *gp, s32 flag) {
    HSD_Particle *pp = psAllocParticle(prev, linkNo);
    if (pp == NULL) {
        return NULL;
    }
    if (gp != NULL) {
        pp->idnum = gp->idnum;
    } else {
        pp->idnum = psGetNewIDNum();
    }
    pp->appsrt = NULL;
    if (gp != NULL && gp->appsrt != NULL) {
        psAttachParticleAppSRT(pp, gp->appsrt);
    }
    pp->bank = bank;
    pp->linkNo = linkNo;
    pp->kind = a3;
    pp->texGroup = a4;
    pp->pos.x = f0;
    pp->pos.y = f1;
    pp->pos.z = f2;
    pp->vel.x = f3;
    pp->vel.y = f4;
    pp->vel.z = f5;
    pp->size = f6;
    pp->grav = f7;
    pp->fric = f8;
    pp->life = a6 + 1;
    pp->cmdList = cmdList;
    pp->cmdMarkPtr = 0;
    pp->cmdPtr = 0;
    if (a7 != 0) {
        pp->kind |= 0x10;
    }
    pp->cmdWait = (cmdList != NULL) ? 1 : 0;
    pp->poseNum = 0;
    pp->palNum = 0xFF;
    pp->primCol.a = 0xFF;
    pp->primCol.b = 0xFF;
    pp->primCol.g = 0xFF;
    pp->primCol.r = 0xFF;
    pp->envCol.a = 0;
    pp->envCol.b = 0;
    pp->envCol.g = 0;
    pp->envCol.r = 0;
    pp->envColCount = 0;
    pp->primColCount = 0;
    pp->sizeCount = 0;
    pp->envColRemain = 0;
    pp->primColRemain = 0;
    pp->aCmpMode = 0x33;
    pp->aCmpParam1 = 1;
    pp->aCmpParam2 = 0xFF;
    pp->aCmpRemain = 0;
    pp->aCmpCount = 0;
    pp->rotateCount = 0;
    pp->rotate = pp->rotateTarget = 0.0f;
    pp->gen = gp;
    if (gp != NULL) {
        gp->numChild++;
    }
    pp->pJObjOfs = 0;
    pp->matColRemain = 0;
    pp->matColCount = 0;
    pp->matRGB = 0xFF;
    pp->matA = 0xFF;
    pp->ambColRemain = 0;
    pp->ambColCount = 0;
    pp->ambRGB = 0xFF;
    pp->ambA = 0xFF;
    pp->trail = 1.0f;
    pp->userdata = NULL;
    if (gp != NULL && gp->userfunc != NULL && gp->userfunc->create != NULL) {
        gp->userfunc->create(pp);
    }
    pp->callback = NULL;
    if (flag != 0) {
        psInterpretParticle(pp, 0);
    }
    return pp;
}

HSD_Particle *psStartParticleSub(HSD_Particle *prev, s32 linkNo, s32 bank, s32 id, s32 flag) {
    HSD_psCmdList *cmd;
    HSD_psTexGroup *group;
    s32 palflag;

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
        palflag = group->palflag;
    } else {
        palflag = 0;
    }
    return psGenerateParticle0(prev, linkNo, bank, cmd->kind, cmd->texGroup, cmd->cmdList, cmd->life, palflag,
                               0.0f, 0.0f, 0.0f, cmd->vx, cmd->vy, cmd->vz, cmd->size, cmd->grav, cmd->fric,
                               NULL, flag);
}

void psEmitParticle(s32 a0, s32 a1, s32 a2, s32 a3, u8 *cmdList, s32 a5, s32 a6, HSD_Generator *gp, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5, f32 f6, f32 f7, f32 f8, f32 f) {
    psGenerateParticle0(NULL, a0, a1, a2, a3, cmdList, a5, a6, f1, f2, f3, f4, f5, f6, f7, f8, f, gp, 1);
}

HSD_Particle *psStartParticle(s32 linkNo, s32 bank, s32 id) {
    return psStartParticleSub(NULL, linkNo, bank, id, 1);
}

void psKillParticle(HSD_Particle *pp) {
    HSD_Particle *prev = NULL;
    HSD_Particle *cur;
    for (cur = psGetParticleList(pp->linkNo); cur != NULL; prev = cur, cur = cur->next) {
        if (cur == pp) {
            if (pp->gen != NULL) {
                pp->gen->numChild--;
            }
            if (pp->appsrt != NULL) {
                psRemoveParticleAppSRT(pp);
            }
            psClearPointJObj(cur);
            psRemoveParticle(cur, prev);
            if (pp->gen != NULL && pp->gen->userfunc != NULL && pp->gen->userfunc->destroy != NULL) {
                pp->gen->userfunc->destroy(pp);
            }
            return;
        }
    }
}

void psKillAllParticles(void) {
    HSD_Particle *next;
    HSD_Particle *pp;
    int i;
    int pad[2]; /* needs 8 more bytes of frame here; cause unknown */
    for (i = 0; i < 16; i++) {
        pp = psGetParticleList(i);
        while (pp != NULL) {
            next = pp->next;
            psKillParticle(pp);
            pp = next;
        }
    }
}

void psSetPointJObj(s32 idx, HSD_JObj *jobj) {
    s32 i;
    if (idx < 0 || idx > 8) {
        return;
    }
    if (idx != 0) {
        if (psPointJObjs[idx - 1] != jobj) {
            if (psPointJObjs[idx - 1] != NULL) {
                HSD_JObjUnref(jobj);
            }
            psPointJObjs[idx - 1] = jobj;
            ref_INC(jobj);
        }
    } else {
        for (i = 0; i < 8; i++) {
            if (psPointJObjs[i] == jobj) {
                HSD_JObjUnref(psPointJObjs[i]);
                psPointJObjs[i] = NULL;
            }
        }
    }
}

void psSetTargetJObj(HSD_JObj *jobj, s32 idx) {
    s32 i;
    if (idx < 0 || idx > 8) {
        return;
    }
    for (i = 0; i < 8; i++) {
        if (psPointJObjs[i] == jobj) {
            HSD_JObjUnref(psPointJObjs[i]);
            psPointJObjs[i] = NULL;
        }
    }
    if (idx != 0) {
        psPointJObjs[idx - 1] = jobj;
        ref_INC(jobj);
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

void psClearPointJObj(HSD_Particle *pp) {
    u32 flags = pp->kind;
    if (flags & 0x8000) {
        HSD_JObj **slot = &psPointJObjs[(flags >> 12) & 7];
        if (*slot != NULL) {
            HSD_JObjUnref(*slot);
            *slot = NULL;
        }
    }
}
