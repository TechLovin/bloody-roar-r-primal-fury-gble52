/* 0x8013DFC0-0x8013F4C8. File name from an assert. */
#include "common.h"

extern void fn_8013F5B0();
void fn_8015AEB4(void *, int);
typedef struct TexInfo { u32 unk0; u32 unk4; s32 unk8; u16 unkC; } TexInfo;
typedef struct DrawInfo { u32 unk0; u16 unk4; u16 unk6; s32 unk8; u32 unkC; f32 unk10; f32 unk14; } DrawInfo;
typedef struct MatInfo { s32 unk0; f32 unk4; u8 unk8; u8 unk9; s32 unkC; } MatInfo;
typedef struct DrawNode { u8 pad0[8]; struct DrawNode *next; s32 unkC; u8 pad10[0x30]; s32 unk40; s32 unk44; u8 pad48[0xC]; s32 unk54; DrawInfo *unk58; TexInfo *unk5C; MatInfo *unk60; u8 pad64[8]; TexInfo **unk6C; u8 unk70; } DrawNode;
extern void fn_801615F4(void *, int, void *);
extern void fn_801615F4(void *, int, void *);
typedef struct { u8 b[12]; f32 f; } FnE0C8A;
typedef struct { u8 pad[0xC]; FnE0C8A *a; u8 *b; } FnE0C8Obj;
extern void fn_801615F4(void *, int, void *);
extern s32 fn_8013F7BC(s32);
typedef struct N8013A6DC { u8 pad0[8]; struct N8013A6DC *next; s32 fC; s32 f10; s32 f14; u8 pad18[0x4C - 0x18]; u32 f4C; u8 pad50[0xA4 - 0x50]; s32 fA4; } N8013A6DC;
typedef struct N8013EFDC { u8 pad0[8]; struct N8013EFDC *next; u8 pad0C[0x58 - 0xC]; u32 f58; } N8013EFDC;
typedef struct { s32 x0; s32 x4; s32 x8; f32 xC; f32 x10; } B8013EFDC;
typedef struct { void **vt; u32 flags; N8013EFDC *list; B8013EFDC *blk; s32 x10; } O8013EFDC;
void fn_801615F4(void *, int, void *);
extern void *memcpy(void *, const void *, u32);
extern char lbl_801A7620[];
void fn_8015AEB4(void *, int);
void fn_8013F8EC(void *);

void **fn_80139FEC(void **arg0);
typedef struct N8013EE44 {
    char pad0[8];
    struct N8013EE44 *next;
    char pad1[0x4C];
    u32 unk58;
} N8013EE44;
s32 fn_8013B9C0(void *);
s32 fn_8015DDEC(void *, void *, void *);
void fn_8015E090(void *);
void *fn_8015B710(void *, int, int);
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
void fn_8015A960(void *, void *, void *, void *, int, int);
void fn_8013F144(void **);
void fn_8013F8EC(void *);
void fn_8013DFC0(s32);
void fn_8013F144(void **);
void fn_8013DFC0(s32);
void fn_80139A28(s32 arg0, s32 arg1);
void fn_80139A80(s32 a, s32 b, f32 farg0);
void fn_80139E68(void *arg0);

