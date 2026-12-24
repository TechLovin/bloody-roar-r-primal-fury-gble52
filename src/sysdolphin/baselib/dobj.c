/* 0x801391C8-0x801398E0. File name from an assert. */
#include "common.h"

extern void fn_8013F5B0();
extern void fn_80139338();
extern void fn_801615F4(void *, int, void *);
extern void fn_801615F4(void *, int, void *);
extern void fn_8016164C(void *, s32, void *);
extern void OSReport(const char *, ...);
extern void fn_801615F4(void *, int, void *);
void fn_801615F4(void *, int, void *);
extern void fn_8016164C(void *, s32, void *);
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
void fn_8013F8EC(void *);
void fn_801391C8(s32 arg0) {
    extern s32 lbl_801FFE4C;
    lbl_801FFE4C = arg0;
}

void fn_801391D0(void *arg0, s32 arg1) {
    if (arg0 != NULL) {
        M2C_FIELD(arg0, s32 *, 0x14) |= arg1;
    }
}

void fn_801391E8(void *arg0, s32 arg1) {
    if (arg0 != NULL) {
        M2C_FIELD(arg0, s32 *, 0x14) &= ~arg1;
    }
}

void fn_80139200(void *a, void *b, void *c) {
    void fn_8014683C(s32, s32);
    void fn_8013DFF8(s32, void *);
    void *p;
    void *q;
    void *r;
    if (a == NULL) {
        return;
    }
    for (p = a, q = b, r = c; p != NULL; p = M2C_FIELD(p, void **, 4), q = (q != NULL) ? M2C_FIELD(q, void **, 0) : NULL, r = (r != NULL) ? M2C_FIELD(r, void **, 0) : NULL) {
        if (p != NULL) {
            fn_8014683C(M2C_FIELD(p, s32 *, 0xC), r != NULL ? M2C_FIELD(r, s32 *, 4) : 0);
            fn_8013DFF8(M2C_FIELD(p, s32 *, 8), q);
        }
    }
}

void fn_801392B8(void *a, s32 arg1, f32 farg0) {
    void fn_801468D0(s32, s32, f32);
    void fn_8013E060(s32, s32, f32);
    void *p;
    if (a == NULL) {
        return;
    }
    for (p = a; p != NULL; p = M2C_FIELD(p, void **, 4)) {
        if (p != NULL) {
            fn_801468D0(M2C_FIELD(p, s32 *, 0xC), arg1, farg0);
            fn_8013E060(M2C_FIELD(p, s32 *, 8), arg1, farg0);
        }
    }
}

void fn_80139338(void *arg0) {
    extern void fn_8013F5B0(s32, void *, s32);
    extern void fn_80146990(void *);
    extern void fn_8013E2D8(void *);
    void *p;
    if (arg0 != NULL) {
        for (p = arg0; p != NULL; p = ((void **)p)[1]) {
            if (p != NULL) {
                fn_8013F5B0(((s32 *)p)[4], p, ((s32 *)((void **)p)[0])[0x44 / 4]);
                fn_80146990(((void **)p)[3]);
                fn_8013E2D8(((void **)p)[2]);
            }
        }
    }
}

s32 fn_801393A4(u8 *arg0, u8 *arg1) {
    extern void OSReport(const char *, ...);
    extern void fn_8016164C(void *, s32, void *);
    extern void **fn_801394B4(void **);
    extern void **fn_8013E3C0(void **);
    extern void **fn_80146C94(void **);
    extern char lbl_801A53E8[];
    extern M2C_UNK lbl_801FF030;
    extern M2C_UNK lbl_801FF038;
    u32 *obj;
    *(void ***)(arg0 + 4) = fn_801394B4(*(void ***)(arg1 + 4));
    *(void ***)(arg0 + 8) = fn_8013E3C0(*(void ***)(arg1 + 8));
    *(void ***)(arg0 + 0xC) = fn_80146C94(*(void ***)(arg1 + 0xC));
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
            fn_8016164C(&lbl_801FF030, 0x13F, &lbl_801FF038);
            break;
        }
    }
    return 0;
}

