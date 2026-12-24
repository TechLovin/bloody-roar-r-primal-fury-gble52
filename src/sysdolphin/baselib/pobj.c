/* 0x80146944-0x80149B84. File name from an assert. */
#include "common.h"

extern void fn_8013F5B0();
extern s32 *tbl;
typedef struct VtxFmt478C4 {
    int pad0;
    int idxType;
    int unk8;
    int compType;
    u8 shift;
    u8 pad11;
    u16 stride;
    u8 *data;
} VtxFmt478C4;
typedef struct VtxSrc478C4 {
    char pad[0x14];
    VtxFmt478C4 *fmt;
    u8 **idx;
} VtxSrc478C4;
typedef struct {
    u8 pad0[4];
    s32 idxType;
    s32 unk8;
} Fn80147538Idx;
typedef struct {
    u8 pad0[0xC];
    s32 type;
    u8 shift;
    u8 pad11;
    u16 stride;
    u8 *data;
} Fn80147538Fmt;
typedef struct {
    u8 pad0[8];
    void *info;
    u8 **tables;
} Fn80147538Obj;
typedef struct GXVtxEnt148 { s32 attr; s32 type; s32 unk8; s32 fmt; s32 unk10; s32 unk14; } GXVtxEnt148;
typedef struct GXVtxDesc148 { u8 pad0[8]; GXVtxEnt148 *ents; u16 pad0C; u16 count; u8 *data; } GXVtxDesc148;
extern void GXBegin(int, int, int);
extern void GXBegin(int, int, int);
void fn_8015AEB4(void *, int);
typedef struct FnEnt {
    s32 type;
    s32 a;
    s32 b;
    s32 c;
    s32 pad[2];
} FnEnt;
typedef struct FnNode {
    u8 pad0[4];
    struct FnNode* next;
    FnEnt* ents;
    u8 pad1[2];
    u16 size;
    u8* data;
} FnNode;
extern void fn_8014D598(void *);
extern void fn_801615F4(void *, int, void *);
typedef struct { u32 a; u32 b; u32 c; u32 d; } G9A28;
typedef struct { u8 pad[0x14]; u32 flags; } O91E0b;
typedef struct { u8 pad[0x14]; u32 *f14; } O91E0;
extern u8 lbl_801FF130;
extern u8 lbl_801FF138;
extern void fn_801615F4(void *, int, void *);
extern void PSMTXConcat(void *, void *, void *);
extern void fn_8016164C(void *, s32, void *);
extern void OSReport(const char *, ...);
extern void fn_801615F4(void *, int, void *);
typedef struct F980Obj {
    struct F980Vt { u8 pad0[0x40]; void (*f40)(struct F980Obj *, s32, s32, s32); } *vt;
    u8 pad4[4];
    void *f8;
    u16 fC;
    u16 fE;
    s32 f10;
    u32 f14;
} F980Obj;
extern s32 fn_80157BD0(s32);
void fn_801615F4(void *, int, void *);
extern void *memcpy(void *, const void *, u32);
extern void fn_8016164C(void *, s32, void *);
typedef struct E146 { u32 id; u32 pad; } E146;
typedef struct R146 { u16 pad0[3]; u16 cnt; } R146;
typedef struct N146 { struct N146 *next; R146 *res; } N146;
typedef struct O146 { struct O146 *next; N146 *list; } O146;
typedef struct { s32 id; s32 a; s32 b; s32 c; u8 d; u8 pad[7]; } Ent147468;
extern char lbl_801A7620[];
void fn_8015AEB4(void *, int);
void fn_80157B9C(void *);
void fn_8013F8EC(void *);
void fn_8014F6B4(s32 arg0);
typedef struct Obj8013F8EC {
    char pad[0x14];
    void *unk14;
    void *unk18;
} Obj8013F8EC;
extern char lbl_801A7620[];
void fn_8015A960(void *, void *, void *, void *, int, int);
void fn_80146D2C(void *);
void fn_8013F8EC(void *);
void fn_80146D2C(void *);
u32 *fn_8013A12C(u32 *arg0, u32 arg1);
void fn_8015AEB4(void *, int);
void fn_80157B9C(void *);
void fn_8013F8EC(void *);
void fn_8013CD54(s32 arg0);
void fn_8013F8EC();
extern char lbl_801A7620[];
extern char lbl_801A7620[];
void fn_8013F5B0(s32 arg0, void *arg1, s32 arg2);
void fn_8013F8EC(Obj8013F8EC *arg0);
void fn_80146944(void *arg0, s32 arg1, f32 *arg2) {
    char *p;
    if (arg0 != NULL && (*(u16 *)((char *)arg0 + 0xC) & 0x3000) == 0x1000) {
        p = *(char **)((char *)arg0 + 0x14);
        if (*(u16 *)p & 2) {
            p = *(char **)(p + 0x1C);
            p += arg1 * 4;
            *(f32 *)(p - 8) = *arg2;
        } else {
            *(f32 *)(p + 0x1C) = *arg2;
        }
    }
}

void fn_80146990(void *arg0) {
    void *p;

    if (arg0 != NULL) {
        for (p = arg0; p != NULL; p = M2C_FIELD(p, void **, 4)) {
            if (p != NULL) {
                fn_8013F5B0(M2C_FIELD(p, s32 *, 0x18), p, M2C_FIELD(M2C_FIELD(p, void **, 0), s32 *, 0x48));
            }
        }
    }
}

