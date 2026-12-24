/* 0x80013358-0x80013C70. Original file name unknown; boundaries from constant pools. */
#include "common.h"

static inline s32 cnt80013(u32 *p) {
    s32 n = 0;
    while (*p != 0) { p++; n++; }
    return n;
}

typedef struct { s32 a, b, c; } Vec12_13858;
typedef struct { s32 w; } Word13858;
extern void fn_800135B4(void *, u32);
extern s32 fn_8001345C(void *, s32, s32);
extern s32 fn_80142634(void *);
extern void *fn_8000F478(s32, s32);
typedef struct ZSub { u8 pad[8]; u16 flags; u8 padA[2]; struct ZSub *next; } ZSub;
typedef struct ZNode { u16 id; u8 pad2[6]; struct ZNode *next; u8 padC[0x1C]; ZSub *sub; } ZNode;
extern s16 lbl_801AA1F8[];
extern s16 lbl_801AA188[];
void *fn_8000F478(s32 arg0, s32 flags);
extern void fn_80013B80(void);
extern void fn_80013BC4(void);
void *fn_80013358(u8 *arg0, s32 arg1) {
    extern s32 fn_80097E1C(void *);
    extern void *fn_80142730(void *, s32);
    extern void fn_801409F0(void *, f32);
    extern void fn_8014070C(void *, s32);
    extern f32 lbl_80200278;
    extern s16 lbl_801AA188[];
    u8 *t;
    s32 **ent;
    s32 *p;
    u8 *n;
    void *obj;
    u8 *c;
    u8 *list;
    s32 pad[2];

    t = *(u8 **)(arg0 + 0x1C);
    if (t == NULL) {
        return NULL;
    }
    t = *(u8 **)(t + 0x28);
    list = *(u8 **)(t + 8);
    if (arg1 >= fn_80097E1C(t)) {
        return NULL;
    }
    ent = (s32 **)(list + arg1 * 4);
    obj = (void *)fn_80142634((void *)(*ent)[0]);
    p = (s32 *)(*ent)[1];
    if (p != NULL) {
        fn_80142730(obj, *p);
    } else {
        fn_80142730(obj, 0);
    }
    fn_801409F0(obj, lbl_80200278);
    if (!(*(u32 *)((u8 *)lbl_801AA188 + 4) & 0x80)) {
        c = obj;
        while (c != NULL) {
            if (c == NULL) {
                n = NULL;
            } else {
                n = *(u8 **)(c + 0xC);
            }
            if (*(u16 *)(c + 8) & 3) {
                fn_8014070C(c, 0x20);
            }
            c = n;
        }
    }
    return obj;
}

s32 fn_8001345C(void *arg0, s32 arg1, s32 arg2) {
    extern void *fn_8000F478(void *, s32);
    extern s32 fn_80097E1C(void *);
    extern void fn_8014070C(void *, s32);
    extern void fn_801409F0(void *, f32);
    extern void *fn_80142634(s32);
    extern void fn_80142730(void *, s32);
    extern f32 lbl_80200278;
    void **e;
    u8 *n;
    u8 *next;
    s32 *t;
    void **tbl;
    void *obj;
    void *r;

    r = fn_8000F478(arg0, arg2 | 1);
    if (r == NULL) {
        return 0;
    }
    obj = *(void **)((u8 *)r + 0x28);
    tbl = *(void ***)((u8 *)obj + 8);
    if (arg1 >= fn_80097E1C(obj)) {
        return 0;
    }
    e = tbl + arg1;
    r = fn_80142634(**(s32 **)e);
    t = *(s32 **)((u8 *)*e + 4);
    if (t != NULL) {
        fn_80142730(r, *t);
    } else {
        fn_80142730(r, 0);
    }
    fn_801409F0(r, lbl_80200278);
    if (!(*(u32 *)((u8 *)lbl_801AA188 + 4) & 0x80)) {
        n = r;
        while (n != NULL) {
            if (n == NULL) {
                next = NULL;
            } else {
                next = *(u8 **)(n + 0xC);
            }
            if (*(u16 *)(n + 8) & 3) {
                fn_8014070C(n, 0x20);
            }
            n = next;
        }
    }
    return (s32)r;
}

s32 fn_80013564(void) {
    return 0;
}

