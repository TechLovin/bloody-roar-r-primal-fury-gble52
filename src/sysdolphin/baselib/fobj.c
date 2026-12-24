/* 0x801458F8-0x80146944. File name from an assert. */
#include "common.h"

typedef struct Node145A40 {
    struct Node145A40 *next;
    s32 f4;
    s32 f8;
    u8 pad[4];
    u8 flags;
    u8 f11;
    u8 f12;
    u8 pad2[3];
    s16 f16;
    s16 f18;
    s16 f1A;
    f32 f1C;
    f32 f20;
    f32 f24;
    f32 f28;
    f32 f2C;
} Node145A40;
extern void fn_801615F4(void *, int, void *);
extern void fn_801615F4(void *, int, void *);
typedef struct {
    u8 pad0[0x10];
    u8 flags;
    u8 pad11;
    u8 mode;
    u8 id;
    u8 pad14[6];
    u16 count;
    f32 a;
    f32 b;
    f32 c;
    f32 d;
    f32 e;
} Fn145DDC;
extern void fn_80145AE4(void *, s32, s32, f32);
extern void fn_80146638(void *, s32, s32, f32);
extern void fn_801615F4(void *, int, void *);
void *fn_80154220(void *);
extern s32 fn_8013F7BC(s32);
typedef struct CpySrc { struct CpySrc *child; s32 f4; f32 f8; u8 c, d, e, padF; s32 f10; } CpySrc;
typedef struct CpyDst { struct CpyDst *child; s32 pad4; s32 f8; s32 fC; u8 f10; u8 pad11[2]; u8 f13, f14, f15; u8 pad16[2]; s16 f18; } CpyDst;
extern void *fn_801467B4(void);
void fn_801615F4(void *, int, void *);
void fn_8013F8EC(void *);
void fn_801543A0(void *, int, int);
typedef struct Obj8013F8EC {
    char pad[0x14];
    void *unk14;
    void *unk18;
} Obj8013F8EC;
void fn_8013F8EC(void *);
void fn_8013F8EC(void *);
void fn_8013F8EC();
s32 fn_8013F7BC(s32);
void fn_8013F570(void *, f32);
void fn_8013F570(void *arg0, f32 farg0);
s32 fn_8013F7BC(s32 a0);
typedef struct N8014683C {
    s32 unk0;
    struct N8014683C *next;
    s32 pad[4];
    void *unk18;
} N8014683C;
typedef struct M8014683C {
    struct M8014683C *next;
    s32 unk4;
} M8014683C;
void fn_8013F8EC(Obj8013F8EC *arg0);
void *fn_801458F8(void) {
    extern char lbl_801F99F8[];
    return lbl_801F99F8;
}

void fn_80145904(void) {
    extern char lbl_801F99F8[];
    void fn_801543A0(void *, int, int);
    fn_801543A0(lbl_801F99F8, 0x30, 4);
}

void fn_80145934(u32 arg0) {
    M2C_UNK fn_80146810();
    if (arg0 != 0U) {
        fn_80146810();
    }
}

void fn_8014595C(void **arg0) {
    void fn_80145934(u32);
    void fn_80146810(s32);
    u32 *a;
    u32 *b;
    u32 *c;
    if (arg0 != NULL) {
        a = *(u32 **)arg0;
        if (a != NULL) {
            b = (u32 *)*a;
            if (b != NULL) {
                c = (u32 *)*b;
                if (c != NULL) {
                    fn_8014595C((void **)*c);
                    fn_80145934((u32)c);
                }
                if (b != NULL) {
                    fn_80146810((s32)b);
                }
            }
            if (a != NULL) {
                fn_80146810((s32)a);
            }
        }
        if (arg0 != NULL) {
            fn_80146810((s32)arg0);
        }
    }
}

int fn_80145A04(unsigned char *arg0, int arg1) {
    if (arg0 != NULL) {
        arg0[0x10] = (arg0[0x10] & 0xF0) | (arg1 & 0xF);
    }
    return arg1;
}

s32 fn_80145A24(void *arg0) {
    if (arg0 == NULL) {
        return 0;
    }
    return M2C_FIELD(arg0, u8 *, 0x10) & 0xF;
}

