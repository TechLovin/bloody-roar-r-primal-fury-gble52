/* 0x8013DFC0-0x8013F4C8. File name from an assert. */
#include "common.h"

extern void HSD_AObjInterpretAnim();
void hsdFreeMemPiece(void *, int);
typedef struct TexInfo { u32 unk0; u32 unk4; s32 unk8; u16 unkC; } TexInfo;
typedef struct DrawInfo { u32 unk0; u16 unk4; u16 unk6; s32 unk8; u32 unkC; f32 unk10; f32 unk14; } DrawInfo;
typedef struct MatInfo { s32 unk0; f32 unk4; u8 unk8; u8 unk9; s32 unkC; } MatInfo;
typedef struct DrawNode { u8 pad0[8]; struct DrawNode *next; s32 unkC; u8 pad10[0x30]; s32 unk40; s32 unk44; u8 pad48[0xC]; s32 unk54; DrawInfo *unk58; TexInfo *unk5C; MatInfo *unk60; u8 pad64[8]; TexInfo **unk6C; u8 unk70; } DrawNode;
extern void __assert(void *, int, void *);
extern void __assert(void *, int, void *);
typedef struct { u8 b[12]; f32 f; } FnE0C8A;
typedef struct { u8 pad[0xC]; FnE0C8A *a; u8 *b; } FnE0C8Obj;
extern void __assert(void *, int, void *);
extern s32 HSD_AObjLoadDesc(s32);
typedef struct N8013A6DC { u8 pad0[8]; struct N8013A6DC *next; s32 fC; s32 f10; s32 f14; u8 pad18[0x4C - 0x18]; u32 f4C; u8 pad50[0xA4 - 0x50]; s32 fA4; } N8013A6DC;
typedef struct N8013EFDC { u8 pad0[8]; struct N8013EFDC *next; u8 pad0C[0x58 - 0xC]; u32 f58; } N8013EFDC;
typedef struct { s32 x0; s32 x4; s32 x8; f32 xC; f32 x10; } B8013EFDC;
typedef struct { void **vt; u32 flags; N8013EFDC *list; B8013EFDC *blk; s32 x10; } O8013EFDC;
void __assert(void *, int, void *);
extern void *memcpy(void *, const void *, u32);
extern char lbl_801A7620[];
void hsdFreeMemPiece(void *, int);
void HSD_AObjRemove(void *);

void **HSD_TObjLoadDesc(void **arg0);
typedef struct N8013EE44 {
    char pad0[8];
    struct N8013EE44 *next;
    char pad1[0x4C];
    u32 unk58;
} N8013EE44;
typedef struct MObj8013EE44 {
    void **vt;
    u32 rendermode;
    N8013EE44 *tobj;
    void *mat;
    void *pe;
    void *aobj;
    void *tevdesc;
    void *texp;
} MObj8013EE44;
s32 HSD_TObjAssignResources(void *);
s32 HSD_TExpCompile(void *, void *, void *);
void HSD_TExpFreeTevDesc(void *);
void *HSD_TExpFreeList(void *, int, int);
typedef struct List8013F2B8 {
    char pad[8];
    struct List8013F2B8 *next;
} List8013F2B8;
typedef struct Node8013A978 {
    char pad0[8];
    struct Node8013A978 *next;
    s32 fC;
    char pad10[0x3C];
    u32 f4C;
    char pad50[0x54];
    s32 fA4;
} Node8013A978;
extern char lbl_801A7620[];
void hsdInitClassInfo(void *, void *, void *, void *, int, int);
void HSD_MObjRemove(void **);
void HSD_AObjRemove(void *);
void HSD_MObjSetCurrent(s32);
void HSD_MObjRemove(void **);
void HSD_MObjSetCurrent(s32);
void HSD_TObjAddAnimAll(s32 arg0, s32 arg1);
void HSD_TObjReqAnimAllByFlags(s32 a, s32 b, f32 farg0);
void HSD_TObjAnimAll(void *arg0);

