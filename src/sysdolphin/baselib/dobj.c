/* 0x801391C8-0x801398E0. File name from an assert. */
#include "common.h"

extern void HSD_AObjInterpretAnim();
extern void HSD_DObjAnimAll();
extern void __assert(void *, int, void *);
extern void __assert(void *, int, void *);
extern void HSD_Panic(void *, s32, void *);
extern void OSReport(const char *, ...);
extern void __assert(void *, int, void *);
void __assert(void *, int, void *);
extern void HSD_Panic(void *, s32, void *);
typedef struct Obj80139708 {
    void **vt;
    struct Obj80139708 *next;
} Obj80139708;
typedef struct Node80139708 {
    char pad[8];
    Obj80139708 *obj;
    Obj80139708 *list;
} Node80139708;
extern char lbl_801A53A0[];
extern char lbl_801A7620[];
void HSD_AObjRemove(void *);
void HSD_DObjSetCurrent(s32 arg0) {
    extern s32 lbl_801FFE4C;
    lbl_801FFE4C = arg0;
}

void HSD_DObjSetFlags(void *arg0, s32 arg1) {
    if (arg0 != NULL) {
        M2C_FIELD(arg0, s32 *, 0x14) |= arg1;
    }
}

void HSD_DObjClearFlags(void *arg0, s32 arg1) {
    if (arg0 != NULL) {
        M2C_FIELD(arg0, s32 *, 0x14) &= ~arg1;
    }
}

void HSD_DObjAddAnimAll(void *a, void *b, void *c) {
    void HSD_PObjAddAnimAll(s32, s32);
    void HSD_MObjAddAnim(s32, void *);
    void *p;
    void *q;
    void *r;
    if (a == NULL) {
        return;
    }
    for (p = a, q = b, r = c; p != NULL; p = M2C_FIELD(p, void **, 4), q = (q != NULL) ? M2C_FIELD(q, void **, 0) : NULL, r = (r != NULL) ? M2C_FIELD(r, void **, 0) : NULL) {
        if (p != NULL) {
            HSD_PObjAddAnimAll(M2C_FIELD(p, s32 *, 0xC), r != NULL ? M2C_FIELD(r, s32 *, 4) : 0);
            HSD_MObjAddAnim(M2C_FIELD(p, s32 *, 8), q);
        }
    }
}

void HSD_DObjReqAnimAllByFlags(void *a, s32 arg1, f32 farg0) {
    void HSD_PObjReqAnimAllByFlags(s32, s32, f32);
    void HSD_MObjReqAnimByFlags(s32, s32, f32);
    void *p;
    if (a == NULL) {
        return;
    }
    for (p = a; p != NULL; p = M2C_FIELD(p, void **, 4)) {
        if (p != NULL) {
            HSD_PObjReqAnimAllByFlags(M2C_FIELD(p, s32 *, 0xC), arg1, farg0);
            HSD_MObjReqAnimByFlags(M2C_FIELD(p, s32 *, 8), arg1, farg0);
        }
    }
}

void HSD_DObjAnimAll(void *arg0) {
    extern void HSD_AObjInterpretAnim(s32, void *, s32);
    extern void HSD_PObjAnimAll(void *);
    extern void HSD_MObjAnim(void *);
    void *p;
    if (arg0 != NULL) {
        for (p = arg0; p != NULL; p = ((void **)p)[1]) {
            if (p != NULL) {
                HSD_AObjInterpretAnim(((s32 *)p)[4], p, ((s32 *)((void **)p)[0])[0x44 / 4]);
                HSD_PObjAnimAll(((void **)p)[3]);
                HSD_MObjAnim(((void **)p)[2]);
            }
        }
    }
}

typedef struct DObjMObj {
    void *class_info;
    u32 rendermode;
} DObjMObj;

typedef struct DObj {
    void *class_info;
    struct DObj *next;
    DObjMObj *mobj;
    void *pobj;
    void *aobj;
    u32 flags;
} DObj;