void fn_80145A40(Node145A40 *p, f32 arg) {
    if (p != NULL) {
        while (p != NULL) {
            if (p != NULL) {
                p->f4 = p->f8;
                p->f1C = (f32)p->f18 + arg;
                p->f11 = 0;
                p->f12 = 0;
                p->flags &= ~0x40;
                p->f16 = 0;
                p->f1A = 0;
                p->f20 = 0.0f;
                p->f24 = 0.0f;
                p->f28 = 0.0f;
                p->f2C = 0.0f;
                if (p != NULL) {
                    p->flags = (p->flags & 0xF0) | 1;
                }
            }
            p = p->next;
        }
    }
}

void fn_80145AE4(void *arg0, s32 arg1, s32 arg2, f32 farg0) {
    extern void fn_80145F9C(void *, s32, s32, f32);

    for (; arg0 != NULL; arg0 = *(void **)arg0) {
        if (arg0 != NULL) {
            if (*(u8 *)((char *)arg0 + 0x12) == 6) {
                fn_80145F9C(arg0, arg1, arg2, farg0);
            }
            if (arg0 != NULL) {
                *(u8 *)((char *)arg0 + 0x10) &= 0xF0;
            }
        }
    }
}

f32 fn_80145B7C(u8 **p, u8 mode) {
    s32 v;
    f32 n;
    s32 d;
    u8 *q;
    if (mode == 0) {
        v = *(*p)++;
        v |= *(*p)++ << 8;
        v |= *(*p)++ << 16;
        v |= *(*p)++ << 24;
        return *(f32 *)&v;
    }
    d = 1 << (mode & 0x1F);
    switch (mode & 0xE0) {
    case 0x60:
        q = *p;
        n = (s8)*q;
        *p = q + 1;
        break;
    case 0x80:
        q = *p;
        n = *q;
        *p = q + 1;
        break;
    case 0x20:
        q = *p;
        n = (s32)((((s8)q[1]) << 8) | q[0]);
        *p = q + 2;
        break;
    case 0x40:
        q = *p;
        n = (s32)((q[1] << 8) | q[0]);
        *p = q + 2;
        break;
    default:
        return 0.0f;
    }
    return n / (f32)d;
}

s32 fn_80145D48(u8 **arg0) {
    s32 var_r5;
    s32 var_r6;
    u8 *temp_r4;
    u8 *temp_r4_4;
    u8 temp_r4_2;
    u8 temp_r4_3;

    temp_r4 = *arg0;
    var_r6 = 3;
    *arg0 = temp_r4 + 1;
    temp_r4_2 = *temp_r4;
    var_r5 = ((temp_r4_2 >> 4U) & 7) + 1;
    if (!(temp_r4_2 & 0x80)) {
        return var_r5;
    }
    do {
        temp_r4_4 = *arg0;
        *arg0 = temp_r4_4 + 1;
        temp_r4_3 = *temp_r4_4;
        var_r5 += (temp_r4_3 & 0x7F) << var_r6;
        var_r6 += 7;
    } while (temp_r4_3 & 0x80);
    return var_r5;
}

void fn_80145DA4(void *arg0) {
    u8 *p = (u8 *)arg0;
    if (!(p[0x10] & 0x40)) {
        return;
    }
    p[0x12] = p[0x11];
    p[0x10] &= ~0x40;
    p[0x10] |= 0x80;
    *(f32 *)(p + 0x20) = *(f32 *)(p + 0x24);
}

extern f32 fn_801522FC(f32, f32, f32, f32, f32, f32);
extern f32 lbl_80201B78;
void fn_80145DDC(Fn145DDC *p, s32 arg1, void (*cb)(s32, u8, f32 *)) {
    f32 w[2];
    f32 v;
    if (cb == NULL) return;
    switch (p->mode) {
    case 6:
        if (p->flags & 0x80) {
            v = p->b;
            p->flags &= ~0x80;
            break;
        }
        return;
    case 1:
        v = (p->a >= (f32)p->count) ? p->c : p->b;
        break;
    case 2:
        if (p->flags & 0x20) {
            p->flags &= ~0x20;
            if (p->count != 0) {
                p->d = (p->c - p->b) / (f32)p->count;
            } else {
                p->d = lbl_80201B78;
                p->b = p->c;
            }
        }
        v = p->d * p->a + p->b;
        break;
    case 3:
    case 4:
    case 5:
        if (p->count != 0) {
            v = fn_801522FC(1.0 / p->count, p->a, p->b, p->c, p->d, p->e);
        } else {
            v = p->c;
        }
        break;
    default:
        break;
    }
    cb(arg1, p->id, &v);
}