void **HSD_TObjLoadDesc(void **arg0);
void HSD_TObjSetupTextureCoordGen(N8013A6DC *p);
void HSD_TObjSetupVolatileTev(Node8013A978 *node);
s32 HSD_TObjAssignResources(void *arg0);
void HSD_TObjSetup(DrawNode *node);
void HSD_TObjRemoveAll(void *arg0);
void hsdFreeMemPiece(void *, int);
void HSD_AObjRemove(void *);
void HSD_SetupRenderModeWithCustomPE(s32 arg0, s32 arg1);
void HSD_SetMaterialColor(s32 *arg0, s32 *arg1, s32 *arg2, f32 farg0);
void HSD_SetMaterialShininess(f32 farg0);
void HSD_StateInitTev(void);
void HSD_MObjSetCurrent(s32 arg0) {
    extern s32 lbl_801FFEC4;
    lbl_801FFEC4 = arg0;
}

s32 fn_8013DFC8(void *arg0) {
    if (arg0 != NULL) {
        return M2C_FIELD(arg0, s32 *, 4);
    }
    return 0;
}

typedef struct Obj8013DFF8 {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    void *unk14;
} Obj8013DFF8;
void HSD_AObjRemove();
s32 HSD_AObjLoadDesc(s32);
void HSD_TObjAddAnimAll(s32, s32);
void HSD_AObjReqAnim(void *, f32);
void HSD_TObjReqAnimAllByFlags(s32, s32, f32);
void HSD_MObjSetFlags(void *arg0, s32 arg1) {
    if (arg0 != NULL) {
        M2C_FIELD(arg0, s32 *, 4) |= arg1;
    }
}

void HSD_MObjAddAnim(Obj8013DFF8 *arg0, Obj8013DFF8 *arg1) {
    if (arg0 != NULL && arg1 != NULL) {
        if (arg0->unk14 != NULL) {
            HSD_AObjRemove(arg0->unk14);
        }
        arg0->unk14 = (void *) HSD_AObjLoadDesc(arg1->unk4);
        HSD_TObjAddAnimAll(arg0->unk8, arg1->unk8);
    }
}

void HSD_MObjReqAnimByFlags(void *arg0, s32 arg1, f32 arg2) {
    if (arg0 != NULL) {
        if (arg1 & 4) {
            HSD_AObjReqAnim(M2C_FIELD(arg0, void **, 0x14), arg2);
        }
        HSD_TObjReqAnimAllByFlags(M2C_FIELD(arg0, s32 *, 8), arg1, arg2);
    }
}

void MObjUpdateFunc(FnE0C8Obj *obj, u32 idx, f32 *val) {
    if (obj == NULL) return;
    switch (idx) {
    case 1: obj->a->b[0] = 255.0 * *val; break;
    case 2: obj->a->b[1] = 255.0 * *val; break;
    case 3: obj->a->b[2] = 255.0 * *val; break;
    case 4: obj->a->b[4] = 255.0 * *val; break;
    case 5: obj->a->b[5] = 255.0 * *val; break;
    case 6: obj->a->b[6] = 255.0 * *val; break;
    case 10: obj->a->f = 1.0f - *val; break;
    case 7: obj->a->b[8] = 255.0 * *val; break;
    case 8: obj->a->b[9] = 255.0 * *val; break;
    case 9: obj->a->b[10] = 255.0 * *val; break;
    case 11: if (obj->b != NULL) obj->b[1] = 255.0 * *val; break;
    case 12: if (obj->b != NULL) obj->b[2] = 255.0 * *val; break;
    case 13: if (obj->b != NULL) obj->b[3] = 255.0 * *val; break;
    case 0: break;
    }
}

void HSD_MObjAnim(void *arg0) {
    M2C_UNK HSD_TObjAnimAll(s32);
    M2C_UNK HSD_AObjInterpretAnim(s32, void *, s32);
    if (arg0 != NULL) {
        HSD_AObjInterpretAnim(M2C_FIELD(arg0, s32 *, 0x14), arg0, M2C_FIELD(M2C_FIELD(arg0, void **, 0), s32 *, 0x4C));
        HSD_TObjAnimAll(M2C_FIELD(arg0, s32 *, 8));
    }
}