static inline void DObjModifyFlags(DObj *dobj, u32 flags, u32 mask) {
    if (dobj != NULL) {
        dobj->flags = (dobj->flags & ~mask) | (flags & mask);
    }
}

s32 DObjLoad(u8 *arg0, u8 *arg1) {
    extern void OSReport(const char *, ...);
    extern void HSD_Panic(void *, s32, void *);
    extern void **HSD_DObjLoadDesc(void **);
    extern void **HSD_MObjLoadDesc(void **);
    extern void **HSD_PObjLoadDesc(void **);
    extern char lbl_801A53E8[];
    extern M2C_UNK lbl_801FF030;
    extern M2C_UNK lbl_801FF038;
    u32 *obj;
    *(void ***)(arg0 + 4) = HSD_DObjLoadDesc(*(void ***)(arg1 + 4));
    *(void ***)(arg0 + 8) = HSD_MObjLoadDesc(*(void ***)(arg1 + 8));
    *(void ***)(arg0 + 0xC) = HSD_PObjLoadDesc(*(void ***)(arg1 + 0xC));
    obj = *(u32 **)(arg0 + 8);
    if (obj != NULL) {
        switch (obj[1] & 0x60000000) {
        case 0:
            if (arg0 != NULL) {
                *(u32 *)(arg0 + 0x14) = (*(u32 *)(arg0 + 0x14) & 0xFFFFFFF1) | 2;
            }
            break;
        case 0x40000000:
            if (arg0 != NULL) {
                *(u32 *)(arg0 + 0x14) = (*(u32 *)(arg0 + 0x14) & 0xFFFFFFF1) | 8;
            }
            break;
        case 0x60000000:
            if (arg0 != NULL) {
                *(u32 *)(arg0 + 0x14) = (*(u32 *)(arg0 + 0x14) & 0xFFFFFFF1) | 4;
            }
            break;
        default:
            OSReport(lbl_801A53E8);
            HSD_Panic(&lbl_801FF030, 0x13F, &lbl_801FF038);
            break;
        }
    }
    return 0;
}

void **HSD_DObjLoadDesc(void **arg0) {
    extern u32 hsdSearchClassInfo();
    extern void **hsdNew();
    extern void **HSD_DObjAlloc();
    extern M2C_UNK __assert(M2C_UNK *, M2C_UNK, M2C_UNK *);
    extern M2C_UNK lbl_801FF030;
    extern M2C_UNK lbl_801FF03C;
    void **var_r31;

    if (arg0 == NULL) {
        return NULL;
    }
    if ((*arg0 == NULL) || (hsdSearchClassInfo(*arg0) == 0U)) {
        var_r31 = HSD_DObjAlloc();
    } else {
        var_r31 = hsdNew();
        if (var_r31 == NULL) {
            __assert(&lbl_801FF030, 0x181, &lbl_801FF03C);
        }
    }
    ((void (*)(void *, void *))((void **)*var_r31)[0x40 / 4])(var_r31, arg0);
    return var_r31;
}

void HSD_DObjRemoveAll(void **arg0) {
    void **next;
    while (arg0 != NULL) {
        next = (void **) arg0[1];
        if (arg0 != NULL) {
            ((void (*)(void *))((void **)arg0[0])[0x30 / 4])(arg0);
            ((void (*)(void *))((void **)arg0[0])[0x34 / 4])(arg0);
        }
        arg0 = next;
    }
}

void *HSD_DObjAlloc(void) {
    extern void *hsdNew();
    extern M2C_UNK __assert(M2C_UNK *, M2C_UNK, M2C_UNK *);
    extern char lbl_801A53A0[];
    extern M2C_UNK lbl_801FF030;
    extern M2C_UNK lbl_801FF03C;
    extern char *lbl_801FFE48;
    void *var_r31;

    var_r31 = hsdNew(lbl_801FFE48 ? lbl_801FFE48 : lbl_801A53A0);
    if (var_r31 == NULL) {
        __assert(&lbl_801FF030, 0x214, &lbl_801FF03C);
    }
    return var_r31;
}

