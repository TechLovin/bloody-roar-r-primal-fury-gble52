/* sysdolphin/baselib/gobj.c: 0x80163388-0x80163B40. HAL sysdolphin. GUESS: the file name; Melee has these functions in gobj.c and two files after it. */
#include "common.h"

typedef struct P8 { u8 *a; u8 *b; s32 c, d, e, f, g; u16 h; u16 pad; s32 i, j, k; s32 t0, t1; } P8;
typedef struct L163Node { struct L163Node *next; u8 cnt; u8 pad[3]; u32 *vals; } L163Node;
typedef struct L163Pair { u32 a, b; } L163Pair;
typedef struct L163Cfg { u8 a; u8 b; u8 c; u8 d; L163Node *list; } L163Cfg;
typedef struct N14C1B8 { u8 pad0[8]; struct N14C1B8 *next; u32 padC; struct N14C1B8 *child; u32 flags; } N14C1B8;
extern s32 HSD_MemAlloc(s32);
typedef struct Nd161 Nd161;
typedef struct Ty161 Ty161;

struct Ty161 { u8 pad0[2]; u8 idx; u8 pad3[9]; Ty161 *parent; u8 pad10[8]; Nd161 *head; };
typedef struct Fl161 { u8 a:1; u8 b:1; u8 c:1; u8 rest:5; } Fl161;
typedef struct Nd388 {
    u8 pad0[4];
    struct Nd388 *next;
    u8 pad8[5];
    u8 f0:1;
    u8 f1:1;
    u8 stamp:2;
    u8 rest:4;
    u8 padE[2];
    s32 arg;
    void (*fn)(s32);
} Nd388;
typedef struct Fl388 {
    u8 a:1;
    u8 b:1;
    u8 c:1;
    u8 d:1;
    u8 rest:4;
    u8 pad1[3];
    s32 gobj;
    u8 p_link;
    u8 p_prio;
    u8 padA[2];
    s32 ref;
} Fl388;

struct Nd161 { Nd161 *next0; Nd161 *next; Nd161 *prev; u8 lvl; u8 pad2[3]; Ty161 *type; };
typedef struct Q568 {
    u16 id;
    u8 idx;
    u8 b3;
    u8 pri;
    u8 pad5[3];
    struct Q568 *next;
    struct Q568 *prev;
    u8 pad10[8];
    Nd161 *list;
} Q568;
typedef struct N163 { u16 id; u8 idx; u8 pad; struct N163 *next0; struct N163 *next; struct N163 *prev; } N163;
typedef struct Node8016360C {
    u8 pad0[0x10];
    struct Node8016360C *next;
    u8 pad14[8];
    void (*cb)(struct Node8016360C *, s32);
} Node8016360C;
extern void *gobjDrawCurrent;
extern u8 *gobjGXLinkHeads;
extern u64 __shr2u(u64, s32);
typedef struct LNode { struct LNode *next; u8 val; } LNode;
void HSD_ObjAllocInit(void *, int, int);
void HSD_LObjSetupInit(u8 *arg0);
void lobjSetCurrentAll(void *arg0);
s32 HSD_CObjGetCurrent(void);
void HSD_JObjDispAll(N14C1B8 *arg0, void *arg1, s32 arg2, s32 arg3);
void HSD_ObjAllocInit(void *arg0, int arg1, int arg2);
s32 HSD_MemAlloc(s32 arg0);
extern Fl161 gobjRunState[];
extern u8 gobjProcAllocData[];
extern Nd161 *gobjProcRunning;
void HSD_GObjProc_RemoveProc(Nd161 *n);
void HSD_GObjFree(N163 *n);
void gobjMovePLink(s32 arg0, Q568 *n, u8 idx, u8 pri, Q568 *ref);
extern N163 **gobjPLinkHeads;
void HSD_GObj_RunProcs(void) {
    extern u8 HSD_GObjLibInitData;
    extern s32 gobjProcCurrent;
    extern Nd388 *gobjProcNext;
    extern s32 gobjProcPriority;
    extern s32 gobjProcStamp;
    extern Nd388 **gobjProcHeads;
    extern void gobjMovePLink(s32, s32, u8, u8, s32);
#define FL ((Fl388 *)gobjRunState)
    s32 i;
    Nd388 *n;

    gobjProcStamp++;
    if (gobjProcStamp > 2) {
        gobjProcStamp = 0;
    }
    for (i = 0; i <= (s32)(&HSD_GObjLibInitData)[2]; i++) {
        gobjProcPriority = i;
        for (n = gobjProcHeads[i]; n != NULL; n = gobjProcNext) {
            gobjProcNext = n->next;
            if (n->stamp != gobjProcStamp) {
                n->stamp = gobjProcStamp;
                if (!n->f0 && !n->f1) {
                    gobjProcCurrent = n->arg;
                    gobjProcRunning = (Nd161 *)n;
                    n->fn(n->arg);
                    gobjProcNext = n->next;
                    if (*(u32 *)FL != 0) {
                        FL->a = 1;
                        if (FL->b) {
                            HSD_GObjFree((void *)n->arg);
                        } else {
                            if (FL->d) {
                                gobjMovePLink(FL->gobj, n->arg, FL->p_link, FL->p_prio, FL->ref);
                            }
                            if (FL->c) {
                                HSD_GObjProc_RemoveProc((void *)n);
                            }
                        }
                        *(u32 *)FL = 0;
                    }
                    gobjProcCurrent = 0;
                    gobjProcRunning = NULL;
                }
            }
        }
    }
#undef FL
}