void *fn_801469EC(void **arg0) {
    extern M2C_UNK fn_801615F4(M2C_UNK *, M2C_UNK, M2C_UNK *);
    extern M2C_UNK lbl_801FF120;
    extern char lbl_801A6314[];
    extern void *fn_8015ACF0(int);
    extern void *fn_801578EC(void);
    void *n;
    void *result = NULL;
    void **tail = &result;
    void *list;
    void **p;
    f32 *src;
    f32 pad[2];
    if (arg0 == NULL) {
        return NULL;
    }
    for (; *arg0 != NULL; arg0++) {
        list = NULL;
        p = &list;
        src = (f32 *)*arg0;
        for (; *(u32 *)src != 0; src += 2) {
            n = fn_8015ACF0(0xC);
            if (n == NULL) {
                fn_801615F4(&lbl_801FF120, 0x1A9, (M2C_UNK *)lbl_801A6314);
            }
            memset(n, 0, 0xC);
            *p = n;
            ((f32 *)*p)[2] = src[1];
            p = (void **)*p;
        }
        *tail = fn_801578EC();
        ((void **)*tail)[1] = list;
        tail = (void **)*tail;
    }
    return result;
}

void *fn_80146ACC(u16 *arg0) {
    extern M2C_UNK fn_801615F4(M2C_UNK *, M2C_UNK, M2C_UNK *);
    extern M2C_UNK lbl_801FF120;
    extern char lbl_801A6320[];
    extern void *fn_8015ACF0(int);
    extern void *fn_80157BD0(int);
    extern f32 lbl_80201BA0;
    u16 *n;
    int i;
    n = fn_8015ACF0(0x20);
    if (n == NULL) {
        fn_801615F4(&lbl_801FF120, 0x1E2, (M2C_UNK *)lbl_801A6320);
    }
    memset(n, 0, 0x20);
    n[0] = arg0[0];
    n[1] = arg0[1];
    *(u32 *)(n + 2) = *(u32 *)(arg0 + 2);
    *(u32 *)(n + 4) = *(u32 *)(arg0 + 4);
    *(u32 *)(n + 6) = *(u32 *)(arg0 + 6);
    *(u32 *)(n + 8) = *(u32 *)(arg0 + 8);
    *(u32 *)(n + 10) = *(u32 *)(arg0 + 10);
    *(u32 *)(n + 12) = *(u32 *)(arg0 + 12);
    if (n[0] & 2) {
        *(f32 **)(n + 14) = fn_80157BD0(n[1] * 4);
        for (i = 0; i < n[1];) {
            (*(f32 **)(n + 14))[i++] = lbl_80201BA0;
        }
    } else {
        *(f32 *)(n + 14) = lbl_80201BA0;
    }
    return n;
}

s32 fn_80146BC8(u8 *arg0, u8 *arg1) {
    extern M2C_UNK fn_8016164C(M2C_UNK *, M2C_UNK, M2C_UNK *);
    extern M2C_UNK lbl_801FF120;
    extern char lbl_801A632C[];
    extern void *fn_80146C94(void *);
    extern void *fn_80146ACC(void *);
    extern void *fn_801469EC(void *);
    extern void fn_8014F6B4(s32);
    *(void **)(arg0 + 4) = fn_80146C94(*(void **)(arg1 + 4));
    *(u32 *)(arg0 + 8) = *(u32 *)(arg1 + 8);
    *(u16 *)(arg0 + 0xC) = *(u16 *)(arg1 + 0xC);
    *(u16 *)(arg0 + 0xE) = *(u16 *)(arg1 + 0xE);
    *(u32 *)(arg0 + 0x10) = *(u32 *)(arg1 + 0x10);
    switch (*(u16 *)(arg0 + 0xC) & 0x3000) {
    case 0:
        break;
    case 0x1000:
        *(void **)(arg0 + 0x14) = fn_80146ACC(*(void **)(arg1 + 0x14));
        break;
    case 0x2000:
        *(void **)(arg0 + 0x14) = fn_801469EC(*(void **)(arg1 + 0x14));
        break;
    default:
        fn_8016164C(&lbl_801FF120, 0x22A, (M2C_UNK *)lbl_801A632C);
        break;
    }
    fn_8014F6B4(1);
    return 0;
}

void **fn_80146C94(void **arg0) {
    extern u32 fn_8015B148();
    extern void **fn_8015B08C();
    extern void **fn_80146DA0();
    extern M2C_UNK fn_801615F4(M2C_UNK *, M2C_UNK, M2C_UNK *);
    extern M2C_UNK lbl_801FF120;
    extern M2C_UNK lbl_801FF128;
    void **var_r31;

    if (arg0 != NULL) {
        if ((*arg0 == NULL) || (fn_8015B148(*arg0) == 0U)) {
            var_r31 = fn_80146DA0();
        } else {
            var_r31 = fn_8015B08C();
            if (var_r31 == NULL) {
                fn_801615F4(&lbl_801FF120, 0x247, &lbl_801FF128);
            }
        }
        ((void (*)(void *, void *))((void **)*var_r31)[0x44 / 4])(var_r31, arg0);
        return var_r31;
    }
    return NULL;
}

void fn_80146D2C(void *arg0) {
    void **next;
    while (arg0 != NULL) {
        next = (void **) ((void **)arg0)[1];
        if (arg0 != NULL) {
            ((void (*)(void *))((void **)((void **)arg0)[0])[0x30 / 4])(arg0);
            ((void (*)(void *))((void **)((void **)arg0)[0])[0x34 / 4])(arg0);
        }
        arg0 = next;
    }
}

void *fn_80146DA0(void) {
    extern void *fn_8015B08C();
    extern M2C_UNK fn_801615F4(M2C_UNK *, M2C_UNK, M2C_UNK *);
    extern char lbl_801A62C8[];
    extern M2C_UNK lbl_801FF120;
    extern M2C_UNK lbl_801FF128;
    extern char *lbl_801FFF08;
    void *var_r31;

    var_r31 = fn_8015B08C(lbl_801FFF08 ? lbl_801FFF08 : lbl_801A62C8);
    if (var_r31 == NULL) {
        fn_801615F4(&lbl_801FF120, 0x2A9, &lbl_801FF128);
    }
    return var_r31;
}