s32 MObjLoad(s32* arg0, s32* arg1) {
    extern s32 HSD_TObjLoadDesc(s32);
    extern s32 HSD_MaterialAlloc(void);
    extern void *hsdAllocMemPiece(int);
    arg0[1] = arg1[1];
    arg0[2] = HSD_TObjLoadDesc(arg1[2]);
    arg0[3] = HSD_MaterialAlloc();
    memcpy((void*)arg0[3], (void*)arg1[3], 0x14);
    arg0[1] |= 0x1000;
    if ((u32)arg1[5] != 0) {
        arg0[4] = (s32)hsdAllocMemPiece(0xC);
        memcpy((void*)arg0[4], (void*)arg1[5], 0xC);
    }
    arg0[5] = 0;
    return 0;
}

void **HSD_MObjLoadDesc(void **arg0) {
    extern u32 hsdSearchClassInfo();
    extern void **hsdNew();
    extern void **HSD_MObjAlloc();
    extern void HSD_MObjCompileTev(void *);
    extern void __assert(void *, int, void *);
    extern char lbl_801FF098;
    extern char lbl_801FF0A0;
    void **var_r31;

    if (arg0 != NULL) {
        if ((*arg0 == NULL) || (hsdSearchClassInfo(*arg0) == 0U)) {
            var_r31 = HSD_MObjAlloc();
        } else {
            var_r31 = hsdNew();
            if (var_r31 == NULL) {
                __assert(&lbl_801FF098, 0x15D, &lbl_801FF0A0);
            }
        }
        ((void (*)(void *, void *))((void **)*var_r31)[0x40 / 4])(var_r31, arg0);
        HSD_MObjCompileTev(var_r31);
        return var_r31;
    }
    return NULL;
}