extern s32 gobjRenderPassTable[];
s32 gobjGetRenderPass(s32 arg0) {
    return gobjRenderPassTable[arg0];
}

void gobjRunGXLinks(char *arg0, u32 arg1) {
    void *old;
    s32 off;
    s32 i;
    u64 bits;
    Node8016360C *o;

    i = 0;
    while (arg1 != 0) {
        if (arg1 & 1) {
            bits = *(u64 *)(arg0 + 0x20);
            off = 0;
            while (bits != 0) {
                if (bits & 1) {
                    o = *(Node8016360C **)(gobjGXLinkHeads + off);
                    while (o != NULL) {
                        if (o->cb != NULL) {
                            old = gobjDrawCurrent;
                            gobjDrawCurrent = o;
                            o->cb(o, i);
                            gobjDrawCurrent = old;
                        }
                        o = o->next;
                    }
                }
                off += 4;
                bits >>= 1;
            }
        }
        arg1 >>= 1;
        i++;
    }
}

void gobjRunCameras(void) {
    extern M2C_UNK HSD_GObjLibInitData;
    extern Node8016360C *gobjCameraCurrent;
    extern u8 *gobjGXLinkHeads;
    Node8016360C *temp_r31;
    Node8016360C *var_r30;
    Node8016360C **p;

    p = (Node8016360C **) gobjGXLinkHeads + M2C_FIELD(&HSD_GObjLibInitData, u8 *, 1);
    var_r30 = *++p;
    for (; var_r30 != NULL; var_r30 = var_r30->next) {
        if (var_r30->cb != NULL) {
            temp_r31 = gobjCameraCurrent;
            gobjCameraCurrent = var_r30;
            var_r30->cb(var_r30, 0);
            gobjCameraCurrent = temp_r31;
        }
    }
}

void HSD_GObj_LObjCallback(void *arg0) {
    M2C_UNK HSD_LObjSetupInit();
    M2C_UNK lobjSetCurrentAll(s32);
    lobjSetCurrentAll(M2C_FIELD(arg0, s32 *, 0x28));
    HSD_CObjGetCurrent();
    HSD_LObjSetupInit();
}

void HSD_GObj_JObjCallback(void *arg0, s32 arg1) {
    M2C_UNK HSD_JObjDispAll(s32, M2C_UNK, s32, M2C_UNK);
    s32 gobjGetRenderPass(s32);
    s32 temp_r31;

    temp_r31 = M2C_FIELD(arg0, s32 *, 0x28);
    HSD_JObjDispAll(temp_r31, 0, gobjGetRenderPass(arg1), 0);
}

extern s32 lbl_801FF3D0;
extern void *gobjDrawCurrent;
void gobjUnrefCObj(void *arg0) {
    s32 var_r0;
    u16 temp_r4;
    void *temp_r4_2;
    void *temp_r4_3;

    if (arg0 != NULL) {
        temp_r4 = M2C_FIELD(arg0, u16 *, 4);
        var_r0 = temp_r4 == 0xFFFF;
        switch (var_r0) {
        case 0:
            M2C_FIELD(arg0, u16 *, 4) = (u16) (temp_r4 - 1);
            var_r0 = temp_r4 == 0;
            break;
        default:
            break;
        }
        if ((var_r0 != 0) && (arg0 != NULL)) {
            temp_r4_2 = M2C_FIELD(arg0, void **, 0);
            M2C_FIELD(temp_r4_2, M2C_UNK (**)(void *, void *), 0x30)(arg0, temp_r4_2);
            temp_r4_3 = M2C_FIELD(arg0, void **, 0);
            M2C_FIELD(temp_r4_3, M2C_UNK (**)(void *, void *), 0x34)(arg0, temp_r4_3);
        }
    }
}