void **fn_80139FEC(void **arg0);
void fn_8013A6DC(N8013A6DC *p);
void fn_8013A978(Node8013A978 *node);
s32 fn_8013B9C0(void *arg0);
void fn_8013BC20(DrawNode *node);
void fn_8013C3D0(void *arg0);
void fn_8015AEB4(void *, int);
void fn_8013F8EC(void *);
void fn_8013CB88(s32 arg0, s32 arg1);
void fn_8013CC9C(s32 *arg0, s32 *arg1, s32 *arg2, f32 farg0);
void fn_8013CCE0(f32 farg0);
void fn_8013D768(void);
void fn_8013DFC0(s32 arg0) {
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
void fn_8013F8EC();
s32 fn_8013F7BC(s32);
void fn_80139A28(s32, s32);
void fn_8013F570(void *, f32);
void fn_80139A80(s32, s32, f32);
void fn_8013DFE0(void *arg0, s32 arg1) {
    if (arg0 != NULL) {
        M2C_FIELD(arg0, s32 *, 4) |= arg1;
    }
}

void fn_8013DFF8(Obj8013DFF8 *arg0, Obj8013DFF8 *arg1) {
    if (arg0 != NULL && arg1 != NULL) {
        if (arg0->unk14 != NULL) {
            fn_8013F8EC(arg0->unk14);
        }
        arg0->unk14 = (void *) fn_8013F7BC(arg1->unk4);
        fn_80139A28(arg0->unk8, arg1->unk8);
    }
}

void fn_8013E060(void *arg0, s32 arg1, f32 arg2) {
    if (arg0 != NULL) {
        if (arg1 & 4) {
            fn_8013F570(M2C_FIELD(arg0, void **, 0x14), arg2);
        }
        fn_80139A80(M2C_FIELD(arg0, s32 *, 8), arg1, arg2);
    }
}

void fn_8013E0C8(FnE0C8Obj *obj, u32 idx, f32 *val) {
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

void fn_8013E2D8(void *arg0) {
    M2C_UNK fn_80139E68(s32);
    M2C_UNK fn_8013F5B0(s32, void *, s32);
    if (arg0 != NULL) {
        fn_8013F5B0(M2C_FIELD(arg0, s32 *, 0x14), arg0, M2C_FIELD(M2C_FIELD(arg0, void **, 0), s32 *, 0x4C));
        fn_80139E68(M2C_FIELD(arg0, s32 *, 8));
    }
}

s32 fn_8013E320(s32* arg0, s32* arg1) {
    extern s32 fn_80139FEC(s32);
    extern s32 fn_8013F1F4(void);
    extern void *fn_8015ACF0(int);
    arg0[1] = arg1[1];
    arg0[2] = fn_80139FEC(arg1[2]);
    arg0[3] = fn_8013F1F4();
    memcpy((void*)arg0[3], (void*)arg1[3], 0x14);
    arg0[1] |= 0x1000;
    if ((u32)arg1[5] != 0) {
        arg0[4] = (s32)fn_8015ACF0(0xC);
        memcpy((void*)arg0[4], (void*)arg1[5], 0xC);
    }
    arg0[5] = 0;
    return 0;
}

void **fn_8013E3C0(void **arg0) {
    extern u32 fn_8015B148();
    extern void **fn_8015B08C();
    extern void **fn_8013F198();
    extern void fn_8013EE44(void *);
    extern void fn_801615F4(void *, int, void *);
    extern char lbl_801FF098;
    extern char lbl_801FF0A0;
    void **var_r31;

    if (arg0 != NULL) {
        if ((*arg0 == NULL) || (fn_8015B148(*arg0) == 0U)) {
            var_r31 = fn_8013F198();
        } else {
            var_r31 = fn_8015B08C();
            if (var_r31 == NULL) {
                fn_801615F4(&lbl_801FF098, 0x15D, &lbl_801FF0A0);
            }
        }
        ((void (*)(void *, void *))((void **)*var_r31)[0x40 / 4])(var_r31, arg0);
        fn_8013EE44(var_r31);
        return var_r31;
    }
    return NULL;
}

s32 fn_8013E460(char *a, char *list, s32 *err) {
    extern int fn_8015BA30(s32 *);
    extern void fn_8015C988(int, void *, int);
    extern int fn_8015BAF0(void *, int, int, s32 *);
    extern void fn_8015BC08(int, int, int, int, int);
    extern void fn_8015BCE4(int, int, int, int, int);
    extern void fn_8015C39C(int, int, int, int, int, int, int, int, int);
    extern void fn_8015C888(int, int, int, int, int, int, int, int, int);
    extern int fn_8015B534(int);
    extern void fn_801615F4(void *, int, void *);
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
        fn_801615F4(&lbl_801FF098, 0x173, &lbl_801FF0A8);
    }
    *err = 0;
    for (p = list; p != 0; p = *(char **)(p + 8)) {
        if ((*(u32 *)(p + 0x4C) & 0xF) == 4) obj = p;
    }
    mode = *(u32 *)(a + 4) & 3;
    if (mode == 0) mode = 1;
    kind = *(u32 *)(a + 4) & 0x6000;
    if (kind == 0) kind = mode << 13;
    h = fn_8015BA30(err);
    if (*(u32 *)(a + 4) & 4) {
        switch (mode) {
        case 2:
            fn_8015BC08(h, 0, 0, 0, 1);
            fn_8015C39C(h, 7, 0, 7, 0, 7, 0, 8, 0);
            break;
        default:
            v = fn_8015BAF0(*(char **)(a + 0xC) + 4, 1, 0, err);
            fn_8015BC08(h, 0, 0, 0, 1);
            fn_8015C39C(h, 7, 0, 7, 0, 7, 0, 1, v);
            break;
        }
        switch (kind) {
        case 0x4000:
            v = fn_8015BAF0(&lbl_801FF0A5, 6, 0, err);
            fn_8015BCE4(h, 0, 0, 0, 1);
            fn_8015C888(h, 7, 0, 7, 0, 7, 0, 6, v);
            break;
        default:
            v = fn_8015BAF0(*(char **)(a + 0xC) + 0xC, 6, 3, err);
            fn_8015BCE4(h, 0, 0, 0, 1);
            fn_8015C888(h, 7, 0, 7, 0, 7, 0, 6, v);
            break;
        }
    } else {
        switch (mode) {
        case 1:
            v = fn_8015BAF0(*(char **)(a + 0xC) + 4, 1, 0, err);
            fn_8015BC08(h, 0, 0, 0, 1);
            fn_8015C39C(h, 7, 0, 7, 0, 7, 0, 1, v);
            break;
        case 2:
            fn_8015C988(h, obj, 4);
            fn_8015BC08(h, 0, 0, 0, 1);
            fn_8015C39C(h, 7, 0, 7, 0, 7, 0, 1, obj != 0 ? -1 : -2);
            break;
        default:
            v = fn_8015BAF0(*(char **)(a + 0xC) + 4, 1, 0, err);
            fn_8015C988(h, obj, 4);
            fn_8015BC08(h, 0, 0, 0, 1);
            fn_8015C39C(h, 1, obj != 0 ? -1 : -2, 7, 0, 7, 0, 1, v);
            break;
        }
        switch (kind) {
        case 0x2000:
            v = fn_8015BAF0(*(char **)(a + 0xC) + 0xC, 6, 3, err);
            fn_8015BCE4(h, 0, 0, 0, 1);
            fn_8015C888(h, 7, 0, 7, 0, 7, 0, 6, v);
            break;
        case 0x4000:
            fn_8015C988(h, obj, 4);
            fn_8015BCE4(h, 0, 0, 0, 1);
            fn_8015C888(h, 7, 0, 7, 0, 7, 0, 5, -2);
            break;
        default:
            v = fn_8015BAF0(*(char **)(a + 0xC) + 0xC, 6, 3, err);
            fn_8015C988(h, obj, 4);
            fn_8015BCE4(h, 0, 0, 0, 1);
            fn_8015C888(h, 7, 0, 5, -2, 6, v, 7, 0);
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
            h = fn_8015BA30(err);
            fn_8015C988(h, 0, 5);
            fn_8015BC08(h, 0, 0, 0, 1);
            fn_8015C39C(h, 7, 0, 7, 0, 7, 0, 1, sp2C);
            fn_8015BCE4(h, 0, 0, 0, 1);
            fn_8015C888(h, 5, sp20, 7, 0, 5, -2, 7, 0);
            sp2C = h;
            sp20 = h;
        }
        h = fn_8015BA30(err);
        if (obj != 0) {
            fn_8015C988(h, obj, 4);
            fn_8015BC08(h, 0, 0, 0, 1);
            fn_8015C39C(h, 7, 0, 1, sp2C, 1, -1, 7, 0);
        } else {
            fn_8015C988(h, 0, 4);
            fn_8015BC08(h, 0, 0, 0, 1);
            fn_8015C39C(h, 7, 0, 1, sp2C, 1, -2, 7, 0);
        }
        sp2C = h;
        if (t) {
            fn_8015BCE4(h, 0, 0, 0, 1);
            fn_8015C888(h, 7, 0, 5, sp20, 5, -2, 7, 0);
        } else {
            fn_8015BCE4(h, 0, 0, 0, 1);
            fn_8015C888(h, 5, sp20, 7, 0, 5, -2, 7, 0);
        }
        sp20 = h;
    }
    if (*(u32 *)(a + 4) & 8) {
        v = fn_8015BAF0(*(char **)(a + 0xC) + 8, 1, 0, err);
        h = fn_8015BA30(err);
        fn_8015BC08(h, 0, 0, 0, 1);
        fn_8015C39C(h, 7, 0, 7, 0, 7, 0, 1, v);
        sp28 = h;
        for (p = list; p != 0; p = *(char **)(p + 8)) {
            if ((*(u32 *)(p + 0x4C) & 0x20) && *(int *)(p + 0xC) != 0xFF) {
                (*(void (**)(char *, int, int, int *, int *, s32 *))(*(int *)p + 0x44))(p, 0x20, flags, &sp28, &sp20, err);
            }
        }
        flags |= 0x20;
        h = fn_8015BA30(err);
        fn_8015C988(h, 0, 5);
        fn_8015BC08(h, 0, 0, 0, 1);
        fn_8015C39C(h, 7, 0, 1, sp28, 1, -2, 7, 0);
        sp28 = h;
        h = fn_8015BA30(err);
        fn_8015BC08(h, 0, 0, 0, 1);
        fn_8015C39C(h, 1, sp28, 7, 0, 7, 0, 1, sp2C);
        sp2C = h;
    }
    sp24 = sp2C;
    for (p = list; p != 0; p = *(char **)(p + 8)) {
        if ((*(u32 *)(p + 0x4C) & 0x80) && *(int *)(p + 0xC) != 0xFF) {
            (*(void (**)(char *, int, int, int *, int *, s32 *))(*(int *)p + 0x44))(p, 0x80, flags, &sp24, &sp20, err);
        }
    }
    if ((u32)sp24 != (u32)sp20 || fn_8015B534(sp24) != 1 || fn_8015B534(sp20) != 1) {
        h = fn_8015BA30(err);
        fn_8015BC08(h, 0, 0, 0, 1);
        fn_8015C39C(h, 7, 0, 7, 0, 7, 0, 1, sp24);
        fn_8015BCE4(h, 0, 0, 0, 1);
        fn_8015C888(h, 7, 0, 7, 0, 7, 0, 5, sp20);
        return h;
    }
    return sp24;
}

void fn_8013EE44(void *self) {
    extern s32 lbl_801FFEC8;
    extern N8013EE44 *lbl_801FFECC;
    N8013EE44 **link = 0;
    char *p = self;
    N8013EE44 *head;
    void *r;
    if (p != 0) {
        void *a = *(void **)(p + 0x18);
        if (a != 0) {
            fn_8015E090(a);
            *(u32 *)(p + 0x18) = 0;
        }
        a = *(void **)(p + 0x1C);
        if (a != 0) {
            fn_8015B710(a, 7, 1);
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
        fn_8013B9C0(head);
        r = (*(void *(**)(void *, void *, void *))(*(char **)p + 0x44))(p, head, p + 0x1C);
        fn_8015DDEC(r, p + 0x18, p + 0x1C);
        if (link != 0) {
            *link = 0;
        }
    }
}

void fn_8013EF64(void *arg0, s32 arg1, s32 arg2) {
    char *p = arg0;
    M2C_UNK fn_8013A978(s32, s32);
    M2C_UNK fn_8015DD80(u32, s32);
    extern char lbl_801A5E30[];
    extern M2C_UNK lbl_801FF098;
    if (*(u32 *)(p + 0x18) == 0U) {
        fn_801615F4(&lbl_801FF098, 0x306, lbl_801A5E30);
    }
    fn_8015DD80(*(u32 *)(p + 0x18), *(s32 *)(p + 0x1C));
    fn_8013A978(arg1, arg2);
}

void fn_8013EFDC(O8013EFDC *self) {
    extern void fn_8013BC20(N8013EFDC *);
    extern void fn_8013A6DC(N8013EFDC *);
    extern s32 lbl_801FFEC8;
    extern List8013F2B8 *lbl_801FFECC;
    N8013EFDC *head;
    s32 v[4];
    N8013EFDC **tail;
    u32 flags;
    fn_8013D768();
    flags = self->flags;
    v[1] = self->blk->x8;
    v[2] = self->blk->x4;
    v[3] = self->blk->x0;
    fn_8013CC9C(&v[3], &v[2], &v[1], self->blk->xC);
    if (flags & 8) {
        fn_8013CCE0(self->blk->x10);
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
    fn_8013BC20(head);
    fn_8013A6DC(head);
    ((void (*)(O8013EFDC *, N8013EFDC *, u32))self->vt[0x48 / 4])(self, head, flags);
    fn_8013CB88(flags, self->x10);
    if (tail != 0) {
        *tail = 0;
    }
}

void fn_8013F120(void) {
    M2C_UNK fn_8013BC20(M2C_UNK);
    fn_8013BC20(0);
}

void fn_8013F144(void **arg0) {
    void *temp_r4;
    void *temp_r4_2;

    if (arg0 != NULL) {
        temp_r4 = *arg0;
        M2C_FIELD(temp_r4, M2C_UNK (**)(void **, void *), 0x30)(arg0, temp_r4);
        temp_r4_2 = *arg0;
        M2C_FIELD(temp_r4_2, M2C_UNK (**)(void **, void *), 0x34)(arg0, temp_r4_2);
    }
}

void *fn_8013F198(void) {
    extern void *fn_8015B08C();
    extern void fn_801615F4(void *, int, void *);
    extern char lbl_801A5D80[];
    extern char lbl_801FF098, lbl_801FF0A0;
    extern char *lbl_801FFEC0;
    void *r = fn_8015B08C(lbl_801FFEC0 ? lbl_801FFEC0 : lbl_801A5D80);
    if (r == NULL) {
        fn_801615F4(&lbl_801FF098, 0x432, &lbl_801FF0A0);
    }
    return r;
}

void *fn_8013F1F4(void) {
    void *fn_8015ACF0(s32);
    extern M2C_UNK lbl_801FF098;
    extern M2C_UNK lbl_801FF0B0;
    extern f32 lbl_80201AE8;
    void *p = fn_8015ACF0(0x14);
    if (p == NULL) {
        fn_801615F4(&lbl_801FF098, 0x44E, &lbl_801FF0B0);
    }
    memset(p, 0, 0x14);
    *(f32 *)((char *)p + 0xC) = lbl_80201AE8;
    return p;
}

void fn_8013F254(void *arg0) {
    M2C_UNK fn_801615F4(M2C_UNK *, M2C_UNK, M2C_UNK *);
    extern M2C_UNK lbl_801FF098;
    extern M2C_UNK lbl_801FF0B4;
    extern void *lbl_801FFECC;
    void *p;
    if (arg0 == NULL) {
        fn_801615F4(&lbl_801FF098, 0x47D, &lbl_801FF0B4);
    }
    for (p = lbl_801FFECC; p != NULL; p = M2C_FIELD(p, void **, 8)) {
        if (p == arg0) return;
    }
    M2C_FIELD(arg0, void **, 8) = lbl_801FFECC;
    lbl_801FFECC = arg0;
}

void fn_8013F2B8(List8013F2B8 *arg0) {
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
void fn_8013C3D0(void *);
void fn_8015E090(void *);
void fn_8013EFDC(O8013EFDC *);
void fn_8013F120(void);
s32 fn_8013E320(s32 *, s32 *);
s32 fn_8013E460(char *, char *, s32 *);
void fn_8013EF64(void *, s32, s32);
void fn_8013E0C8(FnE0C8Obj *, u32, f32 *);
void fn_8013F31C(void *);
void fn_8013F3B8(void *);
void fn_8013F31C(void *self) {
    char *p = self;
    fn_8013F8EC(*(void **)(p + 0x14));
    fn_8015AEB4(*(void **)(p + 0xC), 0x14);
    fn_8013C3D0(*(void **)(p + 0x8));
    if (*(void **)(p + 0x18) != 0) {
        fn_8015E090(*(void **)(p + 0x18));
    }
    if (*(void **)(p + 0x1C) != 0) {
        fn_8015B710(*(void **)(p + 0x1C), 7, 1);
    }
    if (*(void **)(p + 0x10) != 0) {
        fn_8015AEB4(*(void **)(p + 0x10), 0xC);
    }
    (*(void (**)(void *))(*(char **)(lbl_801A5D80 + 0x14) + 0x30))(self);
}

extern char lbl_801A5D80[];
extern char lbl_801A7620[];
extern u32 lbl_801FFEC0;
extern s32 lbl_801FFEC8;
extern List8013F2B8 *lbl_801FFECC;
void fn_8013EFDC(O8013EFDC *);
void fn_8013F120(void);
s32 fn_8013E320(s32 *, s32 *);
s32 fn_8013E460(char *, char *, s32 *);
void fn_8013EF64(void *, s32, s32);
void fn_8013E0C8(FnE0C8Obj *, u32, f32 *);
void fn_8013F31C(void *);
void fn_8013F3B8(void *);
void fn_8013F3B8(void *self) {
    if ((u32)self == lbl_801FFEC0) {
        lbl_801FFEC0 = 0;
    }
    if ((u32)self == (u32)lbl_801A5D80) {
        lbl_801FFEC8 = 0;
        lbl_801FFECC = 0;
    }
    (*(void (**)(void *))(*(char **)(lbl_801A5D80 + 0x14) + 0x38))(self);
}

void fn_8013F41C(void) {
    void fn_8015A960(void *, void *, void *, void *, int, int);
    fn_8015A960(lbl_801A5D80, lbl_801A7620, lbl_801A5D80 + 0x148, lbl_801A5D80 + 0x160, 0x54, 0x20);
    *(void **)(lbl_801A5D80 + 0x30) = fn_8013F31C;
    *(void **)(lbl_801A5D80 + 0x38) = fn_8013F3B8;
    *(void **)(lbl_801A5D80 + 0x3C) = fn_8013EFDC;
    *(void **)(lbl_801A5D80 + 0x50) = fn_8013F120;
    *(void **)(lbl_801A5D80 + 0x40) = fn_8013E320;
    *(void **)(lbl_801A5D80 + 0x44) = fn_8013E460;
    *(void **)(lbl_801A5D80 + 0x48) = fn_8013EF64;
    *(void **)(lbl_801A5D80 + 0x4C) = fn_8013E0C8;
}