typedef struct S146 {
    u8 pad0[4];
    struct S146 *next;
    u8 pad8[4];
    u16 flags;
    u8 padE[6];
    u32 res;
} S146;
void fn_80146DFC(O146 *arg0, E146 **arg1) {
    extern void fn_8014BC2C(void *);
    extern void *fn_80156030(int, u32, int);
    extern M2C_UNK fn_801615F4(M2C_UNK *, M2C_UNK, M2C_UNK *);
    extern char lbl_801A62C8[];
    extern M2C_UNK lbl_801FF120;
    char *base = lbl_801A62C8;
    N146 *n;
    E146 *e;
    u16 *p;
    s32 pad[2];

    if (arg0 == NULL || arg1 == NULL) {
        return;
    }
    for (; arg0 != NULL && *arg1 != NULL; arg0 = arg0->next, arg1++) {
        for (n = arg0->list, e = *arg1; n != NULL && e->id != 0; n = n->next, e++) {
            fn_8014BC2C(n->res);
            n->res = fn_80156030(0, e->id, 0);
            if (n->res == NULL) {
                fn_801615F4(&lbl_801FF120, 0x2CA, (M2C_UNK *)(base + 0xA0));
            }
            if (n->res != NULL) {
                p = &n->res->cnt;
                *p = *p + 1;
                if (*p == 0) {
                    fn_801615F4((M2C_UNK *)(base + 0xAC), 0x9E, (M2C_UNK *)(base + 0xB8));
                }
            }
        }
    }
}

void fn_80146EF8(S146 *arg0, S146 *arg1) {
    extern void fn_80146DFC(u32, u32);
    extern void fn_8014BC2C(u32);
    extern u32 fn_80156030(int, u32, int);
    extern M2C_UNK fn_801615F4(M2C_UNK *, M2C_UNK, M2C_UNK *);
    extern char lbl_801A62C8[];
    extern M2C_UNK lbl_801FF120;
    char *base = lbl_801A62C8;
    u16 *p;
    s32 pad[2];
    while (arg0 != NULL && arg1 != NULL) {
        if (arg0 != NULL && arg1 != NULL) {
            switch (arg0->flags & 0x3000) {
            case 0x2000:
                fn_80146DFC(arg0->res, arg1->res);
                break;
            case 0:
                fn_8014BC2C(arg0->res);
                arg0->res = 0;
                if (arg1->res != 0) {
                    arg0->res = fn_80156030(0, arg1->res, 0);
                    if (arg0->res == 0) {
                        fn_801615F4(&lbl_801FF120, 0x2E5, (M2C_UNK *)(base + 0xE0));
                    }
                    if (arg0->res != 0) {
                        p = (u16 *)(arg0->res + 6);
                        *p = *p + 1;
                        if (*p == 0) {
                            fn_801615F4((M2C_UNK *)(base + 0xAC), 0x9E, (M2C_UNK *)(base + 0xB8));
                        }
                    }
                }
                break;
            }
        }
        arg0 = arg0->next;
        arg1 = arg1->next;
    }
}

void fn_80147018(s32 arg, s32* out0, s32* out1) {
    FnNode* node = (FnNode*)arg;
    s32 s0 = 0;
    s32 s1 = 0;
    s32 acc;
    s32 mul;
    s32 t;
    for (; node != NULL; node = node->next) {
        FnEnt* e = node->ents;
        u8* d;
        s32 i;
        s32 lim;
        acc = 0;
        for (; (t = e->type) != 0xFF; e++) {
            switch (e->a) {
            case 2:
                acc += 1;
                break;
            case 3:
                acc += 2;
                break;
            case 1:
                if ((u32)(t - 0xB) <= 1) {
                    switch (e->c) {
                    case 0:
                    case 3:
                        mul = 2;
                        break;
                    case 1:
                    case 4:
                        mul = 3;
                        break;
                    case 2:
                    case 5:
                        mul = 4;
                        break;
                    }
                } else {
                    switch (e->c) {
                    case 0:
                    case 1:
                        mul = 1;
                        break;
                    case 2:
                    case 3:
                        mul = 2;
                        break;
                    case 4:
                        mul = 4;
                        break;
                    default:
                        goto next;
                    }
                }
                switch (t) {
                case 0:
                    acc += 1;
                    break;
                case 9:
                    if (e->b == 0) {
                        acc += mul * 2;
                    } else {
                        acc += mul * 3;
                    }
                    break;
                case 10:
                    if (e->b == 0) {
                        acc += mul * 3;
                    }
                    break;
                case 11:
                case 12:
                    acc += mul;
                    break;
                case 13:
                case 14:
                case 15:
                case 16:
                case 17:
                case 18:
                case 19:
                case 20:
                    if (e->b == 0) {
                        acc += mul;
                    } else {
                        acc += mul * 2;
                    }
                    break;
                default:
                    goto next;
                }
                break;
            }
        }
        d = node->data;
        lim = node->size << 5;
        if (d != NULL) {
            i = 0;
            while (i < lim) {
                u8 b = d[i];
                s32 op;
                i++;
                op = b & 0xF8;
                if (op != 0) {
                    u32 len = (d[i] << 8) + d[i + 1];
                    s0 += len;
                    i += len * acc + 2;
                    switch (op) {
                    case 0x90:
                        s1 += len / 3;
                        break;
                    case 0x98:
                    case 0xA0:
                        s1 += len - 2;
                        break;
                    case 0x80:
                        s1 += len >> 1;
                        break;
                    }
                }
            }
        }
    next:;
    }
    if (out0 != NULL) {
        *out0 = s0;
    }
    if (out1 != NULL) {
        *out1 = s1;
    }
}

void fn_801472A8(void) {
    M2C_UNK GXClearVtxDesc();
    extern s32 lbl_801FFF1C;
    extern s32 lbl_801FFF20;
    GXClearVtxDesc();
    lbl_801FFF1C = 0;
    lbl_801FFF20 = 0;
}

