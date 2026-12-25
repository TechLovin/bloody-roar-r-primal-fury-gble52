/* 0x8017050C-0x801708F0. File name as in Melee's sysdolphin, whose compiled functions are identical (docs/library_functions.tsv). */
#include "common.h"

extern s32 HSD_MemAlloc(s32);
extern u16 psAppSRTCount;
extern void *psAppSRTFree;
typedef struct PoolObj {
    struct PoolObj *next;
    s32 gp;
    f32 transX, transY, transZ, rotX, rotY, rotZ, unk20, scaleX, scaleY, scaleZ;
    u8 unk30;
    u8 unk31;
    s16 refs;
    u8 pad34[0x68];
    s32 freefunc;
    s16 idnum;
    u8 unkA2;
} PoolObj;
typedef struct RcObj RcObj;

struct RcObj {
    RcObj *next;
    RcObj *unk4;
    u8 pad8[0x2A];
    u16 refs;
    u8 pad34[0x20];
    RcObj *appsrt;
    u8 pad58[0x34];
    RcObj *unk8C;
    u8 pad90[0xC];
    void (*dtor)(RcObj *);
};
void HSD_Free(void *);
typedef struct PoolNode {
    char pad0[4];
    struct PoolNode *unk4;
    int unk8;
    int unkC;
} PoolNode;
void HSD_Free(void *);
void HSD_Free(void *arg0);
s32 HSD_MemAlloc(s32 arg0);

extern void HSD_Free(void *);
s32 psRemoveGeneratorSRT(struct RcObj *);
extern u16 psAppSRTPeak;
extern u16 psAppSRTSize;
s32 psInitAppSRT(s32 arg0, s32 arg1) {
    s32 n = 0;
    PoolObj *p;
    psAppSRTCount = 0;
    psAppSRTPeak = 0;
    psAppSRTSize = arg1;
    psAppSRTFree = NULL;
    while (n < arg0) {
        p = (PoolObj *)HSD_MemAlloc(arg1);
        if (p == NULL) {
            return n;
        }
        memset(p, 0, arg1);
        n++;
        p->next = psAppSRTFree;
        psAppSRTFree = p;
    }
    return n;
}

void psFreeAppSRT(void) {
    PoolObj *p = psAppSRTFree;
    while (p != NULL) {
        PoolObj *next = p->next;
        HSD_Free(p);
        p = next;
    }
    psAppSRTFree = NULL;
}

PoolObj *psAddGeneratorAppSRT(s8 arg0, s16 arg1) {
    PoolObj *p;
    f32 v;
    if (psAppSRTFree == NULL) {
        psAppSRTFree = (void *)HSD_MemAlloc(psAppSRTSize);
        if (psAppSRTFree != NULL) {
            memset(psAppSRTFree, 0, psAppSRTSize);
        }
    }
    p = psAppSRTFree;
    if (p != NULL) {
        psAppSRTFree = p->next;
        p->next = NULL;
        p->refs = 1;
        p->unk31 = 0;
        p->unk30 = arg0;
        v = 0.0f;
        p->transX = p->transY = p->transZ = v;
        p->rotX = p->rotY = p->rotZ = v;
        p->scaleX = p->scaleY = p->scaleZ = 1.0f;
        p->freefunc = 0;
        p->unkA2 = 0;
        p->gp = 0;
        p->idnum = arg1;
        psAppSRTCount += 1;
        if (psAppSRTCount > psAppSRTPeak) {
            psAppSRTPeak = psAppSRTCount;
        }
    }
    return p;
}

void psAddGeneratorAppSRT_begin(void *arg0, s32 arg1) {
    s32 psAddGeneratorAppSRT(s32, u16);
    M2C_FIELD(arg0, s32 *, 0x54) = psAddGeneratorAppSRT(arg1, M2C_FIELD(arg0, u16 *, 0x1C));
}

extern u16 psAppSRTCount;
extern void *psAppSRTFree;
s32 psAttachParticleAppSRT(RcObj *arg0, RcObj *arg1) {
    if ((arg1 == NULL) || (arg0 == NULL) || (arg0->unk8C != NULL)) {
        return -1;
    }
    arg0->unk8C = arg1;
    return ++arg1->refs;
}

s32 psAttachGeneratorAppSRT(RcObj *arg0, RcObj *arg1) {
    if ((arg1 == NULL) || (arg0 == NULL) || (arg0->appsrt != NULL)) {
        return -1;
    }
    arg0->appsrt = arg1;
    return ++arg1->refs;
}

s32 psRemoveParticleAppSRT(RcObj *arg0) {
    RcObj *p;
    u32 r;
    if (arg0->unk8C == NULL) {
        return -1;
    }
    r = --arg0->unk8C->refs;
    if (r == 0) {
        if ((p = arg0->unk8C)->dtor != NULL) {
            p->dtor(p);
        }
        p->next = psAppSRTFree;
        psAppSRTFree = p;
        psAppSRTCount -= 1;
    }
    arg0->unk8C = NULL;
    return r;
}

s32 psRemoveGeneratorSRT(RcObj *arg0) {
    RcObj *p;
    u32 r;
    if (arg0->appsrt == NULL) {
        return -1;
    }
    if (arg0->appsrt->unk4 == arg0) {
        arg0->appsrt->unk4 = NULL;
    }
    r = --arg0->appsrt->refs;
    if (r == 0) {
        if ((p = arg0->appsrt)->dtor != NULL) {
            p->dtor(p);
        }
        p->next = psAppSRTFree;
        psAppSRTFree = p;
        psAppSRTCount -= 1;
    }
    arg0->appsrt = NULL;
    return r;
}