s32 MObjMakeTExp(char *a, char *list, s32 *err) {
    extern int HSD_TExpTev(s32 *);
    extern void HSD_TExpOrder(int, void *, int);
    extern int HSD_TExpCnst(void *, int, int, s32 *);
    extern void HSD_TExpColorOp(int, int, int, int, int);
    extern void HSD_TExpAlphaOp(int, int, int, int, int);
    extern void HSD_TExpColorIn(int, int, int, int, int, int, int, int, int);
    extern void HSD_TExpAlphaIn(int, int, int, int, int, int, int, int, int);
    extern int HSD_TExpGetType(int);
    extern void __assert(void *, int, void *);
    extern char lbl_801FF098, lbl_801FF0A5, lbl_801FF0A8;
    int sp2C, sp28, sp24, sp20;
    int pad;
    char *p;
    int v;
    u32 t;
    int mode;
    int h;
    char *obj;
    int flags;
    int kind;
    obj = 0;
    flags = 0;
    if (err == 0) {
        __assert(&lbl_801FF098, 0x173, &lbl_801FF0A8);
    }
    *err = 0;
    for (p = list; p != 0; p = *(char **)(p + 8)) {
        if ((*(u32 *)(p + 0x4C) & 0xF) == 4) obj = p;
    }
    mode = *(u32 *)(a + 4) & 3;
    if (mode == 0) mode = 1;
    kind = *(u32 *)(a + 4) & 0x6000;
    if (kind == 0) kind = mode << 13;
    h = HSD_TExpTev(err);
    if (*(u32 *)(a + 4) & 4) {
        switch (mode) {
        case 2:
            HSD_TExpColorOp(h, 0, 0, 0, 1);
            HSD_TExpColorIn(h, 7, 0, 7, 0, 7, 0, 8, 0);
            break;
        default:
            v = HSD_TExpCnst(*(char **)(a + 0xC) + 4, 1, 0, err);
            HSD_TExpColorOp(h, 0, 0, 0, 1);
            HSD_TExpColorIn(h, 7, 0, 7, 0, 7, 0, 1, v);
            break;
        }
        switch (kind) {
        case 0x4000:
            v = HSD_TExpCnst(&lbl_801FF0A5, 6, 0, err);
            HSD_TExpAlphaOp(h, 0, 0, 0, 1);
            HSD_TExpAlphaIn(h, 7, 0, 7, 0, 7, 0, 6, v);
            break;
        default:
            v = HSD_TExpCnst(*(char **)(a + 0xC) + 0xC, 6, 3, err);
            HSD_TExpAlphaOp(h, 0, 0, 0, 1);
            HSD_TExpAlphaIn(h, 7, 0, 7, 0, 7, 0, 6, v);
            break;
        }
    } else {
        switch (mode) {
        case 1:
            v = HSD_TExpCnst(*(char **)(a + 0xC) + 4, 1, 0, err);
            HSD_TExpColorOp(h, 0, 0, 0, 1);
            HSD_TExpColorIn(h, 7, 0, 7, 0, 7, 0, 1, v);
            break;
        case 2:
            HSD_TExpOrder(h, obj, 4);
            HSD_TExpColorOp(h, 0, 0, 0, 1);
            HSD_TExpColorIn(h, 7, 0, 7, 0, 7, 0, 1, obj != 0 ? -1 : -2);
            break;
        default:
            v = HSD_TExpCnst(*(char **)(a + 0xC) + 4, 1, 0, err);
            HSD_TExpOrder(h, obj, 4);
            HSD_TExpColorOp(h, 0, 0, 0, 1);
            HSD_TExpColorIn(h, 1, obj != 0 ? -1 : -2, 7, 0, 7, 0, 1, v);
            break;
        }
        switch (kind) {
        case 0x2000:
            v = HSD_TExpCnst(*(char **)(a + 0xC) + 0xC, 6, 3, err);
            HSD_TExpAlphaOp(h, 0, 0, 0, 1);
            HSD_TExpAlphaIn(h, 7, 0, 7, 0, 7, 0, 6, v);
            break;
        case 0x4000:
            HSD_TExpOrder(h, obj, 4);
            HSD_TExpAlphaOp(h, 0, 0, 0, 1);
            HSD_TExpAlphaIn(h, 7, 0, 7, 0, 7, 0, 5, -2);
            break;
        default:
            v = HSD_TExpCnst(*(char **)(a + 0xC) + 0xC, 6, 3, err);
            HSD_TExpOrder(h, obj, 4);
            HSD_TExpAlphaOp(h, 0, 0, 0, 1);
            HSD_TExpAlphaIn(h, 7, 0, 5, -2, 6, v, 7, 0);
            break;
        }
    }
    sp2C = h;
    sp20 = h;
    for (p = list; p != 0; p = *(char **)(p + 8)) {
        if ((*(u32 *)(p + 0x4C) & 0x50) && *(int *)(p + 0xC) != 0xFF) {
            (*(void (**)(char *, int, int, int *, int *, s32 *))(*(int *)p + 0x44))(p, 0x50, 0, &sp2C, &sp20, err);
        }
    }
    flags |= 0x50;
    if (*(u32 *)(a + 4) & 4) {
        t = kind & 0x4000;
        if (t) {
            h = HSD_TExpTev(err);
            HSD_TExpOrder(h, 0, 5);
            HSD_TExpColorOp(h, 0, 0, 0, 1);
            HSD_TExpColorIn(h, 7, 0, 7, 0, 7, 0, 1, sp2C);
            HSD_TExpAlphaOp(h, 0, 0, 0, 1);
            HSD_TExpAlphaIn(h, 5, sp20, 7, 0, 5, -2, 7, 0);
            sp2C = h;
            sp20 = h;
        }
        h = HSD_TExpTev(err);
        if (obj != 0) {
            HSD_TExpOrder(h, obj, 4);
            HSD_TExpColorOp(h, 0, 0, 0, 1);
            HSD_TExpColorIn(h, 7, 0, 1, sp2C, 1, -1, 7, 0);
        } else {
            HSD_TExpOrder(h, 0, 4);
            HSD_TExpColorOp(h, 0, 0, 0, 1);
            HSD_TExpColorIn(h, 7, 0, 1, sp2C, 1, -2, 7, 0);
        }
        sp2C = h;
        if (t) {
            HSD_TExpAlphaOp(h, 0, 0, 0, 1);
            HSD_TExpAlphaIn(h, 7, 0, 5, sp20, 5, -2, 7, 0);
        } else {
            HSD_TExpAlphaOp(h, 0, 0, 0, 1);
            HSD_TExpAlphaIn(h, 5, sp20, 7, 0, 5, -2, 7, 0);
        }
        sp20 = h;
    }
    if (*(u32 *)(a + 4) & 8) {
        v = HSD_TExpCnst(*(char **)(a + 0xC) + 8, 1, 0, err);
        h = HSD_TExpTev(err);
        HSD_TExpColorOp(h, 0, 0, 0, 1);
        HSD_TExpColorIn(h, 7, 0, 7, 0, 7, 0, 1, v);
        sp28 = h;
        for (p = list; p != 0; p = *(char **)(p + 8)) {
            if ((*(u32 *)(p + 0x4C) & 0x20) && *(int *)(p + 0xC) != 0xFF) {
                (*(void (**)(char *, int, int, int *, int *, s32 *))(*(int *)p + 0x44))(p, 0x20, flags, &sp28, &sp20, err);
            }
        }
        flags |= 0x20;
        h = HSD_TExpTev(err);
        HSD_TExpOrder(h, 0, 5);
        HSD_TExpColorOp(h, 0, 0, 0, 1);
        HSD_TExpColorIn(h, 7, 0, 1, sp28, 1, -2, 7, 0);
        sp28 = h;
        h = HSD_TExpTev(err);
        HSD_TExpColorOp(h, 0, 0, 0, 1);
        HSD_TExpColorIn(h, 1, sp28, 7, 0, 7, 0, 1, sp2C);
        sp2C = h;
    }
    sp24 = sp2C;
    for (p = list; p != 0; p = *(char **)(p + 8)) {
        if ((*(u32 *)(p + 0x4C) & 0x80) && *(int *)(p + 0xC) != 0xFF) {
            (*(void (**)(char *, int, int, int *, int *, s32 *))(*(int *)p + 0x44))(p, 0x80, flags, &sp24, &sp20, err);
        }
    }
    if ((u32)sp24 != (u32)sp20 || HSD_TExpGetType(sp24) != 1 || HSD_TExpGetType(sp20) != 1) {
        h = HSD_TExpTev(err);
        HSD_TExpColorOp(h, 0, 0, 0, 1);
        HSD_TExpColorIn(h, 7, 0, 7, 0, 7, 0, 1, sp24);
        HSD_TExpAlphaOp(h, 0, 0, 0, 1);
        HSD_TExpAlphaIn(h, 7, 0, 7, 0, 7, 0, 5, sp20);
        return h;
    }
    return sp24;
}

