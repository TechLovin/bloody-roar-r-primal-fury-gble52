/* 0x8017050C-0x801708F0. File name as in Melee's sysdolphin, whose compiled functions are identical (docs/library_functions.tsv). */
#include "common.h"
#include "sysdolphin/baselib/memory.h"
#include "sysdolphin/baselib/particle.h"
#include "sysdolphin/baselib/psappsrt.h"


static HSD_psAppSRT *psAppSRTFree;
static u16 psAppSRTSize;

s32 psInitAppSRT(s32 num, s32 size) {
    s32 n = 0;
    HSD_psAppSRT *p;
    psAppSRTCount = 0;
    psAppSRTPeak = 0;
    psAppSRTSize = size;
    psAppSRTFree = NULL;
    while (n < num) {
        p = (HSD_psAppSRT *)HSD_MemAlloc(size);
        if (p == NULL) {
            return n;
        }
        memset(p, 0, size);
        n++;
        p->next = psAppSRTFree;
        psAppSRTFree = p;
    }
    return n;
}

void psFreeAppSRT(void) {
    HSD_psAppSRT *p = psAppSRTFree;
    while (p != NULL) {
        HSD_psAppSRT *next = p->next;
        HSD_Free(p);
        p = next;
    }
    psAppSRTFree = NULL;
}

HSD_psAppSRT *psAddGeneratorAppSRT(s32 status, u16 idnum) {
    HSD_psAppSRT *p;
    if (psAppSRTFree == NULL) {
        psAppSRTFree = (HSD_psAppSRT *) HSD_MemAlloc(psAppSRTSize);
        if (psAppSRTFree != NULL) {
            memset(psAppSRTFree, 0, psAppSRTSize);
        }
    }
    p = psAppSRTFree;
    if (p != NULL) {
        psAppSRTFree = p->next;
        p->next = NULL;
        p->usedCount = 1;
        p->frame = 0;
        p->status = status;
        p->translate.x = p->translate.y = p->translate.z = 0.0f;
        p->rot.x = p->rot.y = p->rot.z = 0.0f;
        p->scale.x = p->scale.y = p->scale.z = 1.0f;
        p->freefunc = NULL;
        p->billboard = 0;
        p->gp = NULL;
        p->idnum = idnum;
        psAppSRTCount += 1;
        if (psAppSRTCount > psAppSRTPeak) {
            psAppSRTPeak = psAppSRTCount;
        }
    }
    return p;
}

HSD_psAppSRT *psAddGeneratorAppSRT_begin(HSD_Generator *gp, s32 status) {
    gp->appsrt = psAddGeneratorAppSRT(status, gp->idnum);
}

s32 psAttachParticleAppSRT(HSD_Particle *pp, HSD_psAppSRT *srt) {
    if ((srt == NULL) || (pp == NULL) || (pp->appsrt != NULL)) {
        return -1;
    }
    pp->appsrt = srt;
    return ++srt->usedCount;
}

s32 psAttachGeneratorAppSRT(HSD_Generator *gp, HSD_psAppSRT *srt) {
    if ((srt == NULL) || (gp == NULL) || (gp->appsrt != NULL)) {
        return -1;
    }
    gp->appsrt = srt;
    return ++srt->usedCount;
}

s32 psRemoveParticleAppSRT(HSD_Particle *pp) {
    HSD_psAppSRT *p;
    u32 r;
    if (pp->appsrt == NULL) {
        return -1;
    }
    r = --pp->appsrt->usedCount;
    if (r == 0) {
        if ((p = pp->appsrt)->freefunc != NULL) {
            p->freefunc(p);
        }
        p->next = psAppSRTFree;
        psAppSRTFree = p;
        psAppSRTCount -= 1;
    }
    pp->appsrt = NULL;
    return r;
}

s32 psRemoveGeneratorSRT(HSD_Generator *gp) {
    HSD_psAppSRT *p;
    u32 r;
    if (gp->appsrt == NULL) {
        return -1;
    }
    if (gp->appsrt->gp == gp) {
        gp->appsrt->gp = NULL;
    }
    r = --gp->appsrt->usedCount;
    if (r == 0) {
        if ((p = gp->appsrt)->freefunc != NULL) {
            p->freefunc(p);
        }
        p->next = psAppSRTFree;
        psAppSRTFree = p;
        psAppSRTCount -= 1;
    }
    gp->appsrt = NULL;
    return r;
}