void fn_801472D4(u8 *arg0) {
    extern void GXSetArray(s32, s32, u8);
    extern u8 *lbl_801FFF1C;
    u8 *p;
    if (lbl_801FFF1C != arg0) {
        p = arg0;
        while (*(s32 *)p != 0xFF) {
            if (*(s32 *)(p + 4) != 1) {
                GXSetArray(*(s32 *)p, *(s32 *)(p + 0x14), (u8)*(u16 *)(p + 0x12));
            }
            p += 0x18;
        }
        lbl_801FFF1C = arg0;
    }
}

extern void GXSetVtxDesc(s32, s32);
extern void GXClearVtxDesc(void);
extern void GXSetVtxAttrFmt(s32, s32, s32, s32, u8);
extern u8 *lbl_801FFF20;
void fn_8014734C(u8 *arg0) {
    s32 *p;
    if (lbl_801FFF20 != *(u8 **)(arg0 + 8)) {
        GXClearVtxDesc();
        p = *(s32 **)(arg0 + 8);
        while (p[0] != 0xFF) {
            GXSetVtxDesc(p[0], p[1]);
            if (p[0] >= 9 || p[0] < 0) {
                GXSetVtxAttrFmt(0, p[0], p[2], p[3], *(u8 *)(p + 4));
            }
            p += 6;
        }
        lbl_801FFF20 = *(u8 **)(arg0 + 8);
    }
}

void fn_801473E8(s32 *p) {
    extern void GXSetArray(s32, s32, u8);
    extern s32 lbl_801FFF1C;
    while (p[0] != 0xFF) {
        if (p[1] != 1 && p[0] != 0x19 && (p[0] >= 0x19 || p[0] >= 0xB || p[0] < 9)) {
            GXSetArray(p[0], p[5], (u8)*(u16 *)((u8 *)p + 0x12));
        }
        p += 6;
    }
    lbl_801FFF1C = 0;
}

void fn_80147468(void *arg0) {
    Ent147468 *e;
    s32 id;
    GXClearVtxDesc();
    e = *(Ent147468 **)((char *)arg0 + 8);
    while ((id = e->id) != 0xFF) {
        switch (id) {
        case 9:
        case 10:
        case 0x19:
            GXSetVtxDesc(*(u32 *)e, 1);
            GXSetVtxAttrFmt(0, *(u32 *)e, e->b, 4, 0);
            break;
        case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8:
            GXSetVtxDesc(*(u32 *)e, e->a);
            break;
        default:
            GXSetVtxDesc(*(u32 *)e, e->a);
            GXSetVtxAttrFmt(0, *(u32 *)e, e->b, e->c, e->d);
            break;
        }
        e++;
    }
    lbl_801FFF20 = 0;
}

void fn_80147538(Fn80147538Obj *obj, s32 a, s32 b, f32 *out) {
    extern char lbl_801FF120;
    extern u8 lbl_801A63B8[];
    extern u8 lbl_801A63E8[];
    extern void fn_801615F4(void *, int, void *);
    extern void fn_8016164C(void *, s32, void *);
    Fn80147538Idx *idx = obj->info;
    u8 *tbl = (u8 *)obj->tables[a];
    u32 i;
    Fn80147538Fmt *fmt;
    s32 type;
    u8 *p;
    s32 sh;
    int pad[4];

    if (idx->idxType == 3) {
        i = (tbl[b * 2] << 8) + tbl[b * 2 + 1];
    } else {
        i = tbl[b];
    }
    if (idx->unk8 != 1) {
        fn_801615F4(&lbl_801FF120, 0x438, lbl_801A63B8);
    }
    fmt = obj->info;
    p = fmt->data + i * fmt->stride;
    type = fmt->type;
    if (type == 4) {
        memcpy(out, p, 0xC);
        return;
    }
    sh = 1 << fmt->shift;
    switch (type) {
    case 0:
        out[0] = (f32)p[0] / (f32)sh;
        out[1] = (f32)p[1] / (f32)sh;
        out[2] = (f32)p[2] / (f32)sh;
        break;
    case 1:
        out[0] = (f32)((s8 *)p)[0] / (f32)sh;
        out[1] = (f32)((s8 *)p)[1] / (f32)sh;
        out[2] = (f32)((s8 *)p)[2] / (f32)sh;
        break;
    case 2:
        out[0] = (f32)((u16 *)p)[0] / (f32)sh;
        out[1] = (f32)((u16 *)p)[1] / (f32)sh;
        out[2] = (f32)((u16 *)p)[2] / (f32)sh;
        break;
    case 3:
        out[0] = (f32)((s16 *)p)[0] / (f32)sh;
        out[1] = (f32)((s16 *)p)[1] / (f32)sh;
        out[2] = (f32)((s16 *)p)[2] / (f32)sh;
        break;
    default:
        fn_8016164C(&lbl_801FF120, 0x463, lbl_801A63E8);
        break;
    }
}

void fn_801478C4(VtxSrc478C4 *src, int a, int b, f32 *out) {
    extern char lbl_801FF120;
    extern char lbl_801A6404[];
    extern char lbl_801A6434[];
    VtxFmt478C4 *idx = src->fmt;
    u8 *tbl = src->idx[a];
    u32 i;
    u8 *p;
    int d;
    int pad[4];
    if (idx->idxType == 3) {
        i = (tbl[b * 2] << 8) + tbl[b * 2 + 1];
    } else {
        i = tbl[b];
    }
    if (idx->unk8 != 0) {
        fn_801615F4(&lbl_801FF120, 0x477, lbl_801A6404);
    }
    p = src->fmt->data + i * src->fmt->stride;
    if (src->fmt->compType == 4) {
        memcpy(out, p, 12);
        return;
    }
    d = 1 << src->fmt->shift;
    switch (src->fmt->compType) {
    case 0:
        out[0] = (f32)p[0] / (f32)d;
        out[1] = (f32)p[1] / (f32)d;
        out[2] = (f32)p[2] / (f32)d;
        break;
    case 1:
        out[0] = (f32)((s8 *)p)[0] / (f32)d;
        out[1] = (f32)((s8 *)p)[1] / (f32)d;
        out[2] = (f32)((s8 *)p)[2] / (f32)d;
        break;
    case 2:
        out[0] = (f32)((u16 *)p)[0] / (f32)d;
        out[1] = (f32)((u16 *)p)[1] / (f32)d;
        out[2] = (f32)((u16 *)p)[2] / (f32)d;
        break;
    case 3:
        out[0] = (f32)((s16 *)p)[0] / (f32)d;
        out[1] = (f32)((s16 *)p)[1] / (f32)d;
        out[2] = (f32)((s16 *)p)[2] / (f32)d;
        break;
    default:
        fn_8016164C(&lbl_801FF120, 0x4A2, lbl_801A6434);
        break;
    }
}