s32 fn_8001356C(void) {
    s32 var_r31;

    var_r31 = 0;
loop_1:
    if (fn_8016317C(0x6000) != 0U) {
        fn_8016247C();
        var_r31 += 1;
        goto loop_1;
    }
    return var_r31;
}

void fn_800135B4(void *arg0, u32 arg1) {
    if (arg1 == 0) {
        if (lbl_801AA1F8[0] == 0) {
            fn_8014097C(*(void **)((u8 *)arg0 + 0x28));
        }
        fn_8014179C(*(void **)((u8 *)arg0 + 0x28));
        fn_80145108();
        fn_80141220();
    }
}

void fn_80140724(void *, s32);
void *fn_80142174(void);
void fn_8014070C(void *, s32);
void fn_80141FE4(void *, s32 *);
s32 fn_8001360C(s32 unused) {
    extern ZNode **lbl_801FFFEC;
    extern u8 lbl_801FFFC8;
    s32 i;
    ZNode *n;
    ZSub *s;
    ZSub *next;
    u8 pad[8];
    for (i = 0; i <= lbl_801FFFC8; i++) {
        for (n = lbl_801FFFEC[i & 0xFF]; n != 0; n = n->next) {
            if (n->id == 0x6000) {
                if (n == 0) {
                    break;
                }
                for (s = n->sub; s != 0; s = next) {
                    next = (s == 0) ? 0 : s->next;
                    if (s->flags & 3) {
                        fn_80140724(s, 0x20);
                    }
                }
            }
        }
    }
    return i;
}

s32 fn_800136C8(s32 unused) {
    extern ZNode **lbl_801FFFEC;
    extern u8 lbl_801FFFC8;
    s32 i;
    ZNode *n;
    ZSub *s;
    ZSub *next;
    u8 pad[8];
    for (i = 0; i <= lbl_801FFFC8; i++) {
        for (n = lbl_801FFFEC[i & 0xFF]; n != 0; n = n->next) {
            if (n->id == 0x6000) {
                if (n == 0) {
                    break;
                }
                for (s = n->sub; s != 0; s = next) {
                    next = (s == 0) ? 0 : s->next;
                    if (s->flags & 3) {
                        fn_8014070C(s, 0x20);
                    }
                }
            }
        }
    }
    return i;
}

s32 fn_80013784(void) {
    extern void fn_8014070C(s32, s32);
    extern void fn_80141FAC(s32, Word13858 *);
    extern s32 fn_80142174();
    extern Word13858 lbl_8020027C;
    Word13858 sp14 = lbl_8020027C;
    Word13858 sp10;
    s32 pad[2];
    s32 r31;

    r31 = fn_80142174();
    fn_8014070C(r31, 0);
    fn_80141FAC(r31, (sp10 = sp14, &sp10));
    return r31;
}

void *fn_800137D8(void) {
    typedef struct { s32 v; } W;
    typedef struct { s32 a, b, c; } W3;
    extern W lbl_80200280;
    extern W3 lbl_80178880;
    W sp20 = lbl_80200280;
    W3 sp14 = lbl_80178880;
    W sp10;
    W pad[2];
    void *r = fn_80142174();
    fn_8014070C(r, 5);
    fn_80141FAC(r, (s32 *)(sp10 = sp20, &sp10));
    fn_80141FE4(r, (s32 *)&sp14);
    return r;
}

s32 fn_80013858(s32 arg0, s32 arg1) {
    extern void fn_8014070C(s32, s32);
    extern void fn_80141FAC(s32, Word13858 *);
    extern void fn_80141FCC(s32, s32, f32, f32);
    extern void fn_80141FE4(s32, Vec12_13858 *);
    extern s32 fn_80142174();
    extern Vec12_13858 lbl_8017888C;
    extern f32 lbl_80200278;
    extern Word13858 lbl_80200284;
    extern f32 lbl_80200288;
    Word13858 sp20 = lbl_80200284;
    f32 f31 = lbl_80200278;
    f32 f30 = lbl_80200288;
    Vec12_13858 v = lbl_8017888C;
    Word13858 sp10;
    s32 r31;

    r31 = fn_80142174();
    fn_8014070C(r31, 6);
    fn_80141FAC(r31, (sp10 = sp20, &sp10));
    fn_80141FE4(r31, &v);
    fn_80141FCC(r31, 0, f30, f31);
    return r31;
}