#pragma push
#pragma dont_inline on
void fn_80145F9C(void *arg0, s32 arg1, s32 arg2, f32 farg0) {
    extern char lbl_801A6280[];
    extern char lbl_801FF110;
    extern f64 lbl_80201B98;
    typedef struct {
        u8 pad0[4];
        u8 *cur;
        u8 *base;
        u32 size;
        u8 flags;
        u8 cmd;
        u8 prev;
        u8 pad13;
        u8 m0;
        u8 m1;
        u16 cnt;
        u8 pad18[2];
        u16 dur;
        f32 time;
        f32 f20;
        f32 f24;
        f32 f28;
        f32 f2C;
    } N;
    typedef void (*CB)(s32, u8, f32 *);
    N *p = arg0;
    char *str = lbl_801A6280;
    f32 zero = lbl_80201B78;
    f32 carry = lbl_80201B78;
    u32 s;
    s32 st;
    s32 k;
    u32 v;
    s32 sh;
    u8 b;

    if (p != NULL) {
        s = fn_80145A24(p);
    } else {
        s = 0;
    }
    if (s == 0) return;
    p->time = p->time + farg0;
    if (p->time < lbl_80201B98) return;
    while (1) {
        switch (s) {
        case 6:
            p->time = p->time + carry;
            if (p->flags & 0x40) {
                p->prev = p->cmd;
                p->flags &= ~0x40;
                p->flags |= 0x80;
                p->f20 = p->f24;
            }
            fn_80145DDC((void *)p, arg1, (CB)arg2);
            return;
        default:
            if ((u32)(p->cur - p->base) >= p->size) {
                s = 6;
                break;
            }
            p->prev = p->cmd;
            if (p->cnt == 0) {
                p->cmd = *p->cur & 0xF;
                p->cnt = fn_80145D48(&p->cur);
            }
            p->cnt = p->cnt - 1;
            switch (p->cmd) {
            case 1:
            case 2:
                st = (p != NULL) ? (p->flags & 0xF) : 0;
                k = ((u32)(st - 1) <= 1) ? 1 : 0;
                if (k == 0) fn_801615F4(&lbl_801FF110, p->cmd == 1 ? 0x17F : 0x193, str + 0x18);
                p->f20 = p->f24;
                p->f24 = fn_80145B7C(&p->cur, p->m0);
                if (p->prev != 5) {
                    p->f28 = p->f2C;
                    p->f2C = zero;
                }
                s = (st == 1) ? 3 : 4;
                if (p != NULL) p->flags = (p->flags & 0xF0) | (s & 0xF);
                break;
            case 3:
                st = (p != NULL) ? (p->flags & 0xF) : 0;
                k = ((u32)(st - 1) <= 1) ? 1 : 0;
                if (k == 0) fn_801615F4(&lbl_801FF110, 0x1A7, str + 0x18);
                p->f20 = p->f24;
                p->f28 = p->f2C;
                p->f24 = fn_80145B7C(&p->cur, p->m0);
                p->f2C = zero;
                s = fn_80145A04((u8 *)p, (st == 1) ? 3 : 4);
                break;
            case 4:
                st = (p != NULL) ? (p->flags & 0xF) : 0;
                k = ((u32)(st - 1) <= 1) ? 1 : 0;
                if (k == 0) fn_801615F4(&lbl_801FF110, 0x1B9, str + 0x18);
                p->f20 = p->f24;
                p->f24 = fn_80145B7C(&p->cur, p->m0);
                p->f28 = p->f2C;
                p->f2C = fn_80145B7C(&p->cur, p->m1);
                s = fn_80145A04((u8 *)p, (st == 1) ? 3 : 4);
                break;
            case 5:
                st = (p != NULL) ? (p->flags & 0xF) : 0;
                k = ((u32)(st - 1) <= 1) ? 1 : 0;
                if (k == 0) fn_801615F4(&lbl_801FF110, 0x1CC, str + 0x18);
                p->f28 = p->f2C;
                p->f2C = fn_80145B7C(&p->cur, p->m1);
                s = fn_80145A24(p);
                break;
            case 6:
                st = (p != NULL) ? (p->flags & 0xF) : 0;
                k = ((u32)(st - 1) <= 1) ? 1 : 0;
                if (k == 0) fn_801615F4(&lbl_801FF110, 0x1E9, str + 0x18);
                fn_80145DA4(p);
                p->f24 = fn_80145B7C(&p->cur, p->m0);
                p->flags |= 0x40;
                s = fn_80145A04((u8 *)p, (st == 1) ? 3 : 4);
                break;
            default:
                s = 0;
                break;
            }
            break;
        case 3:
            if (p->flags & 0x80) fn_80145DDC((void *)p, arg1, (CB)arg2);
            st = (p != NULL) ? (p->flags & 0xF) : 0;
            if (st != 3) fn_801615F4(&lbl_801FF110, 0x16C, str);
            if ((u32)(p->cur - p->base) >= p->size) {
                s = 6;
                break;
            }
            v = 0;
            sh = 0;
            do {
                b = *p->cur++;
                v |= (b & 0x7F) << sh;
                sh += 7;
            } while (b & 0x80);
            p->dur = v;
            p->flags |= 0x20;
            if (p != NULL) p->flags = (p->flags & 0xF0) | 2;
            s = 2;
            break;
        case 4:
            if ((f32)p->dur <= p->time) {
                s = 3;
                carry = (f32)p->dur;
                p->time = p->time - (f32)p->dur;
                if (p != NULL) p->flags = (p->flags & 0xF0) | 3;
                break;
            }
            fn_80145DDC((void *)p, arg1, (CB)arg2);
            if (p != NULL) {
                p->flags = (p->flags & 0xF0) | 5;
                return;
            }
            return;
        case 5:
            s = 4;
            if (p != NULL) p->flags = (p->flags & 0xF0) | 4;
            break;
        case 0:
            return;
        }
    }
}
#pragma pop