void fn_80147C50(void *arg0, s32 arg1, s32 arg2, f32 *arg3) {
    extern void fn_801615F4(void *, int, void *);
    extern void fn_8016164C(void *, int, void *);
    extern void *memcpy(void *, const void *, unsigned long);
    extern char lbl_801FF120;
    extern char lbl_801A62C8[];
    typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; u8 f10; u8 pad11; u16 f12; u8 *f14; } Fmt;
    typedef struct { char pad[0x14]; Fmt *f14; u8 **f18; } Obj;
    Obj *obj = (Obj *)arg0;
    char *tbl = lbl_801A62C8;
    u8 *base = obj->f18[arg1];
    Fmt *fmt;
    s32 type;
    u32 idx;
    u8 *src;
    s32 scale;
    u32 i;

    if (*(s32 *)obj->f14 != 0x19) {
        fn_801615F4(&lbl_801FF120, 0x4AF, tbl + 0x184);
    }
    if (obj->f14->f4 == 3) {
        idx = (base[arg2 * 2] << 8) + base[arg2 * 2 + 1];
    } else {
        idx = base[arg2];
    }
    if (obj->f14->f8 != 0) {
        fn_801615F4(&lbl_801FF120, 0x4B8, tbl + 0x13C);
    }
    fmt = obj->f14;
    src = fmt->f14 + idx * fmt->f12;
    type = fmt->fC;
    if (type == 4) {
        memcpy(arg3, src, 0x24);
        return;
    }
    scale = 1 << fmt->f10;
    switch (type) {
    case 0:
        for (i = 0; i < 9; i++) {
            arg3[i] = (f32)((u8 *)src)[i] / (f32)scale;
        }
        break;
    case 1:
        for (i = 0; i < 9; i++) {
            arg3[i] = (f32)((s8 *)src)[i] / (f32)scale;
        }
        break;
    case 2:
        for (i = 0; i < 9; i++) {
            arg3[i] = (f32)((u16 *)src)[i] / (f32)scale;
        }
        break;
    case 3:
        for (i = 0; i < 9; i++) {
            arg3[i] = (f32)((s16 *)src)[i] / (f32)scale;
        }
        break;
    default:
        fn_8016164C(&lbl_801FF120, 0x4D7, tbl + 0x16C);
        break;
    }
}

extern char lbl_801A6478[];
typedef struct F48848Obj {
    u16 flags;
    u16 cols;
    s32 rows;
    u8 pad8[8];
    s32 n2;
    s32 *aux;
    s32 pad18;
    union { f32 t; f32 *w; } u;
} F48848Obj;
void fn_80148534(GXVtxDesc148 *desc, f32 *pos, f32 *nrm) {
    int k;
    u8 *p;
    int limit;
    int total;
    u16 n;
    int off;
    int j;
    total = 0;
    limit = desc->count << 5;
    p = desc->data;
    while (total + 3 < limit) {
        u8 b0 = p[0];
        off = 3;
        n = p[2];
        n = (n & 0xFF) | (p[1] << 8);
        if ((b0 & 0xF8) == 0) {
            return;
        }
        GXBegin(b0 & 0xF8, b0 & 7, n);
        for (j = 0; j < n; j++) {
            k = 0;
            for (;; k += 0x18) {
                GXVtxEnt148 *e = (GXVtxEnt148 *)((u8 *)desc->ents + k);
                int idx;
                if (e->attr == 0xFF) {
                    break;
                }
                idx = p[off++];
                switch (e->attr) {
                case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8:
                    *(volatile u8 *)0xCC008000 = idx;
                    break;
                case 9:
                    if (e->type == 3) {
                        u32 lo = p[off++];
                        f32 *v = pos + (u16)((idx << 8) | lo) * 3;
                        f32 z = v[2], y = v[1], x = v[0];
                        *(volatile f32 *)0xCC008000 = x;
                        *(volatile f32 *)0xCC008000 = y;
                        *(volatile f32 *)0xCC008000 = z;
                    }
                    break;
                case 10:
                    if (e->type == 3) {
                        u32 lo = p[off++];
                        f32 *v = nrm + (u16)((idx << 8) | lo) * 3;
                        f32 z = v[2], y = v[1], x = v[0];
                        *(volatile f32 *)0xCC008000 = x;
                        *(volatile f32 *)0xCC008000 = y;
                        *(volatile f32 *)0xCC008000 = z;
                    }
                    break;
                case 25:
                    if (e->type == 3) {
                        f32 *v = nrm + (u16)(((idx << 8) | p[off++]) * 3) * 3;
                        f32 x = v[0], y = v[1], z = v[2];
                        *(volatile f32 *)0xCC008000 = x;
                        *(volatile f32 *)0xCC008000 = y;
                        *(volatile f32 *)0xCC008000 = z;
                        x = v[3]; y = v[4]; z = v[5];
                        *(volatile f32 *)0xCC008000 = x;
                        *(volatile f32 *)0xCC008000 = y;
                        *(volatile f32 *)0xCC008000 = z;
                        x = v[6]; y = v[7]; z = v[8];
                        *(volatile f32 *)0xCC008000 = x;
                        *(volatile f32 *)0xCC008000 = y;
                        *(volatile f32 *)0xCC008000 = z;
                    }
                    break;
                case 11: case 12:
                    if (e->type == 3) {
                        *(volatile u16 *)0xCC008000 = (idx << 8) | p[off++];
                    } else if (e->type == 2) {
                        *(volatile u8 *)0xCC008000 = idx;
                    } else {
                        switch (e->fmt) {
                        case 0: case 3:
                            *(volatile u16 *)0xCC008000 = (idx << 8) | p[off++];
                            break;
                        case 1: case 4: {
                            u8 a = p[off];
                            u8 b = p[off + 1];
                            off += 2;
                            *(volatile u8 *)0xCC008000 = idx;
                            *(volatile u8 *)0xCC008000 = a;
                            *(volatile u8 *)0xCC008000 = b;
                            break;
                        }
                        case 2: case 5: {
                            u8 a = p[off];
                            u8 b = p[off + 1];
                            u8 c = p[off + 2];
                            off += 3;
                            *(volatile u8 *)0xCC008000 = idx;
                            *(volatile u8 *)0xCC008000 = a;
                            *(volatile u8 *)0xCC008000 = b;
                            *(volatile u8 *)0xCC008000 = c;
                            break;
                        }
                        }
                    }
                    break;
                case 13: case 14: case 15: case 16: case 17: case 18: case 19: case 20:
                    if (e->type == 3) {
                        *(volatile u16 *)0xCC008000 = (idx << 8) | p[off++];
                    } else {
                        *(volatile u8 *)0xCC008000 = idx;
                    }
                    break;
                default:
                    if (e->type == 3) {
                        off++;
                    }
                    OSReport(lbl_801A6478);
                    break;
                }
            }
        }
        total += off;
        p += off;
    }
}