void HSD_MObjCompileTev(void *self) {
    extern s32 lbl_801FFEC8;
    extern N8013EE44 *lbl_801FFECC;
    N8013EE44 **link = 0;
    char *p = self;
    N8013EE44 *head;
    void *r;
    if (p != 0) {
        void *tevdesc;
        void *texp;
        tevdesc = *(void **)(p + 0x18);
        if (tevdesc != 0) {
            HSD_TExpFreeTevDesc(tevdesc);
            *(u32 *)(p + 0x18) = 0;
        }
        texp = *(void **)(p + 0x1C);
        if (texp != 0) {
            HSD_TExpFreeList(texp, 7, 1);
            *(u32 *)(p + 0x1C) = 0;
        }
        head = *(N8013EE44 **)(p + 8);
        if ((*(u32 *)(p + 4) & 0x4000000) && lbl_801FFECC != 0) {
            link = &head;
            while (*link != 0) {
                link = &(*link)->next;
            }
            *link = lbl_801FFECC;
        }
        if ((*(u32 *)(p + 4) & 0x1000) && *(N8013EE44 **)&lbl_801FFEC8 != 0 && (*(N8013EE44 **)&lbl_801FFEC8)->unk58 != 0) {
            (*(N8013EE44 **)&lbl_801FFEC8)->next = head;
            head = *(N8013EE44 **)&lbl_801FFEC8;
        }
        HSD_TObjAssignResources(head);
        r = (*(void *(**)(void *, void *, void *))(*(char **)p + 0x44))(p, head, p + 0x1C);
        HSD_TExpCompile(r, p + 0x18, p + 0x1C);
        if (link != 0) {
            *link = 0;
        }
    }
}

void MObjSetupTev(void *arg0, s32 arg1, s32 arg2) {
    char *p = arg0;
    M2C_UNK HSD_TObjSetupVolatileTev(s32, s32);
    M2C_UNK HSD_TExpSetupTev(u32, s32);
    extern char lbl_801A5E30[];
    extern M2C_UNK lbl_801FF098;
    if (*(u32 *)(p + 0x18) == 0U) {
        __assert(&lbl_801FF098, 0x306, lbl_801A5E30);
    }
    HSD_TExpSetupTev(*(u32 *)(p + 0x18), *(s32 *)(p + 0x1C));
    HSD_TObjSetupVolatileTev(arg1, arg2);
}