void gobjUnrefFog(void *arg0) {
    s32 var_r0;
    u16 temp_r4;
    void *temp_r4_2;
    void *temp_r4_3;

    if (arg0 != NULL) {
        temp_r4 = M2C_FIELD(arg0, u16 *, 4);
        var_r0 = temp_r4 == 0xFFFF;
        switch (var_r0) {
        case 0:
            M2C_FIELD(arg0, u16 *, 4) = (u16) (temp_r4 - 1);
            var_r0 = temp_r4 == 0;
            break;
        default:
            break;
        }
        if ((var_r0 != 0) && (arg0 != NULL)) {
            temp_r4_2 = M2C_FIELD(arg0, void **, 0);
            M2C_FIELD(temp_r4_2, M2C_UNK (**)(void *, void *), 0x30)(arg0, temp_r4_2);
            temp_r4_3 = M2C_FIELD(arg0, void **, 0);
            M2C_FIELD(temp_r4_3, M2C_UNK (**)(void *, void *), 0x34)(arg0, temp_r4_3);
        }
    }
}

void gobjInitObjKinds(s32 arg0) {
    u8 gobjAddObjTable(s32, char *);
    extern char gobjLibRemoveTable[];
    extern u8 gobjKindFog;
    extern u8 gobjKindJObj;
    extern u8 gobjKindLObj;
    extern u8 gobjKindCObj;
    u8 v;

    v = gobjAddObjTable(arg0, gobjLibRemoveTable);
    gobjKindCObj = v++;
    gobjKindLObj = v++;
    gobjKindJObj = v++;
    gobjKindFog = v;
}

s32 gobjAddObjTable(char *arg0, LNode *arg1) {
    LNode **p = (LNode **)(arg0 + 4);
    s32 sum = 0;
    while (*p != NULL) {
        sum += (*p)->val;
        p = (LNode **)*p;
    }
    *p = arg1;
    (*p)->next = NULL;
    return sum;
}

void gobjGetInitDefaults(void *arg0) {
    typedef struct { s32 a; s32 b; } P8;
    *(P8 *)arg0 = *(P8 *)&lbl_801FF3D0;
}

#pragma push
#pragma dont_inline on
void HSD_GObjInit(L163Cfg *cfg) {
    extern L163Pair HSD_GObjLibInitData;
    extern u32 *gobjRemoveFuncs;
    extern s32 gobjCameraCurrent, gobjProcCurrent, gobjProcStamp;
    extern s32 *gobjGXLinkTails, *gobjPLinkTails, *gobjProcHeads, *gobjProcLinkTable;
    extern u8 gobjAllocData[], gobjProcAllocData[];
    s32 i, n;
    L163Node *p;
    gobjInitObjKinds((s32)cfg);
    HSD_GObjLibInitData = *(L163Pair *)cfg;
    gobjPLinkHeads = (N163 **)HSD_MemAlloc((cfg->a + 1) * 4);
    gobjPLinkTails = (s32 *)HSD_MemAlloc((cfg->a + 1) * 4);
    for (i = 0; i < cfg->a + 1; i++) {
        gobjPLinkHeads[i] = (N163 *)(gobjPLinkTails[i] = 0);
    }
    gobjGXLinkHeads = (u8 *)HSD_MemAlloc((cfg->b + 2) * 4);
    gobjGXLinkTails = (s32 *)HSD_MemAlloc((cfg->b + 2) * 4);
    for (i = 0; i < cfg->b + 2; i++) {
        ((s32 *)gobjGXLinkHeads)[i] = gobjGXLinkTails[i] = 0;
    }
    gobjProcHeads = (s32 *)HSD_MemAlloc((cfg->c + 1) * 4);
    for (i = 0; i < cfg->c + 1; i++) {
        gobjProcHeads[i] = 0;
    }
    gobjProcLinkTable = (s32 *)HSD_MemAlloc((cfg->a + 1) * ((cfg->c + 1) * 4));
    for (i = 0; i < (cfg->c + 1) * (cfg->a + 1); i++) {
        gobjProcLinkTable[i] = 0;
    }
    HSD_ObjAllocInit(gobjAllocData, 0x38, 4);
    HSD_ObjAllocInit(gobjProcAllocData, 0x18, 4);
    n = 0;
    for (p = cfg->list; p != NULL; p = p->next) {
        n += p->cnt;
    }
    if (n != 0) {
        gobjRemoveFuncs = (u32 *)HSD_MemAlloc(n * 4);
        n = 0;
        for (p = cfg->list; p != NULL; p = p->next) {
            for (i = 0; i < p->cnt; i++, n++) {
                gobjRemoveFuncs[n] = p->vals[i];
            }
        }
    } else {
        gobjRemoveFuncs = 0;
    }
    gobjProcStamp = 0;
    gobjProcCurrent = 0;
    gobjProcRunning = 0;
    *(s32 *)gobjRunState = 0;
    gobjCameraCurrent = 0;
    gobjDrawCurrent = 0;
}
#pragma pop