void fn_80148848(void *arg0) {
    extern void fn_80147C50(void *, s32, s32, f32 *);
    extern s32 fn_80157BD0(s32);
    extern void fn_801615F4(void *, int, void *);
    extern char lbl_801A62C8[];
    extern char lbl_801FF120;
    extern f32 *lbl_801FFF0C;
    extern f32 *lbl_801FFF10;
    extern u32 lbl_801FFF14;
    extern u32 lbl_801FFF18;
    char *str = lbl_801A62C8;
    F48848Obj *o = *(F48848Obj **)((char *)arg0 + 0x14);
    int mode;
    int i, j, k;
    f32 w;
    int i0;
#define IPOS(x) ((int)(x) < 0 ? 0 : (int)(x))
#define FPOS(x) (0.0 > (x) ? 0.0 : (x))
#define FCLAMP(x) (FPOS(x) < 1.0 ? FPOS(x) : 1.0)

    if (lbl_801FFF14 == 0) {
        lbl_801FFF14 = 0x7D0;
        lbl_801FFF0C = (f32 *)fn_80157BD0(lbl_801FFF14 * 0xC);
    }
    if (lbl_801FFF14 < (u32)o->rows) {
        fn_801615F4(&lbl_801FF120, 0x569, str + 0x244);
    }
    if (o->aux != 0 && lbl_801FFF18 == 0) {
        lbl_801FFF18 = 0x7D0;
        lbl_801FFF10 = (f32 *)fn_80157BD0(lbl_801FFF18 * 0xC);
    }
    if (o->aux != 0) {
        if (*o->aux == 10) {
            if (lbl_801FFF18 < (u32)o->n2) {
                fn_801615F4(&lbl_801FF120, 0x572, str + 0x278);
            }
            mode = 0;
        } else {
            if (lbl_801FFF18 < (u32)(o->n2 * 3)) {
                fn_801615F4(&lbl_801FF120, 0x575, str + 0x2AC);
            }
            mode = 1;
        }
    }
    if (o->flags & 1) {
        f32 ft = o->u.t;
        f32 fr;
        i0 = IPOS(ft) < o->cols - 1 ? IPOS(ft) : o->cols - 1;
        fr = FCLAMP(ft - (f32)i0);
        for (i = 0; i < o->rows; i++) {
            f32 p[3], q[3];
            fn_80147538((void *)o, i0, i, p);
            fn_80147538((void *)o, (i0 + 1 < o->cols - 1) ? i0 + 1 : o->cols - 1, i, q);
            lbl_801FFF0C[i * 3] = fr * (q[0] - p[0]) + p[0];
            lbl_801FFF0C[i * 3 + 1] = fr * (q[1] - p[1]) + p[1];
            lbl_801FFF0C[i * 3 + 2] = fr * (q[2] - p[2]) + p[2];
        }
        if (o->n2 != 0) {
            if (mode != 0) {
                for (i = 0; i < o->n2; i++) {
                    f32 a[9], b[9];
                    fn_80147C50(o, i0, i, a);
                    fn_80147C50(o, (i0 + 1 < o->cols - 1) ? i0 + 1 : o->cols - 1, i, b);
                    for (j = 0; j < 9; j++) {
                        lbl_801FFF10[i * 9 + j] = fr * (b[j] - a[j]) + a[j];
                    }
                }
            } else {
                for (i = 0; i < o->n2; i++) {
                    f32 p[3], q[3];
                    fn_801478C4((void *)o, i0, i, p);
                    fn_801478C4((void *)o, (i0 + 1 < o->cols - 1) ? i0 + 1 : o->cols - 1, i, q);
                    lbl_801FFF10[i * 3] = fr * (q[0] - p[0]) + p[0];
                    lbl_801FFF10[i * 3 + 1] = fr * (q[1] - p[1]) + p[1];
                    lbl_801FFF10[i * 3 + 2] = fr * (q[2] - p[2]) + p[2];
                }
            }
        }
    } else {
        f32 *wt = o->u.w;
        for (i = 0; i < o->rows; i++) {
            f32 p[3];
            fn_80147538((void *)o, 0, i, lbl_801FFF0C + i * 3);
            for (j = 0; j < o->cols; j++) {
                w = wt[j];
                if (0.0 > w) w = 0.0;
                fn_80147538((void *)o, j + 1, i, p);
                lbl_801FFF0C[i * 3] += p[0] * w;
                lbl_801FFF0C[i * 3 + 1] += p[1] * w;
                lbl_801FFF0C[i * 3 + 2] += p[2] * w;
            }
        }
        if (o->n2 != 0) {
            if (mode != 0) {
                for (i = 0; i < o->n2; i++) {
                    f32 a[9];
                    fn_80147C50(o, 0, i, lbl_801FFF10 + i * 9);
                    for (j = 0; j < o->cols; j++) {
                        w = wt[j];
                        if (0.0 > w) w = 0.0;
                        fn_80147C50(o, j + 1, i, a);
                        for (k = 0; k < 9; k++) {
                            lbl_801FFF10[i * 9 + k] += a[k] * w;
                        }
                    }
                }
            } else {
                for (i = 0; i < o->n2; i++) {
                    f32 p[3];
                    fn_801478C4((void *)o, 0, i, lbl_801FFF10 + i * 3);
                    for (j = 0; j < o->cols; j++) {
                        w = wt[j];
                        if (0.0 > w) w = 0.0;
                        fn_801478C4((void *)o, j + 1, i, p);
                        lbl_801FFF10[i * 3] += p[0] * w;
                        lbl_801FFF10[i * 3 + 1] += p[1] * w;
                        lbl_801FFF10[i * 3 + 2] += p[2] * w;
                    }
                }
            }
        }
    }
    fn_80148534((GXVtxDesc148 *)arg0, lbl_801FFF0C, lbl_801FFF10);
}