void HSD_MObjSetup(O8013EFDC *self) {
    extern void HSD_TObjSetup(N8013EFDC *);
    extern void HSD_TObjSetupTextureCoordGen(N8013EFDC *);
    extern s32 lbl_801FFEC8;
    extern List8013F2B8 *lbl_801FFECC;
    N8013EFDC *head;
    s32 v[4];
    N8013EFDC **tail;
    u32 flags;
    HSD_StateInitTev();
    flags = self->flags;
    v[1] = self->blk->x8;
    v[2] = self->blk->x4;
    v[3] = self->blk->x0;
    HSD_SetMaterialColor(&v[3], &v[2], &v[1], self->blk->xC);
    if (flags & 8) {
        HSD_SetMaterialShininess(self->blk->x10);
    }
    tail = 0;
    head = self->list;
    if ((flags & 0x04000000) && lbl_801FFECC != 0) {
        tail = &head;
        while (*tail != 0) {
            tail = &(*tail)->next;
        }
        *tail = (N8013EFDC *)lbl_801FFECC;
    }
    if ((flags & 0x1000) && (N8013EFDC *)lbl_801FFEC8 != 0 && ((N8013EFDC *)lbl_801FFEC8)->f58 != 0) {
        ((N8013EFDC *)lbl_801FFEC8)->next = head;
        head = (N8013EFDC *)lbl_801FFEC8;
    }
    HSD_TObjSetup(head);
    HSD_TObjSetupTextureCoordGen(head);
    ((void (*)(O8013EFDC *, N8013EFDC *, u32))self->vt[0x48 / 4])(self, head, flags);
    HSD_SetupRenderModeWithCustomPE(flags, self->x10);
    if (tail != 0) {
        *tail = 0;
    }
}

void HSD_MObjUnset(void) {
    M2C_UNK HSD_TObjSetup(M2C_UNK);
    HSD_TObjSetup(0);
}

void HSD_MObjRemove(void **arg0) {
    void *temp_r4;
    void *temp_r4_2;

    if (arg0 != NULL) {
        temp_r4 = *arg0;
        M2C_FIELD(temp_r4, M2C_UNK (**)(void **, void *), 0x30)(arg0, temp_r4);
        temp_r4_2 = *arg0;
        M2C_FIELD(temp_r4_2, M2C_UNK (**)(void **, void *), 0x34)(arg0, temp_r4_2);
    }
}

void *HSD_MObjAlloc(void) {
    extern void *hsdNew();
    extern void __assert(void *, int, void *);
    extern char lbl_801A5D80[];
    extern char lbl_801FF098, lbl_801FF0A0;
    extern char *lbl_801FFEC0;
    void *r = hsdNew(lbl_801FFEC0 ? lbl_801FFEC0 : lbl_801A5D80);
    if (r == NULL) {
        __assert(&lbl_801FF098, 0x432, &lbl_801FF0A0);
    }
    return r;
}

void *HSD_MaterialAlloc(void) {
    void *hsdAllocMemPiece(s32);
    extern M2C_UNK lbl_801FF098;
    extern M2C_UNK lbl_801FF0B0;
    extern f32 lbl_80201AE8;
    void *p = hsdAllocMemPiece(0x14);
    if (p == NULL) {
        __assert(&lbl_801FF098, 0x44E, &lbl_801FF0B0);
    }
    memset(p, 0, 0x14);
    *(f32 *)((char *)p + 0xC) = lbl_80201AE8;
    return p;
}

void HSD_MObjAddShadowTexture(void *arg0) {
    M2C_UNK __assert(M2C_UNK *, M2C_UNK, M2C_UNK *);
    extern M2C_UNK lbl_801FF098;
    extern M2C_UNK lbl_801FF0B4;
    extern void *lbl_801FFECC;
    void *p;
    if (arg0 == NULL) {
        __assert(&lbl_801FF098, 0x47D, &lbl_801FF0B4);
    }
    for (p = lbl_801FFECC; p != NULL; p = M2C_FIELD(p, void **, 8)) {
        if (p == arg0) return;
    }
    M2C_FIELD(arg0, void **, 8) = lbl_801FFECC;
    lbl_801FFECC = arg0;
}