void fn_80146638(void *arg0, s32 arg1, s32 arg2, f32 farg0) {
    void *p;
    for (p = arg0; p != NULL; p = *(void **)p) {
        fn_80145F9C(p, arg1, arg2, farg0);
    }
}

CpyDst *fn_801466A8(CpySrc *src) {
    CpyDst *dst;
    CpyDst *child;
    CpySrc *sc;
    if (src != NULL) {
        dst = fn_801467B4();
        sc = src->child;
        if (sc != NULL) {
            child = fn_801467B4();
            child->child = fn_801466A8(sc->child);
            child->f18 = (s16)sc->f8;
            child->f13 = sc->c;
            child->f14 = sc->d;
            child->f15 = sc->e;
            child->f8 = sc->f10;
            child->fC = sc->f4;
            child->f10 = 0;
        } else {
            child = NULL;
        }
        dst->child = child;
        dst->f18 = (s16)src->f8;
        dst->f13 = src->c;
        dst->f14 = src->d;
        dst->f15 = src->e;
        dst->f8 = src->f10;
        dst->fC = src->f4;
        dst->f10 = 0;
        return dst;
    }
    return NULL;
}

void *fn_801467B4(void) {
    extern char lbl_801F99F8[];
    extern char lbl_801FF110;
    extern char lbl_801FF118;
    void *p = (void *)fn_80154220(lbl_801F99F8);
    if (p == 0) {
        fn_801615F4(&lbl_801FF110, 0x2F3, &lbl_801FF118);
    }
    memset(p, 0, 0x30);
    return p;
}

extern char lbl_801F99F8[];
void fn_80154378(void *, s32);
void fn_80146810(s32 arg0) {
    extern char lbl_801F99F8[];
    void fn_80154378(void *, s32);
    fn_80154378(lbl_801F99F8, arg0);
}

void fn_8014683C(N8014683C *a, M8014683C *b) {
    N8014683C *p;
    M8014683C *q;
    if (a == NULL || b == NULL) {
        return;
    }
    for (p = a, q = b; p != NULL; p = p->next, q = (q != NULL) ? q->next : NULL) {
        if (p != NULL) {
            if (p->unk18 != NULL) {
                fn_8013F8EC(p->unk18);
            }
            p->unk18 = (void *)fn_8013F7BC(q->unk4);
        }
    }
}

void fn_801468D0(N8014683C *arg0, u32 arg1, f32 farg0) {
    N8014683C *p;
    if (arg0 != NULL) {
        for (p = arg0; p != NULL; p = p->next) {
            if (p != NULL && (arg1 & 8) != 0) {
                fn_8013F570(p->unk18, farg0);
            }
        }
    }
}