void fn_80149098(s32 arg0, s32 arg1) {
    extern struct { s32 a; s32 b; s32 c; s32 d; } lbl_801F9A28;
    lbl_801F9A28.a = arg0;
    lbl_801F9A28.b = arg1;
    lbl_801F9A28.c = arg0;
    lbl_801F9A28.d = arg1;
}

extern void GXLoadPosMtxImm(s32, s32);
extern void GXLoadNrmMtxImm(void *, s32);
extern void GXSetCurrentMtx(s32);
extern void GXLoadTexMtxImm(void *, s32, s32);
extern void fn_80153014(s32, void *);
extern s32 fn_8014C834(void);
void fn_801490B0(s32 arg0, s32 arg1, s32 arg2) {
    extern u32 fn_8014C834(void);
    extern struct { u32 a; u32 b; u32 c; u32 d; } lbl_801F9A28;
    extern s32 lbl_801A7120[];
    char sp20[0x30];
    char pad[0xc];
    s32 var_r30;
    s32 *cnt;
    u32 *p = (u32 *)fn_8014C834();
    u32 b = lbl_801F9A28.b;
    if (lbl_801F9A28.a != (u32)p || b != 1) {
        GXSetCurrentMtx(0);
        GXLoadPosMtxImm(arg2, 0);
        cnt = &lbl_801A7120[3];
        var_r30 = 0;
        *cnt = *cnt + 1;
        if (p[5] & 0x80) var_r30 |= 1;
        if (fn_8013A12C(0, 1) != 0) var_r30 |= 3;
        if (fn_8013A12C(0, 2) != 0) var_r30 |= 5;
        if (var_r30 & 1) {
            fn_80153014(arg2, sp20);
            if (p[5] & 0x80) {
                GXLoadNrmMtxImm(sp20, 0);
                *cnt = *cnt + 1;
            }
            if (var_r30 & 6) {
                GXLoadTexMtxImm(sp20, 0x1E, 0);
                *cnt = *cnt + 1;
            }
        }
    }
}

extern u8 lbl_801FF130;
extern u8 lbl_801FF138;
void fn_801491E0(O91E0 *arg0, void *arg1, s32 arg2) {
    extern G9A28 lbl_801F9A28;
    extern s32 lbl_801A7120[];
    char sp84[0x30];
    char sp54[0x30];
    char sp24[0x30];
    char pad[0x10];
    G9A28 *g = &lbl_801F9A28;
    s32 var_r26;
    s32 var_r30 = 0;
    u32 *p = (u32 *)fn_8014C834();
    O91E0b *q;
    u32 gb;
    u32 gd;
    gb = g->b;
    if (g->a != (u32)p && gb != 1) {
        var_r30 |= 1;
    }
    gd = g->d;
    if (g->c != (u32)arg0->f14 && gd != 1) {
        var_r30 |= 2;
    }
    if (var_r30 != 0) {
        var_r26 = 0;
        if (p[5] & 0x80) var_r26 |= 1;
        if (fn_8013A12C(0, 1) != 0) var_r26 |= 3;
        if (fn_8013A12C(0, 2) != 0) var_r26 |= 5;
        var_r30 |= var_r26;
        if ((var_r30 | 1) != 0) {
            GXSetCurrentMtx(0);
            GXLoadPosMtxImm(arg2, 0);
            lbl_801A7120[3] = lbl_801A7120[3] + 1;
            if (var_r30 & 1) {
                fn_80153014(arg2, sp84);
                if (p[5] & 0x80) {
                    GXLoadNrmMtxImm(sp84, 0);
                    lbl_801A7120[3] = lbl_801A7120[3] + 1;
                }
                if (var_r30 & 6) {
                    GXLoadTexMtxImm(sp84, 0x1E, 0);
                    lbl_801A7120[3] = lbl_801A7120[3] + 1;
                }
            }
        }
        if ((var_r30 | 2) != 0) {
            s32 r;
            if ((q = (O91E0b *)arg0->f14) != 0) {
                if (q == 0) {
                    fn_801615F4(&lbl_801FF130, 0x232, &lbl_801FF138);
                }
                r = 0;
                if (!(q->flags & 0x800000) && (q->flags & 0x40)) {
                    r = 1;
                }
                if (r) {
                    fn_8014D598(q);
                }
            }
            PSMTXConcat(arg1, (char *)arg0->f14 + 0x44, sp24);
            GXLoadPosMtxImm((s32)sp24, 3);
            lbl_801A7120[3] = lbl_801A7120[3] + 1;
            if (var_r30 & 1) {
                fn_80153014((s32)sp24, sp54);
                if (p[5] & 0x80) {
                    GXLoadNrmMtxImm(sp54, 3);
                    lbl_801A7120[3] = lbl_801A7120[3] + 1;
                }
                if (var_r30 & 6) {
                    GXLoadTexMtxImm(sp54, 0x21, 0);
                    lbl_801A7120[3] = lbl_801A7120[3] + 1;
                }
            }
        }
    }
}