s32 fn_80013904(void) {
    extern void fn_8014070C(s32, s32);
    extern void fn_80141FAC(s32, Word13858 *);
    extern void fn_80141FB8(s32, s32, f32);
    extern void fn_80141FCC(s32, s32, f32, f32);
    extern void fn_80141FE4(s32, Vec12_13858 *);
    extern void fn_801420AC(s32, Vec12_13858 *);
    extern s32 fn_80142174();
    extern Vec12_13858 lbl_80178898;
    extern Vec12_13858 lbl_801788A4;
    extern f32 lbl_80200278;
    extern f32 lbl_80200288;
    extern Word13858 lbl_8020028C;
    extern f32 lbl_80200290;
    Word13858 sp2c = lbl_8020028C;
    f32 f31 = lbl_80200290;
    f32 f30 = lbl_80200278;
    Vec12_13858 v2 = lbl_80178898;
    f32 f29 = lbl_80200288;
    Vec12_13858 v1 = lbl_801788A4;
    Word13858 sp10;
    s32 pad[2];
    s32 r31;

    r31 = fn_80142174();
    fn_8014070C(r31, 7);
    fn_80141FAC(r31, (sp10 = sp2c, &sp10));
    fn_80141FE4(r31, &v2);
    fn_801420AC(r31, &v1);
    fn_80141FCC(r31, 0, f29, f30);
    fn_80141FB8(r31, 0, f31);
    return r31;
}

void *fn_800139F8(u8 *arg0) {
    extern void *fn_8015711C(s32);
    extern s32 lbl_801FF4F0;
    u8 *a = *(u8 **)(arg0 + 0x1c);
    s32 *b;
    u8 *r;
    if (a == NULL) {
        return NULL;
    }
    b = *(s32 **)(*(u8 **)(a + 0x28) + 0xc);
    if (b == NULL) {
        return NULL;
    }
    r = fn_8015711C(*b);
    lbl_801FF4F0 = (s32)r;
    if (r != NULL) {
        *(s32 *)(r + 8) = 4;
    }
    return r;
}

void *fn_80013A5C(s32 arg0, s32 arg1) {
    extern void *fn_8015711C(s32);
    extern s32 lbl_801FF4F0;
    u8 *a = fn_8000F478(arg0, arg1 | 1);
    s32 *b;
    u8 *r;
    if (a == NULL) {
        return NULL;
    }
    b = *(s32 **)(*(u8 **)(a + 0x28) + 0xc);
    if (b == NULL) {
        return NULL;
    }
    r = fn_8015711C(*b);
    lbl_801FF4F0 = (s32)r;
    if (r != NULL) {
        *(s32 *)(r + 8) = 4;
    }
    return r;
}

s32 fn_80013AC4(void) {
    return 0;
}

s32 fn_80013ACC(void) {
    extern s32 lbl_801FF4F0;
    s32 var_r31;

    var_r31 = 0;
loop_1:
    if (fn_8016317C(0x7000) != 0U) {
        fn_8016247C();
        var_r31 += 1;
        goto loop_1;
    }
    fn_80156E5C(0);
    lbl_801FF4F0 = 0;
    return var_r31;
}

void fn_80013B24(u8 *arg0) {
    extern s16 lbl_801AA188[];
    extern s32 lbl_801FF4F0;
    extern void fn_80156E5C(s32);
    s32 pad[2];
    s32 v = *(s32 *)(arg0 + 0x28);
    if (*(u32 *)((u8 *)lbl_801AA188 + 4) & 0x100) {
        fn_80156E5C(v);
        lbl_801FF4F0 = v;
        return;
    }
    fn_80156E5C(0);
    lbl_801FF4F0 = 0;
}

void fn_80013B80(void) {
    extern s16 lbl_801AA188[];
    extern s32 lbl_801FF4F0;
    extern void fn_80156E5C(s32);
    if (*(u32 *)((u8 *)lbl_801AA188 + 4) & 0x100) {
        fn_80156E5C(lbl_801FF4F0);
    } else {
        fn_80156E5C(0);
    }
}

void fn_80013BC4(void) {
    M2C_UNK fn_80156E5C(M2C_UNK);
    fn_80156E5C(0);
}

s32 fn_80013BE8(void *arg0) {
    u32 **t = *(u32 ***)((char *)arg0 + 0x20);
    if (t[1] != NULL) return cnt80013(t[1]);
    if (t[2] != NULL) return cnt80013(t[2]);
    if (t[3] != NULL) return cnt80013(t[3]);
}
