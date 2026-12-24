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
extern s32 HSD_LObjLoadDesc(void *);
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
    extern void *HSD_LObjAddAnimAll(void *, s32);
    extern void HSD_LObjReqAnimAll(void *, f32);
    extern void HSD_LObjSetFlags(void *, s32);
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
    obj = (void *)HSD_LObjLoadDesc((void *)(*ent)[0]);
    p = (s32 *)(*ent)[1];
    if (p != NULL) {
        HSD_LObjAddAnimAll(obj, *p);
    } else {
        HSD_LObjAddAnimAll(obj, 0);
    }
    HSD_LObjReqAnimAll(obj, lbl_80200278);
    if (!(*(u32 *)((u8 *)lbl_801AA188 + 4) & 0x80)) {
        c = obj;
        while (c != NULL) {
            if (c == NULL) {
                n = NULL;
            } else {
                n = *(u8 **)(c + 0xC);
            }
            if (*(u16 *)(c + 8) & 3) {
                HSD_LObjSetFlags(c, 0x20);
            }
            c = n;
        }
    }
    return obj;
}

s32 fn_8001345C(void *arg0, s32 arg1, s32 arg2) {
    extern void *fn_8000F478(void *, s32);
    extern s32 fn_80097E1C(void *);
    extern void HSD_LObjSetFlags(void *, s32);
    extern void HSD_LObjReqAnimAll(void *, f32);
    extern void *HSD_LObjLoadDesc(s32);
    extern void HSD_LObjAddAnimAll(void *, s32);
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
    r = HSD_LObjLoadDesc(**(s32 **)e);
    t = *(s32 **)((u8 *)*e + 4);
    if (t != NULL) {
        HSD_LObjAddAnimAll(r, *t);
    } else {
        HSD_LObjAddAnimAll(r, 0);
    }
    HSD_LObjReqAnimAll(r, lbl_80200278);
    if (!(*(u32 *)((u8 *)lbl_801AA188 + 4) & 0x80)) {
        n = r;
        while (n != NULL) {
            if (n == NULL) {
                next = NULL;
            } else {
                next = *(u8 **)(n + 0xC);
            }
            if (*(u16 *)(n + 8) & 3) {
                HSD_LObjSetFlags(n, 0x20);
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
        HSD_GObjFree();
        var_r31 += 1;
        goto loop_1;
    }
    return var_r31;
}

void fn_800135B4(void *arg0, u32 arg1) {
    if (arg1 == 0) {
        if (lbl_801AA1F8[0] == 0) {
            HSD_LObjAnimAll(*(void **)((u8 *)arg0 + 0x28));
        }
        fn_8014179C(*(void **)((u8 *)arg0 + 0x28));
        HSD_CObjGetCurrent();
        HSD_LObjSetupInit();
    }
}

void HSD_LObjClearFlags(void *, s32);
void *HSD_LObjAlloc(void);
void HSD_LObjSetFlags(void *, s32);
void HSD_LObjSetPosition(void *, s32 *);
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
                        HSD_LObjClearFlags(s, 0x20);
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
                        HSD_LObjSetFlags(s, 0x20);
                    }
                }
            }
        }
    }
    return i;
}

s32 fn_80013784(void) {
    extern void HSD_LObjSetFlags(s32, s32);
    extern void HSD_LObjSetColor(s32, Word13858 *);
    extern s32 HSD_LObjAlloc();
    extern Word13858 lbl_8020027C;
    Word13858 sp14 = lbl_8020027C;
    Word13858 sp10;
    s32 pad[2];
    s32 r31;

    r31 = HSD_LObjAlloc();
    HSD_LObjSetFlags(r31, 0);
    HSD_LObjSetColor(r31, (sp10 = sp14, &sp10));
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
    void *r = HSD_LObjAlloc();
    HSD_LObjSetFlags(r, 5);
    HSD_LObjSetColor(r, (s32 *)(sp10 = sp20, &sp10));
    HSD_LObjSetPosition(r, (s32 *)&sp14);
    return r;
}