void fn_80149430(void *a, float *b) {
}

void fn_8014979C(void *arg0) {
    M2C_UNK fn_801490B0();
    M2C_UNK fn_801491E0();
    M2C_UNK fn_80149430();
    s32 temp_r0;

    temp_r0 = M2C_FIELD(arg0, u16 *, 0xC) & 0x3000;
    switch (temp_r0) {                              /* irregular */
    case 0x0:
        if ((u32) M2C_FIELD(arg0, u32 *, 0x14) == 0U) {
            fn_801490B0();
            return;
        }
        fn_801491E0();
        return;
    case 0x1000:
        fn_801490B0();
        return;
    case 0x2000:
        fn_80149430();
        return;
    }
}

extern void fn_80148848(void *);
extern void GXCallDisplayList(s32, s32);
extern char lbl_801A65CC[];
extern char lbl_801FF120;

#pragma push
#pragma dont_inline on
void fn_8014980C(F980Obj *obj, s32 a, s32 b, s32 c) {
    switch (obj->fC & 0xC000) {
    case 0:
        fn_8013CD54(0);
        break;
    case 0x4000:
        fn_8013CD54(1);
        break;
    case 0x8000:
        fn_8013CD54(2);
        break;
    case 0xC000:
        return;
    }
    obj->vt->f40(obj, a, b, c);
    if ((obj->fC & 0x3000) == 0x1000) {
        fn_801473E8(obj->f8);
        fn_80147468(obj);
        if (obj->f14 == 0) {
            fn_801615F4(&lbl_801FF120, 0x778, lbl_801A65CC);
        }
        fn_80148848(obj);
        return;
    }
    fn_801472D4(obj->f8);
    fn_8014734C((u8 *)obj);
    GXCallDisplayList(obj->f10, obj->fE << 5);
}
#pragma pop

void fn_80149950(void *arg0) {
    void fn_8013F8EC();
    void fn_8014BC2C(void *);
    void *fn_80157B10(void *);
    void fn_80157B9C(s32);
    void fn_8015AEB4(void *, s32);
    extern char lbl_801A62C8[];
    void *temp_r31;
    void *var_r30;
    void *var_r29;
    void *temp_r29;

    if (*(u32 *)((char *)arg0 + 0x18) != 0U) {
        fn_8013F8EC();
    }
    switch (*(u16 *)((char *)arg0 + 0xC) & 0x3000) {
    case 0x1000:
        temp_r29 = *(void **)((char *)arg0 + 0x14);
        if (temp_r29 != NULL) {
            if (*(u16 *)temp_r29 & 2) {
                fn_80157B9C(*(s32 *)((char *)temp_r29 + 0x1C));
            }
            if (temp_r29 != NULL) {
                fn_8015AEB4(temp_r29, 0x20);
            }
        }
        break;
    case 0x2000:
        var_r30 = *(void **)((char *)arg0 + 0x14);
        while (var_r30 != NULL) {
            var_r29 = *(void **)((char *)var_r30 + 4);
            while (var_r29 != NULL) {
                temp_r31 = *(void **)var_r29;
                fn_8014BC2C(*(void **)((char *)var_r29 + 4));
                if (var_r29 != NULL) {
                    fn_8015AEB4(var_r29, 0xC);
                }
                var_r29 = temp_r31;
            }
            var_r30 = fn_80157B10(var_r30);
        }
        break;
    case 0x0:
        fn_8014BC2C(*(void **)((char *)arg0 + 0x14));
        break;
    }
    (*(void (**)(void *))(*(char **)(lbl_801A62C8 + 0x14) + 0x30))(arg0);
}

void fn_80149A7C(void *self) {
    extern char lbl_801A62C8[];
    extern u32 lbl_801FFF08;
    extern s32 lbl_801FFF0C;
    extern s32 lbl_801FFF10;
    extern s32 lbl_801FFF14;
    extern s32 lbl_801FFF18;
    extern u8 *lbl_801FFF1C;
    extern u8 *lbl_801FFF20;
    if ((u32)self == lbl_801FFF08) {
        lbl_801FFF08 = 0;
    }
    if ((u32)self == (u32)lbl_801A62C8) {
        lbl_801FFF0C = 0;
        lbl_801FFF14 = 0;
        lbl_801FFF10 = 0;
        lbl_801FFF18 = 0;
        lbl_801FFF1C = 0;
        lbl_801FFF20 = 0;
    }
    (*(void (**)(void *))(*(char **)(lbl_801A62C8 + 0x14) + 0x38))(self);
}

void fn_80149AF0(void) {
    extern char lbl_801A62C8[];
    extern char lbl_801A7620[];
    void fn_8015A960(void *, void *, void *, void *, int, int);
    extern void fn_80149950(void);
    extern void fn_8014980C(void);
    extern void fn_8014979C(void);
    extern void fn_80146BC8(void);
    extern void fn_80146944(void);
    fn_8015A960(lbl_801A62C8, lbl_801A7620, lbl_801A62C8 + 0x318, lbl_801A62C8 + 0x330, 0x4C, 0x1C);
    *(void **)(lbl_801A62C8 + 0x30) = fn_80149950;
    *(void **)(lbl_801A62C8 + 0x38) = fn_80149A7C;
    *(void **)(lbl_801A62C8 + 0x3C) = fn_8014980C;
    *(void **)(lbl_801A62C8 + 0x40) = fn_8014979C;
    *(void **)(lbl_801A62C8 + 0x44) = fn_80146BC8;
    *(void **)(lbl_801A62C8 + 0x48) = fn_80146944;
}