void HSD_DObjResolveRefsAll(void **arg0, void **arg1) {
    extern void HSD_PObjResolveRefsAll();
    while (arg0 != NULL && arg1 != NULL) {
        if (arg0 != NULL && arg1 != NULL) {
            HSD_PObjResolveRefsAll(arg0[3], arg1[3]);
        }
        arg0 = (void **) arg0[1];
        arg1 = (void **) arg1[1];
    }
}

void fn_80139688(void *arg0, s32 *arg1, s32 *arg2) {
    extern void fn_80147018(s32, s32 *, s32 *);
    s32 sp18;
    s32 sp14;
    s32 a = 0;
    s32 b = 0;
    while (arg0 != NULL) {
        fn_80147018(M2C_FIELD(arg0, s32 *, 0xC), &sp18, &sp14);
        arg0 = M2C_FIELD(arg0, void **, 4);
        a += sp18;
        b += sp14;
    }
    if (arg1 != NULL) {
        *arg1 = a;
    }
    if (arg2 != NULL) {
        *arg2 = b;
    }
}

extern char lbl_801A53A0[];
extern char lbl_801A7620[];
extern u32 lbl_801FFE48;
void hsdInitClassInfo(void *, void *, void *, void *, int, int);
void HSD_MObjRemove(void **);
void HSD_PObjRemoveAll(void *);
void HSD_AObjRemove(void *);
void HSD_MObjSetCurrent(s32);
s32 DObjLoad(u8 *, u8 *);
void HSD_DObjDisp(void *self, int a, int b, u32 c);
void DObjRelease(void *self);
void DObjAmnesia(u32 self);
void HSD_DObjDisp(void *arg, int a, int b, u32 c) {
    Node80139708 *self = arg;
    Obj80139708 *p;
    u32 flag;
    HSD_MObjSetCurrent((s32)self->obj);
    flag = c & 0x4000000;
    if (flag == 0) {
        (*(void (**)(void *, u32))((char *)self->obj->vt + 0x3C))(self->obj, c);
    }
    p = self->list;
    while (p != 0) {
        (*(void (**)(void *, int, int, u32))((char *)p->vt + 0x3C))(p, a, b, c);
        p = p->next;
    }
    if (flag == 0) {
        (*(void (**)(void *, u32))((char *)self->obj->vt + 0x50))(self->obj, c);
    }
    HSD_MObjSetCurrent(0);
}

void DObjRelease(void *self) {
    HSD_MObjRemove(*(void ***)((char *)self + 8));
    HSD_PObjRemoveAll(*(void **)((char *)self + 0xC));
    HSD_AObjRemove(*(void **)((char *)self + 0x10));
    (*(void (**)(void *))(*(char **)(lbl_801A53A0 + 0x14) + 0x30))(self);
}

extern char lbl_801A53A0[];
extern u32 lbl_801FFE48;
void HSD_DObjDisp(void *self, int a, int b, u32 c);
void DObjRelease(void *self);
void DObjAmnesia(u32 self);
void DObjAmnesia(u32 self) {
    if (self == lbl_801FFE48) {
        lbl_801FFE48 = 0;
    }
    (*(void (**)(u32))(*(char **)(lbl_801A53A0 + 0x14) + 0x38))(self);
}

void DObjInfoInit(void) {
    hsdInitClassInfo(lbl_801A53A0, lbl_801A7620, lbl_801A53A0 + 0xFC, lbl_801A53A0 + 0x114, 0x48, 0x18);
    *(void **)(lbl_801A53A0 + 0x30) = DObjRelease;
    *(void **)(lbl_801A53A0 + 0x38) = DObjAmnesia;
    *(void **)(lbl_801A53A0 + 0x3C) = HSD_DObjDisp;
    *(void **)(lbl_801A53A0 + 0x40) = DObjLoad;
}
