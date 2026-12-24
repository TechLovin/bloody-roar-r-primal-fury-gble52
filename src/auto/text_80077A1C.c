/* 0x80077A1C-0x80078A50. Original file name unknown; boundaries from constant pools. */
#include "common.h"

extern void *memcpy(void *, const void *, unsigned long);
extern void *memcpy(void *, const void *, u32);

static inline void cp8003F018(u32 n, void *src, void *dst) {
    memcpy(dst, src, n);
}

extern u32 *fn_8006CC18(void *, void *, s32 **, u32 *);
extern void *fn_8000F478(s32, s32);
extern char lbl_801A8760[];
extern int fn_80007870();
void *memset(void *, int, unsigned long);
int fn_80007870();
void *fn_8000F478(s32 arg0, s32 flags);
void *memcpy(void *, const void *, unsigned long);
void *memcpy(void *, const void *, unsigned long);
extern void *memset(void *, int, u32);

#define memcpy(d, s, n) cp8003F018(n, s, d)

#undef memcpy

extern void *fn_8000F478(s32, s32);
u32 *fn_8006CC18(void *arg0, void *arg1, s32 **arg2, u32 *arg3);
u32 *fn_8006CDC0(void *arg0, void *arg1, s32 **arg2, s32 **arg3, u32 *arg4);
extern u32 *fn_8006CC18(void *, void *, s32 **, u32 *);
extern u32 *fn_8006CDC0(void *, void *, s32 **, s32 **, u32 *);
extern void fn_800C56D0(f32 *, f32 *);

typedef struct Vec77A1C {
    f32 x, y, z;
} Vec77A1C;

typedef struct JObj77A1C {
    u8 pad0[0x44];
    f32 mtx[3][4];
} JObj77A1C;

typedef struct MObj77A1C {
    u8 pad0[0xC];
    void *mat;
} MObj77A1C;

typedef struct DObj77A1C {
    s32 unk0;
    struct DObj77A1C *next;
    MObj77A1C *mobj;
} DObj77A1C;

typedef struct Part77A1C {
    u32 flags;
    Vec77A1C unk4;
    f32 unk10;
    Vec77A1C unk14;
    u8 pad20[0x14];
    Vec77A1C unk34;
    u8 pad40[0x68];
    JObj77A1C *jobj;
    s32 unkAC;
    DObj77A1C *dobj;
} Part77A1C;

typedef struct Model77A1C {
    u8 pad0[0x38];
    Part77A1C *parts;
    void *unk3C;
    u8 pad40[0x38];
    struct Model77A1C *unk78;
} Model77A1C;

static inline f32 (*modelGetRootMtx(Model77A1C *model))[4] {
    return model->parts->jobj->mtx;
}

static inline void *dobjGetMaterial(DObj77A1C *dobj) {
    return dobj->mobj->mat;
}

static inline void mtxGetColumn(f32 (*mtx)[4], int col, Vec77A1C *v) {
    v->x = mtx[0][col];
    v->y = mtx[1][col];
    v->z = mtx[2][col];
}

static inline void mtxSetColumn(f32 (*mtx)[4], int col, Vec77A1C *v) {
    mtx[0][col] = v->x;
    mtx[1][col] = v->y;
    mtx[2][col] = v->z;
}