void **fn_801394B4(void **arg0) {
    extern u32 fn_8015B148();
    extern void **fn_8015B08C();
    extern void **fn_801395C0();
    extern M2C_UNK fn_801615F4(M2C_UNK *, M2C_UNK, M2C_UNK *);
    extern M2C_UNK lbl_801FF030;
    extern M2C_UNK lbl_801FF03C;
    void **var_r31;

    if (arg0 == NULL) {
        return NULL;
    }
    if ((*arg0 == NULL) || (fn_8015B148(*arg0) == 0U)) {
        var_r31 = fn_801395C0();
    } else {
        var_r31 = fn_8015B08C();
        if (var_r31 == NULL) {
            fn_801615F4(&lbl_801FF030, 0x181, &lbl_801FF03C);
        }
    }
    ((void (*)(void *, void *))((void **)*var_r31)[0x40 / 4])(var_r31, arg0);
    return var_r31;
}

void fn_8013954C(void **arg0) {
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

void *fn_801395C0(void) {
    extern void *fn_8015B08C();
    extern M2C_UNK fn_801615F4(M2C_UNK *, M2C_UNK, M2C_UNK *);
    extern char lbl_801A53A0[];
    extern M2C_UNK lbl_801FF030;
    extern M2C_UNK lbl_801FF03C;
    extern char *lbl_801FFE48;
    void *var_r31;

    var_r31 = fn_8015B08C(lbl_801FFE48 ? lbl_801FFE48 : lbl_801A53A0);
    if (var_r31 == NULL) {
        fn_801615F4(&lbl_801FF030, 0x214, &lbl_801FF03C);
    }
    return var_r31;
}

void fn_8013961C(void **arg0, void **arg1) {
    extern void fn_80146EF8();
    while (arg0 != NULL && arg1 != NULL) {
        if (arg0 != NULL && arg1 != NULL) {
            fn_80146EF8(arg0[3], arg1[3]);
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
void fn_8015A960(void *, void *, void *, void *, int, int);
void fn_8013F144(void **);
void fn_80146D2C(void *);
void fn_8013F8EC(void *);
void fn_8013DFC0(s32);
s32 fn_801393A4(u8 *, u8 *);
void fn_80139708(void *self, int a, int b, u32 c);
void fn_801397C0(void *self);
void fn_8013981C(u32 self);
void fn_80139708(void *arg, int a, int b, u32 c) {
    Node80139708 *self = arg;
    Obj80139708 *p;
    u32 flag;
    fn_8013DFC0((s32)self->obj);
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
    fn_8013DFC0(0);
}

void fn_801397C0(void *self) {
    fn_8013F144(*(void ***)((char *)self + 8));
    fn_80146D2C(*(void **)((char *)self + 0xC));
    fn_8013F8EC(*(void **)((char *)self + 0x10));
    (*(void (**)(void *))(*(char **)(lbl_801A53A0 + 0x14) + 0x30))(self);
}

extern char lbl_801A53A0[];
extern u32 lbl_801FFE48;
void fn_80139708(void *self, int a, int b, u32 c);
void fn_801397C0(void *self);
void fn_8013981C(u32 self);
void fn_8013981C(u32 self) {
    if (self == lbl_801FFE48) {
        lbl_801FFE48 = 0;
    }
    (*(void (**)(u32))(*(char **)(lbl_801A53A0 + 0x14) + 0x38))(self);
}

void fn_80139864(void) {
    fn_8015A960(lbl_801A53A0, lbl_801A7620, lbl_801A53A0 + 0xFC, lbl_801A53A0 + 0x114, 0x48, 0x18);
    *(void **)(lbl_801A53A0 + 0x30) = fn_801397C0;
    *(void **)(lbl_801A53A0 + 0x38) = fn_8013981C;
    *(void **)(lbl_801A53A0 + 0x3C) = fn_80139708;
    *(void **)(lbl_801A53A0 + 0x40) = fn_801393A4;
}
