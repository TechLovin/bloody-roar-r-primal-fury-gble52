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
    s32 x4;
    u8 x8;
    u8 x9;
    u8 padA[2];
    s32 xC;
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
extern void *lbl_801FFFD4;
extern u8 *lbl_801FFFE4;
extern u64 __shr2u(u64, s32);
typedef struct LNode { struct LNode *next; u8 val; } LNode;
void HSD_ObjAllocInit(void *, int, int);
void HSD_LObjSetupInit(u8 *arg0);
void lobjSetCurrentAll(void *arg0);
s32 HSD_CObjGetCurrent(void);
void HSD_JObjDispAll(N14C1B8 *arg0, void *arg1, s32 arg2, s32 arg3);
void HSD_ObjAllocInit(void *arg0, int arg1, int arg2);
s32 HSD_MemAlloc(s32 arg0);
extern Fl161 lbl_801FC338[];
extern u8 lbl_801FC30C[];
extern Nd161 *lbl_801FFFF8;
void HSD_GObjProc_RemoveProc(Nd161 *n);
void HSD_GObjFree(N163 *n);
void gobjMovePLink(s32 arg0, Q568 *n, u8 idx, u8 pri, Q568 *ref);
extern N163 **lbl_801FFFEC;
void HSD_GObj_RunProcs(void) {
    extern u8 lbl_801FFFC8;
    extern s32 lbl_801FFFDC;
    extern Nd388 *lbl_801FFFF0;
    extern s32 lbl_801FFFF4;
    extern s32 lbl_801FFFFC;
    extern Nd388 **lbl_80200000;
    extern void gobjMovePLink(s32, s32, u8, u8, s32);
#define FL ((Fl388 *)lbl_801FC338)
    s32 i;
    Nd388 *n;

    lbl_801FFFFC++;
    if (lbl_801FFFFC > 2) {
        lbl_801FFFFC = 0;
    }
    for (i = 0; i <= (s32)(&lbl_801FFFC8)[2]; i++) {
        lbl_801FFFF4 = i;
        for (n = lbl_80200000[i]; n != NULL; n = lbl_801FFFF0) {
            lbl_801FFFF0 = n->next;
            if (n->stamp != lbl_801FFFFC) {
                n->stamp = lbl_801FFFFC;
                if (!n->f0 && !n->f1) {
                    lbl_801FFFDC = n->arg;
                    lbl_801FFFF8 = (Nd161 *)n;
                    n->fn(n->arg);
                    lbl_801FFFF0 = n->next;
                    if (*(u32 *)FL != 0) {
                        FL->a = 1;
                        if (FL->b) {
                            HSD_GObjFree((void *)n->arg);
                        } else {
                            if (FL->d) {
                                gobjMovePLink(FL->x4, n->arg, FL->x8, FL->x9, FL->xC);
                            }
                            if (FL->c) {
                                HSD_GObjProc_RemoveProc((void *)n);
                            }
                        }
                        *(u32 *)FL = 0;
                    }
                    lbl_801FFFDC = 0;
                    lbl_801FFFF8 = NULL;
                }
            }
        }
    }
#undef FL
}

extern s32 lbl_801A7DA0[];
s32 gobjGetRenderPass(s32 arg0) {
    return lbl_801A7DA0[arg0];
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
                    o = *(Node8016360C **)(lbl_801FFFE4 + off);
                    while (o != NULL) {
                        if (o->cb != NULL) {
                            old = lbl_801FFFD4;
                            lbl_801FFFD4 = o;
                            o->cb(o, i);
                            lbl_801FFFD4 = old;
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
    extern M2C_UNK lbl_801FFFC8;
    extern Node8016360C *lbl_801FFFD8;
    extern u8 *lbl_801FFFE4;
    Node8016360C *temp_r31;
    Node8016360C *var_r30;
    Node8016360C **p;

    p = (Node8016360C **) lbl_801FFFE4 + M2C_FIELD(&lbl_801FFFC8, u8 *, 1);
    var_r30 = *++p;
    for (; var_r30 != NULL; var_r30 = var_r30->next) {
        if (var_r30->cb != NULL) {
            temp_r31 = lbl_801FFFD8;
            lbl_801FFFD8 = var_r30;
            var_r30->cb(var_r30, 0);
            lbl_801FFFD8 = temp_r31;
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
extern void *lbl_801FFFD4;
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
    extern char lbl_801A7DC0[];
    extern u8 lbl_80200008;
    extern u8 lbl_80200009;
    extern u8 lbl_8020000A;
    extern u8 lbl_8020000B;
    u8 v;

    v = gobjAddObjTable(arg0, lbl_801A7DC0);
    lbl_8020000B = v++;
    lbl_8020000A = v++;
    lbl_80200009 = v++;
    lbl_80200008 = v;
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
    extern L163Pair lbl_801FFFC8;
    extern u32 *lbl_801FFFD0;
    extern s32 lbl_801FFFD8, lbl_801FFFDC, lbl_801FFFFC;
    extern s32 *lbl_801FFFE0, *lbl_801FFFE8, *lbl_80200000, *lbl_80200004;
    extern u8 lbl_801FC2E0[], lbl_801FC30C[];
    s32 i, n;
    L163Node *p;
    gobjInitObjKinds((s32)cfg);
    lbl_801FFFC8 = *(L163Pair *)cfg;
    lbl_801FFFEC = (N163 **)HSD_MemAlloc((cfg->a + 1) * 4);
    lbl_801FFFE8 = (s32 *)HSD_MemAlloc((cfg->a + 1) * 4);
    for (i = 0; i < cfg->a + 1; i++) {
        lbl_801FFFEC[i] = (N163 *)(lbl_801FFFE8[i] = 0);
    }
    lbl_801FFFE4 = (u8 *)HSD_MemAlloc((cfg->b + 2) * 4);
    lbl_801FFFE0 = (s32 *)HSD_MemAlloc((cfg->b + 2) * 4);
    for (i = 0; i < cfg->b + 2; i++) {
        ((s32 *)lbl_801FFFE4)[i] = lbl_801FFFE0[i] = 0;
    }
    lbl_80200000 = (s32 *)HSD_MemAlloc((cfg->c + 1) * 4);
    for (i = 0; i < cfg->c + 1; i++) {
        lbl_80200000[i] = 0;
    }
    lbl_80200004 = (s32 *)HSD_MemAlloc((cfg->a + 1) * ((cfg->c + 1) * 4));
    for (i = 0; i < (cfg->c + 1) * (cfg->a + 1); i++) {
        lbl_80200004[i] = 0;
    }
    HSD_ObjAllocInit(lbl_801FC2E0, 0x38, 4);
    HSD_ObjAllocInit(lbl_801FC30C, 0x18, 4);
    n = 0;
    for (p = cfg->list; p != NULL; p = p->next) {
        n += p->cnt;
    }
    if (n != 0) {
        lbl_801FFFD0 = (u32 *)HSD_MemAlloc(n * 4);
        n = 0;
        for (p = cfg->list; p != NULL; p = p->next) {
            for (i = 0; i < p->cnt; i++, n++) {
                lbl_801FFFD0[n] = p->vals[i];
            }
        }
    } else {
        lbl_801FFFD0 = 0;
    }
    lbl_801FFFFC = 0;
    lbl_801FFFDC = 0;
    lbl_801FFFF8 = 0;
    *(s32 *)lbl_801FC338 = 0;
    lbl_801FFFD8 = 0;
    lbl_801FFFD4 = 0;
}
#pragma pop