s32 fn_80013858(s32 arg0, s32 arg1) {
    extern void HSD_LObjSetFlags(s32, s32);
    extern void HSD_LObjSetColor(s32, Word13858 *);
    extern void HSD_LObjSetDistAttn(s32, s32, f32, f32);
    extern void HSD_LObjSetPosition(s32, Vec12_13858 *);
    extern s32 HSD_LObjAlloc();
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

    r31 = HSD_LObjAlloc();
    HSD_LObjSetFlags(r31, 6);
    HSD_LObjSetColor(r31, (sp10 = sp20, &sp10));
    HSD_LObjSetPosition(r31, &v);
    HSD_LObjSetDistAttn(r31, 0, f30, f31);
    return r31;
}

s32 fn_80013904(void) {
    extern void HSD_LObjSetFlags(s32, s32);
    extern void HSD_LObjSetColor(s32, Word13858 *);
    extern void HSD_LObjSetSpot(s32, s32, f32);
    extern void HSD_LObjSetDistAttn(s32, s32, f32, f32);
    extern void HSD_LObjSetPosition(s32, Vec12_13858 *);
    extern void HSD_LObjSetInterest(s32, Vec12_13858 *);
    extern s32 HSD_LObjAlloc();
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

    r31 = HSD_LObjAlloc();
    HSD_LObjSetFlags(r31, 7);
    HSD_LObjSetColor(r31, (sp10 = sp2c, &sp10));
    HSD_LObjSetPosition(r31, &v2);
    HSD_LObjSetInterest(r31, &v1);
    HSD_LObjSetDistAttn(r31, 0, f29, f30);
    HSD_LObjSetSpot(r31, 0, f31);
    return r31;
}

void *fn_800139F8(u8 *arg0) {
    extern void *HSD_FogLoadDesc(s32);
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
    r = HSD_FogLoadDesc(*b);
    lbl_801FF4F0 = (s32)r;
    if (r != NULL) {
        *(s32 *)(r + 8) = 4;
    }
    return r;
}

void *fn_80013A5C(s32 arg0, s32 arg1) {
    extern void *HSD_FogLoadDesc(s32);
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
    r = HSD_FogLoadDesc(*b);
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
        HSD_GObjFree();
        var_r31 += 1;
        goto loop_1;
    }
    HSD_FogSet(0);
    lbl_801FF4F0 = 0;
    return var_r31;
}

void fn_80013B24(u8 *arg0) {
    extern s16 lbl_801AA188[];
    extern s32 lbl_801FF4F0;
    extern void HSD_FogSet(s32);
    s32 pad[2];
    s32 v = *(s32 *)(arg0 + 0x28);
    if (*(u32 *)((u8 *)lbl_801AA188 + 4) & 0x100) {
        HSD_FogSet(v);
        lbl_801FF4F0 = v;
        return;
    }
    HSD_FogSet(0);
    lbl_801FF4F0 = 0;
}

void fn_80013B80(void) {
    extern s16 lbl_801AA188[];
    extern s32 lbl_801FF4F0;
    extern void HSD_FogSet(s32);
    if (*(u32 *)((u8 *)lbl_801AA188 + 4) & 0x100) {
        HSD_FogSet(lbl_801FF4F0);
    } else {
        HSD_FogSet(0);
    }
}

void fn_80013BC4(void) {
    M2C_UNK HSD_FogSet(M2C_UNK);
    HSD_FogSet(0);
}

s32 fn_80013BE8(void *arg0) {
    u32 **t = *(u32 ***)((char *)arg0 + 0x20);
    if (t[1] != NULL) return cnt80013(t[1]);
    if (t[2] != NULL) return cnt80013(t[2]);
    if (t[3] != NULL) return cnt80013(t[3]);
}