void HSD_MObjDeleteShadowTexture(List8013F2B8 *arg0) {
    extern List8013F2B8 *lbl_801FFECC;
    List8013F2B8 **pp;
    List8013F2B8 *cur;
    if (arg0 != 0) {
        pp = &lbl_801FFECC;
        while ((cur = *pp) != 0) {
            if (cur == arg0) {
                *pp = arg0->next;
                arg0->next = 0;
                return;
            }
            pp = &cur->next;
        }
    } else {
        while (lbl_801FFECC != 0) {
            List8013F2B8 **n = &lbl_801FFECC->next;
            List8013F2B8 *t = *n;
            *n = 0;
            lbl_801FFECC = t;
        }
    }
}

extern char lbl_801A5D80[];
extern char lbl_801A7620[];
extern u32 lbl_801FFEC0;
extern s32 lbl_801FFEC8;
extern List8013F2B8 *lbl_801FFECC;
void HSD_TObjRemoveAll(void *);
void HSD_TExpFreeTevDesc(void *);
void HSD_MObjSetup(O8013EFDC *);
void HSD_MObjUnset(void);
s32 MObjLoad(s32 *, s32 *);
s32 MObjMakeTExp(char *, char *, s32 *);
void MObjSetupTev(void *, s32, s32);
void MObjUpdateFunc(FnE0C8Obj *, u32, f32 *);
void MObjRelease(void *);
void MObjAmnesia(void *);
void MObjRelease(void *self) {
    char *p = self;
    HSD_AObjRemove(*(void **)(p + 0x14));
    hsdFreeMemPiece(*(void **)(p + 0xC), 0x14);
    HSD_TObjRemoveAll(*(void **)(p + 0x8));
    if (*(void **)(p + 0x18) != 0) {
        HSD_TExpFreeTevDesc(*(void **)(p + 0x18));
    }
    if (*(void **)(p + 0x1C) != 0) {
        HSD_TExpFreeList(*(void **)(p + 0x1C), 7, 1);
    }
    if (*(void **)(p + 0x10) != 0) {
        hsdFreeMemPiece(*(void **)(p + 0x10), 0xC);
    }
    (*(void (**)(void *))(*(char **)(lbl_801A5D80 + 0x14) + 0x30))(self);
}

extern char lbl_801A5D80[];
extern char lbl_801A7620[];
extern u32 lbl_801FFEC0;
extern s32 lbl_801FFEC8;
extern List8013F2B8 *lbl_801FFECC;
void HSD_MObjSetup(O8013EFDC *);
void HSD_MObjUnset(void);
s32 MObjLoad(s32 *, s32 *);
s32 MObjMakeTExp(char *, char *, s32 *);
void MObjSetupTev(void *, s32, s32);
void MObjUpdateFunc(FnE0C8Obj *, u32, f32 *);
void MObjRelease(void *);
void MObjAmnesia(void *);
void MObjAmnesia(void *self) {
    if ((u32)self == lbl_801FFEC0) {
        lbl_801FFEC0 = 0;
    }
    if ((u32)self == (u32)lbl_801A5D80) {
        lbl_801FFEC8 = 0;
        lbl_801FFECC = 0;
    }
    (*(void (**)(void *))(*(char **)(lbl_801A5D80 + 0x14) + 0x38))(self);
}

void MObjInfoInit(void) {
    void hsdInitClassInfo(void *, void *, void *, void *, int, int);
    hsdInitClassInfo(lbl_801A5D80, lbl_801A7620, lbl_801A5D80 + 0x148, lbl_801A5D80 + 0x160, 0x54, 0x20);
    *(void **)(lbl_801A5D80 + 0x30) = MObjRelease;
    *(void **)(lbl_801A5D80 + 0x38) = MObjAmnesia;
    *(void **)(lbl_801A5D80 + 0x3C) = HSD_MObjSetup;
    *(void **)(lbl_801A5D80 + 0x50) = HSD_MObjUnset;
    *(void **)(lbl_801A5D80 + 0x40) = MObjLoad;
    *(void **)(lbl_801A5D80 + 0x44) = MObjMakeTExp;
    *(void **)(lbl_801A5D80 + 0x48) = MObjSetupTev;
    *(void **)(lbl_801A5D80 + 0x4C) = MObjUpdateFunc;
}