static inline void vecScale(Vec77A1C *v, f32 s) {
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static inline void vecAdd(Vec77A1C *v, Vec77A1C *a) {
    v->x += a->x;
    v->y += a->y;
    v->z += a->z;
}

typedef struct State77A1C {
    u8 pad0[0x4C];
    void *unk4C;
    s32 unk50;
    void *unk54;
} State77A1C;

static inline void vecSet(Vec77A1C *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

u32 *fn_80077A1C(void *a, State77A1C *b, u32 *c) {
    extern f32 (*fn_800C5B7C(void *, void *, s32))[4];
    extern void fn_800123B8(void *, f32 *);
    extern void fn_80011750(void *);
    s32 *p54;
    s32 *p50;

    switch ((*c >> 16) & 0xFF) {
    case 0:
        c = fn_8006CDC0(a, b, &p54, &p50, c);
        mtxSetColumn((f32 (*)[4])p54, *c++, (Vec77A1C *)p50);
        break;
    case 1:
        c = fn_8006CDC0(a, b, &p54, &p50, c);
        mtxGetColumn((f32 (*)[4])p54, *c++, (Vec77A1C *)p50);
        break;
    case 2:
        c = fn_8006CDC0(a, b, &p54, &p50, c);
        fn_800C56D0((f32 *)p54, (f32 *)p50);
        break;
    case 3: {
        DObj77A1C *dobj;
        u32 i;
        c = fn_8006CC18(a, b, &p54, c);
        dobj = ((Part77A1C *)*p54)[c[0]].dobj;
        for (i = 0; i < c[1] && dobj != NULL; i++) {
            dobj = dobj->next;
        }
        if (dobj->mobj->mat != NULL) {
            b->unk54 = b->unk4C = dobjGetMaterial(dobj);
        } else {
            b->unk54 = b->unk4C = NULL;
        }
        c += 2;
        break;
    }
    case 4: {
        Vec77A1C *v;
        Vec77A1C pos;
        Model77A1C *model;
        f32 (*mtx)[4];
        c = fn_8006CDC0(a, b, &p54, &p50, c);
        model = (Model77A1C *)*p54;
        v = &pos;
        b->unk54 = b->unk4C = fn_800C5B7C(model, model->unk3C, *p50);
        mtx = b->unk4C;
        v->x = mtx[0][3];
        v->y = mtx[1][3];
        v->z = mtx[2][3];
        mtx = fn_800C5B7C(model, model->unk3C, 6);
        v->x = mtx[0][3];
        v->y = mtx[1][3];
        v->z = mtx[2][3];
        mtx = fn_800C5B7C(model, model->unk3C, 3);
        v->x = mtx[0][3];
        v->y = mtx[1][3];
        v->z = mtx[2][3];
        mtx = fn_800C5B7C(model, model->unk3C, 0);
        v->x = mtx[0][3];
        v->y = mtx[1][3];
        v->z = mtx[2][3];
        mtx = fn_800C5B7C(model, model->unk3C, 0x11);
        v->x = mtx[0][3];
        v->y = mtx[1][3];
        v->z = mtx[2][3];
        break;
    }
    case 5: {
        s32 *p3C;
        Vec77A1C *v;
        Vec77A1C dir;
        Vec77A1C base;
        Vec77A1C *w;
        f32 (*mtx)[4];
        Model77A1C *model;
        Model77A1C *src;
        f32 s;
        c = fn_8006CDC0(a, b, &p54, &p50, c);
        c = fn_8006CC18(a, b, &p3C, c);
        model = (Model77A1C *)*p50;
        src = (Model77A1C *)*p54;
        s = -*(f32 *)p3C;
        v = &dir;
        w = &base;
        mtx = modelGetRootMtx(model);
        v->x = mtx[0][1];
        v->y = mtx[1][1];
        v->z = mtx[2][1];
        vecScale(&dir, s);
        mtx = modelGetRootMtx(src);
        w->x = mtx[0][3];
        w->y = mtx[1][3];
        w->z = mtx[2][3];
        vecAdd(&dir, &base);
        fn_800123B8(model, &dir.x);
        fn_80011750(model);
        break;
    }
    case 6: {
        Model77A1C *model;
        c = fn_8006CC18(a, b, &p54, c);
        model = ((Model77A1C *)*p54)->unk78;
        if (c[0] & 0x40) {
            vecSet(&model->parts[c[1]].unk4, 0.0f, 0.0f, 0.0f);
        }
        if (c[0] & 0x80) {
            vecSet(&model->parts[c[1]].unk14, 1.0f, 1.0f, 1.0f);
        }
        if (c[0] & 0x100) {
            vecSet(&model->parts[c[1]].unk34, 0.0f, 0.0f, 0.0f);
        }
        c += 2;
        break;
    }
    }
    return c;
}

extern u8 lbl_801A8D78[];
extern s16 lbl_801AA188[];
extern u32 *(*lbl_8019AF10[])(void *, s32, u32 *);
extern u8 lbl_80200009;

#define VM_BASE (*(s32 *)(*(u8 **)((u8 *)a + 0x10) + 0x5C))

typedef struct Operand77E88 {
    u32 hi : 16;
    u32 lo : 16;
} Operand77E88;

typedef struct Obj77E88 {
    u32 flags;
    u8 pad4[0x28];
    void *gobj;
    s32 id;
} Obj77E88;

typedef struct ModelSet77E88 {
    u8 pad0[0x10];
    u32 *tables[9];
    u8 *parts34[8];
    s32 count;
} ModelSet77E88;

u32 *fn_80077E88(void *a, u8 *b, u32 *c) {
    extern u32 *fn_800D8B2C(void *, u32, u32, s32, s32, u32 *);
    extern void fn_8002B07C(void *, s32, s32, s32, s32, s32);
    extern void fn_8002B688(void *, s32, s32, s32, s32, s32);
    extern void fn_8002B2E4(void *, s32, s32, s32, s32, s32);
    extern void fn_8002B50C(void *, s32, s32, s32, s32, s32);
    extern void fn_8002B90C(void *, s32, s32, s32, s32, s32);
    extern void fn_8002B7C0(void *, s32, s32, s32, s32, s32);
    extern void fn_800C9A70(void);
    extern void fn_800C9AA4(void);
    extern void fn_800C9C24(void);
    extern void fn_800C9D50(void);
    extern void *fn_80010210(void *, s32, s32);
    extern s32 *fn_80010700(s32 *, s32);
    extern s32 GObj_Create(s32, s32, s32);
    extern void fn_801631CC(s32, s32, s32);
    extern void fn_80012F8C(void *, void *);
    extern void fn_80013C70(void *, s32, s32);
    extern s32 fn_800CA500(s32, void *, s32, s32, s32);
    extern s32 fn_800CAC80(void *, s32, s32, s32);
    extern s32 fn_800CAE94(void *, s32, u32);
    extern void fn_80012E54(void *, u32);
    extern void GObj_SetupGXLink(s32, void *, u8, u8);
    extern s32 fn_8001A3C4(s32, s32);
    s32 *p58;
    s32 *p54;
    s32 pad[15];
    s32 r;

    switch ((*c >> 16) & 0xFF) {
    case 0:
        c = fn_8006CDC0(a, b, &p58, &p54, c);
        c = fn_800D8B2C(a, ((Operand77E88 *)c)->hi, ((Operand77E88 *)c)->lo, *p58, *p54, c + 1);
        break;
    case 1:
        c = fn_8006CC18(a, b, &p58, c);
        *(s32 *)(lbl_801A8D78 + 0x868) = *p58;
        c = lbl_8019AF10[c[0] & 0xFFFF](a, 0, c + 1);
        break;
    case 2:
        c = fn_8006CDC0(a, b, &p58, &p54, c);
        *(s32 *)(lbl_801A8D78 + 0x868) = *p58;
        *(s32 *)(lbl_801A8D78 + 0x86C) = *p54;
        c = lbl_8019AF10[c[0] & 0xFFFF](a, 0, c + 1);
        break;
    case 3:
        c = fn_8006CDC0(a, b, &p58, &p54, c);
        *(s32 *)(lbl_801A8D78 + 0x868) = *p58;
        *(s32 *)(lbl_801A8D78 + 0x86C) = *p54;
        c = fn_8006CC18(a, b, &p58, c);
        *(s32 *)(lbl_801A8D78 + 0x870) = *p58;
        c = lbl_8019AF10[c[0] & 0xFFFF](a, 0, c + 1);
        break;
    case 6: {
        u8 *obj;
        s32 x;
        s32 y;
        s32 z;
        c = fn_8006CC18(a, b, &p58, c);
        obj = (u8 *)*p58;
        if (!(*(s32 *)((u8 *)lbl_801AA188 + 4) & 8)) {
            return c += 5;
        }
        x = c[2];
        y = c[3];
        z = c[4];
        if (x < 0) {
            x = *(s32 *)(obj + 0x270) / *(s32 *)(obj + 0x218) - 4;
        } else {
            x = (x << 8) / *(s32 *)(obj + 0x218);
        }
        if (y < 0) {
            y = *(s32 *)(obj + 0x26C) / *(s32 *)(obj + 0x218);
        } else {
            y = (y << 8) / *(s32 *)(obj + 0x218);
        }
        if (z < 0) {
            z = 4;
        } else {
            z = (z << 8) / *(s32 *)(obj + 0x218);
        }
        switch ((s32)c[0]) {
        case 6:
            fn_8002B07C(obj, c[1], x, y, z, 0);
            break;
        case 1:
            fn_8002B688(obj, c[1], x, y, z, 0);
            break;
        case 2:
        case 3:
            fn_8002B2E4(obj, c[1], x, y, z, 0);
            break;
        case 4:
            fn_8002B50C(obj, c[1], x, y, z, 0);
            break;
        case 7:
            fn_8002B90C(obj, c[1], x, y, z, 0);
            break;
        case 5:
            fn_8002B7C0(obj, c[1], x, y, z, 0);
            break;
        }
        c += 5;
        break;
    }
    case 8:
        fn_800C9A70();
        c++;
        break;
    case 9:
        fn_800C9AA4();
        c++;
        break;
    case 10:
        c = fn_8006CDC0(a, b, &p58, &p54, c);
        fn_80010210(c, *p58, *p54 | 1);
        *(s32 **)(b + 0x5C) += 1;
        break;
    case 11: {
        s32 *o;
        s32 n;
        c = fn_8006CDC0(a, b, &p58, &p54, c);
        if (*p54 < 0) {
            n = 1;
        } else {
            n = *p54;
        }
        while (1) {
            if (fn_80010700((s32 *)*p58, n) == NULL) {
                break;
            }
            o = fn_80010700((s32 *)*p58, n);
            o[0] |= c[0];
            o[0] &= ~c[1];
            o[0x2C / 4] = GObj_Create(0x8000, 0x1E, 0);
            fn_801631CC(o[0x2C / 4], lbl_80200009, o[0x30 / 4]);
            fn_80012F8C((void *)o[0x2C / 4], o);
            if (*p54 > 0) {
                break;
            }
            n++;
        }
        c += 2;
        break;
    }
    case 12: {
        s32 *o;
        s32 n;
        c = fn_8006CDC0(a, b, &p58, &p54, c);
        if (*p54 < 0) {
            n = 1;
        } else {
            n = *p54;
        }
        while (1) {
            o = fn_80010700((s32 *)*p58, n);
            if (o == NULL) {
                break;
            }
            o[0] |= c[0];
            o[0] &= ~c[1];
            o[0x2C / 4] = GObj_Create(0x8000, 0x1E, 0);
            fn_801631CC(o[0x2C / 4], lbl_80200009, o[0x30 / 4]);
            fn_80012F8C((void *)o[0x2C / 4], o);
            fn_80013C70(o, c[2], c[3]);
            if (*p54 > 0) {
                break;
            }
            n++;
        }
        c += 4;
        break;
    }
    case 13:
        fn_800C9C24();
        c++;
        break;
    case 14:
        fn_800C9D50();
        c++;
        break;
    case 15:
        c = fn_8006CC18(a, b, &p58, c);
        r = fn_800CA500(*p58, (void *)(VM_BASE + c[0]), c[1], c[2], c[3]);
        *(s32 *)(b + 0x4C) = r;
        *(s32 *)(b + 0x54) = r;
        c += 4;
        break;
    case 16: {
        ModelSet77E88 *set;
        s32 i;
        c = fn_8006CC18(a, b, &p58, c);
        set = (ModelSet77E88 *)*p58;
        for (i = 0; i < set->count; i++) {
            GObj_SetupGXLink(*(s32 *)(*(u8 **)(set->parts34[i] + 4) + 0x2C), (void *)fn_80012E54, c[0], c[1]);
        }
        c += 2;
        break;
    }
    case 17:
        c = fn_8006CC18(a, b, &p58, c);
        if (*(s32 *)(lbl_801A8D78 + 0x58) > 1000) {
            return (u32 *)(VM_BASE + c[0]);
        }
        if (*(u32 *)(lbl_801A8D78 + 0x54) != *p58) {
            return (u32 *)(VM_BASE + c[0]);
        }
        if (*(u8 **)(lbl_801A8D78 + 0x860) != NULL && (*(u32 *)(*(u8 **)(lbl_801A8D78 + 0x860) + 0x128) & 2)) {
            return (u32 *)(VM_BASE + c[0]);
        }
        c++;
        break;
    case 18: {
        u8 *t;
        c = fn_8006CDC0(a, b, &p58, &p54, c);
        t = (u8 *)*p58 + c[0] * 4;
        (*(s32 **)(t + 0x10))[c[1]] = *p54;
        c += 2;
        break;
    }
    case 19:
        r = fn_800CAC80((void *)(VM_BASE + c[1]), c[2], c[3], c[4]);
        *(s32 *)(b + 0x4C) = r;
        *(s32 *)(b + 0x54) = r;
        c += 5;
        break;
    case 20:
        c = fn_8006CDC0(a, b, &p58, &p54, c);
        *(s32 *)(b + 0x54) = fn_800CAE94((void *)*p58, *p54, c[0]);
        c++;
        break;
    case 21:
        c = fn_8006CC18(a, b, &p58, c);
        r = fn_8001A3C4((s32)c, *p58);
        *(s32 *)(b + 0x4C) = r;
        *(s32 *)(b + 0x54) = r;
        while (1) {
            u32 v = *c;
            if ((v & 0xFF000000) && (v & 0xFF0000) && (v & 0xFF00) && (v & 0xFF)) {
                c++;
            } else {
                break;
            }
        }
        c++;
        break;
    case 22:
        c = fn_8006CDC0(a, b, &p58, &p54, c);
        c += 6;
        break;
    case 23:
        c = fn_8006CC18(a, b, &p58, c);
        c += 7;
        break;
    case 24:
        c = fn_8006CDC0(a, b, &p58, &p54, c);
        c += 8;
        break;
    case 25:
        c = fn_8006CC18(a, b, &p58, c);
        c += 9;
        break;
    case 26:
        c = fn_8006CDC0(a, b, &p58, &p54, c);
        c += 10;
        break;
    case 27:
        c = fn_8006CC18(a, b, &p58, c);
        c += 11;
        break;
    }
    return c;
}

u32 *fn_80078884(void *arg0, u8 *arg1, u32 *arg2) {
    void *fn_80007870(void *, s32);
    u8 *fn_8000F478(u32 *, u32);
    u32 *fn_8006CC18(void *, u8 *, s32 **, u32 *);
    u32 *fn_8006CDC0(void *, u8 *, s32 **, void ***, u32 *);
    void *HSD_CObjGetCurrent(void);
    void psInitDataBank(s32, void *, s32, s32, s32);
    void fn_80165D98(void);
    void fn_8016A2A4(void);
    void fn_8016C370(void *);
    s32 *sp18;
    void **sp14;
    s32 r;
    u8 *t;
    void *o;
    s32 *q;
    switch ((*arg2 >> 16) & 0xFF) {
    case 0:
        arg2 = fn_8006CC18(arg0, arg1, &sp18, arg2);
        t = fn_8000F478(arg2, *sp18 | 4);
        if (t == 0) {
            r = 0;
        } else {
            r = *(s32 *)(t + 0x34);
        }
        *(s32 *)(arg1 + 0x4C) = r;
        *(s32 *)(arg1 + 0x54) = r;
        while (1) {
            u32 v = *arg2;
            if ((v & 0xFF000000) && (v & 0xFF0000) && (v & 0xFF00) && (v & 0xFF)) {
                arg2++;
            } else {
                break;
            }
        }
        arg2++;
        break;
    case 1:
        arg2 = fn_8006CDC0(arg0, arg1, &sp18, &sp14, arg2);
        q = (s32 *)*sp14;
        psInitDataBank(*sp18, (void *)q[0], q[1], q[2], 0);
        break;
    case 2:
        arg2 = fn_8006CC18(arg0, arg1, &sp18, arg2);
        q = (s32 *)*sp18;
        o = (void *)q[0];
        psInitDataBank(*(u16 *)((u8 *)o + 2), o, q[1], q[2], 0);
        break;
    case 3:
        fn_80165D98();
        fn_8016A2A4();
        arg2++;
        break;
    case 4:
        if (arg2[1] != 0) {
            o = fn_80007870(lbl_801A8760, 0x8C);
            memcpy(o, HSD_CObjGetCurrent(), 0x8C);
            memset(o, 0, 8);
            *(s32 *)((u8 *)o + 0x84) = 0;
            fn_8016C370(o);
        } else {
            fn_8016C370(0);
        }
        arg2 += 2;
        break;
    }
    return arg2;
}
