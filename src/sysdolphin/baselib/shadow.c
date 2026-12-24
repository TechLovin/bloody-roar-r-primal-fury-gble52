/* 0x80157C30-0x801588A4. File name from an assert. */
#include "common.h"

extern void GXBegin(int, int, int);
extern void GXBegin(int, int, int);
extern void fn_801615F4(void *, int, void *);
extern void fn_801615F4(void *, int, void *);
extern void PSVECScale(void *, void *, f32);
extern void PSVECCrossProduct(void *, void *, void *);
extern void PSMTXConcat(void *, void *, void *);
typedef struct S8015818C_Rect { u32 f0; u16 w; u16 h; } S8015818C_Rect;
typedef struct S8015818C_Inner { u8 pad[0x58]; S8015818C_Rect *f58; } S8015818C_Inner;
typedef struct S8015818C_Node { struct S8015818C_Node *next; u32 f4; } S8015818C_Node;
typedef struct S8015818C { S8015818C_Node *list; u32 f4; S8015818C_Inner *f8; u8 pad[0x14]; u8 f20; } S8015818C;
extern void fn_801615F4(void *, int, void *);
typedef struct N14C1B8 { u8 pad0[8]; struct N14C1B8 *next; u32 padC; struct N14C1B8 *child; u32 flags; } N14C1B8;
void *fn_80154220(void *);
extern s32 fn_80157BD0(s32);
void fn_801615F4(void *, int, void *);
extern u8 lbl_801A7218[];
extern u8 lbl_801FF32C;
extern f32 lbl_80201DD0;
extern f32 lbl_80201DD4;
typedef struct V3 { f32 x, y, z; } V3;
typedef struct S801587CC {
    s32 a, b, c;
    V3 v0C;
    V3 v18;
    V3 v24;
    V3 v30;
    f32 f3C, f40, f44, f48, f4C;
    s32 f50;
} S801587CC;
typedef struct ListNode80164 {
    struct ListNode80164 *next;
    u32 *data;
} ListNode80164;
extern ListNode80164 *fn_801579CC(ListNode80164 *, void *);
void fn_801436D0(void *arg0, s32 arg1);
void fn_80143814(void *arg0, s32 arg1);
void fn_80157B9C(void *);
void fn_801543A0(void *, int, int);
typedef struct List8013F2B8 {
    char pad[8];
    struct List8013F2B8 *next;
} List8013F2B8;
void fn_8013D738(void);
void fn_8013C9F4(s32, s32);
typedef struct Node8013 {
    struct Node8013 *next;
    s32 unk4;
    s32 unk8;
} Node8013;
void *fn_8013C444(void);
void fn_8013C4A0(void **arg0);
s32 fn_8013C5B0(void);
void fn_8013C608(void *a);
void fn_80157B9C(void *);
void fn_8013C9F4(s32 arg0, s32 arg1_);
void fn_8013CD54(s32 arg0);
void fn_8013D68C(Node8013 *arg0);
void fn_8013D738(void);
void fn_8013D768(void);
void fn_8013D8D0(Node8013 *arg0);
void fn_8013F254(void *arg0);
void fn_8013F2B8(List8013F2B8 *arg0);
s32 fn_8014206C(void *arg0);
s32 fn_801434BC(char *p);
void fn_8014366C(void);
void fn_801436D0(void *arg0, s32 arg1);
void fn_80143814(void *arg0, s32 arg1);
f32 fn_80144C6C(void *arg0);
f32 fn_80144D00(void *arg0);
f32 fn_80144D98(void *arg0);
f32 fn_80144E38(void *arg0);
f32 fn_80144ED4(void *arg0);
void fn_80144F5C(void *arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4);
void fn_80145030(void *arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3);
s32 fn_8014504C(void *arg0);
void *fn_80145110(void);
void fn_80154378(void *, s32);
void fn_801472A8(void);
extern void GXSetVtxDesc(s32, s32);
extern void GXSetVtxAttrFmt(s32, s32, s32, s32, u8);
extern void GXLoadPosMtxImm(s32, s32);
extern void GXSetCurrentMtx(s32);
void fn_8014B3A4(N14C1B8 *arg0, void *arg1, s32 arg2, s32 arg3);
void fn_8014BAC8(void *arg0);
extern void PSMTXConcat(void *, void *, void *);
extern void GXInvalidateTexAll(void);
void *fn_80154220(void *a0);
void fn_80154378(void *a0, s32 a1);
void fn_801543A0(void *arg0, int arg1, int arg2);

ListNode80164 *fn_801579CC(ListNode80164 *arg0, void *arg1);
s32 fn_80157B10(s32 *arg0);
void fn_80157B9C(void *arg0);
s32 fn_80157BD0(s32 arg0);
void *fn_80157C30(void) {
    extern char lbl_801FB5E8[];
    return lbl_801FB5E8;
}

void fn_80157C3C(void) {
    extern char lbl_801FB5E8[];
    fn_801543A0(lbl_801FB5E8, 0x28, 4);
}

void *fn_80157C6C(void) {
    extern char lbl_801FB5E8[];
    extern f32 lbl_80201DB0;
    extern f32 lbl_80201DB4;
    extern f32 lbl_80201DB8;
    extern f32 lbl_80201DBC;
    void *fn_80154220(void *);
    void *fn_8013C444(void);
    void *fn_8013C5B0(int);
    char *p = fn_80154220(lbl_801FB5E8);
    char *q;
    f32 z;
    f32 a, b;
    s32 pad[2];
    memset(p, 0, 0x28);
    *(void **)(p + 4) = (void *)fn_80145110();
    q = fn_8013C444();
    *(int *)(q + 0x10) = 0;
    *(int *)(q + 0x40) = 0;
    *(int *)(q + 0x44) = 0;
    *(int *)(q + 0x4C) = (0x540000 + 0x103);
    *(void **)(q + 0x58) = fn_8013C5B0((0x540000 + 0x103) - 0x103);
    *(void **)(p + 8) = q;
    z = lbl_80201DB0;
    *(f32 *)(p + 0xC) = z;
    *(f32 *)(p + 0x10) = lbl_80201DB4;
    *(f32 *)(p + 0x14) = z;
    *(f32 *)(p + 0x18) = z;
    *(u8 *)(p + 0x20) = 0;
    *(int *)(*(char **)(*(char **)(p + 8) + 0x58) + 8) = 0;
    *(s16 *)(*(char **)(*(char **)(p + 8) + 0x58) + 4) = 0x100;
    *(s16 *)(*(char **)(*(char **)(p + 8) + 0x58) + 6) = 0x100;
    a = lbl_80201DB8;
    b = lbl_80201DBC;
    fn_80145030(*(void **)(p + 4), a, b, a, b);
    fn_80144F5C(*(void **)(p + 4), 0, 0x100, 0, 0x100);
    return p;
}

void fn_80157D6C(void *arg0) {
    extern void fn_8013C4A0(void *);
    extern void fn_8013C608(u32 *);
    extern void fn_8013F2B8(void *);
    extern void fn_80154378(char *, void *);
    extern void fn_80157B9C(u32);
    extern void fn_80158628(void *, int);
    extern char lbl_801FB5E8[];
    u8 *self = arg0;
    u32 *q;
    void **o;
    if (self != NULL) {
        if ((o = *(void ***)(self + 4)) != NULL) {
            int v;
            u16 c = ((u16 *)o)[2];
            v = (u16)0xFFFF == c;
            switch (v) {
            case 0:
                ((u16 *)o)[2] = c - 1;
                v = c == 0;
                break;
            default:
                break;
            }
            if (v != 0 && o != NULL) {
                (*(void (**)(void *))((u8 *)*o + 0x30))(o);
                (*(void (**)(void *))((u8 *)*o + 0x34))(o);
            }
        }
        fn_80158628(self, 0);
        if (*(s32 *)(self + 0x1C) != 0) {
            fn_8013F2B8(*(void **)(self + 8));
        }
        q = *(u32 **)(*(u8 **)(self + 8) + 0x58);
        if (*q != 0) {
            fn_80157B9C(*q);
        }
        o = *(void ***)(self + 8);
        fn_8013C608(*(u32 **)((u8 *)o + 0x58));
        fn_8013C4A0(o);
        fn_80154378(lbl_801FB5E8, self);
    }
}

void fn_80157E7C(void *arg0) {
    extern char lbl_801FF318;
    u8 *t;
    if (arg0 == NULL) {
        fn_801615F4(lbl_801A7218, 0xF5, &lbl_801FF318);
    }
    t = *(u8 **)(*(u8 **)((u8 *)arg0 + 8) + 0x58);
    GXSetTexCopySrc(0, 0, *(u16 *)(t + 4), *(u16 *)(t + 6));
    GXSetTexCopyDst(*(u16 *)(t + 4), *(u16 *)(t + 6), 0x20, 0);
}

extern s32 GXGetTexBufferSize(u16, u16, s32, s32, s32);
extern void fn_80144F5C(void *, short, short, short, short);
extern void fn_80145030(void *, f32, f32, f32, f32);
void fn_80157EEC(void *arg0, u16 w, u16 h) {
    extern char lbl_801FF318;
    extern f32 lbl_80201DB8;
    struct S157EEC { u32 f0; u16 w; u16 h; } *t;
    u8 *file = lbl_801A7218;
    s32 r;
    if (arg0 == NULL) {
        fn_801615F4(file, 0x115, &lbl_801FF318);
    }
    if (w == 0) {
        fn_801615F4(file, 0x116, file + 0xC);
    }
    if (h == 0) {
        fn_801615F4(file, 0x117, file + 0x18);
    }
    t = *(struct S157EEC **)(*(u8 **)((u8 *)arg0 + 8) + 0x58);
    if (t->f0 == 0 || t->w != w || t->h != h) {
        if (t->f0 != 0) {
            fn_80157B9C((void *)t->f0);
        }
        r = GXGetTexBufferSize(w, h, 0, 0, 0);
        if (r == 0) {
            fn_801615F4(file, 0x122, file + 0x24);
        }
        t->f0 = fn_80157BD0(r);
        t->w = w;
        t->h = h;
        fn_80145030(*(void **)((u8 *)arg0 + 4), lbl_80201DB8, (f32)w, lbl_80201DB8, (f32)h);
        fn_80144F5C(*(void **)((u8 *)arg0 + 4), 0, w, 0, h);
    }
}

void fn_80158048(void *arg0) {
    extern char lbl_801A6CF0[];
    struct S7120 { s32 a; s32 b; s32 c; s32 d; };
    extern struct S7120 lbl_801A7120;
    extern f32 lbl_80201DC8, lbl_80201DCC;
    extern void fn_801472A8(void);
    extern void GXSetVtxDesc(s32, s32);
    extern void GXSetVtxAttrFmt(s32, s32, s32, s32, s32);
    extern void fn_8013CD54(s32);
    extern f32 fn_80144D00(void *);
    extern f32 fn_80144D98(void *);
    extern f32 fn_80144E38(void *);
    extern f32 fn_80144ED4(void *);
    extern void GXBegin(int, int, int);
    void *obj = *(void **)((u8 *)arg0 + 4);
    f32 a, b, c, d, e;
    GXLoadPosMtxImm((s32)lbl_801A6CF0, 0);
    lbl_801A7120.d++;
    GXSetCurrentMtx(0);
    fn_801472A8();
    GXSetVtxDesc(9, 1);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    fn_8013CD54(2);
    a = fn_80144C6C(obj);
    b = fn_80144D00(obj);
    c = fn_80144D98(obj);
    d = fn_80144E38(obj);
    e = fn_80144ED4(obj);
    a = a * lbl_80201DC8;
    b = b * lbl_80201DC8;
    c = c * lbl_80201DC8;
    d = d * lbl_80201DC8;
    e = e * lbl_80201DCC;
    GXBegin(0x80, 0, 4);
    *(volatile f32 *)0xCC008000 = c;
    *(volatile f32 *)0xCC008000 = a;
    *(volatile f32 *)0xCC008000 = e;
    *(volatile f32 *)0xCC008000 = d;
    *(volatile f32 *)0xCC008000 = a;
    *(volatile f32 *)0xCC008000 = e;
    *(volatile f32 *)0xCC008000 = d;
    *(volatile f32 *)0xCC008000 = b;
    *(volatile f32 *)0xCC008000 = e;
    *(volatile f32 *)0xCC008000 = c;
    *(volatile f32 *)0xCC008000 = b;
    *(volatile f32 *)0xCC008000 = e;
}

u32 fn_8015818C(S8015818C *arg0) {
    extern char lbl_801FF318;
    extern u32 fn_801434BC(u32);
    extern void fn_8013D768(void);
    extern void fn_8013D8D0(void *);
    extern void fn_8013D738(void);
    extern void fn_8013C9F4(int, void *);
    extern void fn_8013D68C(void *);
    extern void GXSetScissor(int, int, int, int);
    extern void fn_8014B3A4(u32, int, int, int);
    extern u32 fn_8014366C(void);
    u8 *file = lbl_801A7218;
    u8 *r1, *r2, *r3;
    S8015818C_Rect *t;
    S8015818C_Node *n;
    u32 ret;
    if (arg0 == NULL) {
        fn_801615F4(file, 0x167, &lbl_801FF318);
    }
    if (arg0->f4 == 0) {
        fn_801615F4(file, 0x168, file + 0xE0);
    }
    if (arg0->f8 == 0) {
        fn_801615F4(file, 0x169, file + 0xF0);
    }
    if (arg0->f8->f58 == 0) {
        fn_801615F4(file, 0x16A, file + 0x100);
    }
    ret = arg0->f4;
    t = arg0->f8->f58;
    if (arg0->list != 0) {
        fn_801434BC(ret);
        fn_8013D768();
        fn_8013D8D0(file + 0x60);
        fn_8013D738();
        fn_8013C9F4(0, file + 0xD4);
        r1 = file + 0x40;
        r2 = file + 0x41;
        r3 = file + 0x42;
        *r1 = 0xFF;
        *r2 = 0xFF;
        *r3 = 0xFF;
        fn_8013D68C(file + 0x30);
        GXSetScissor(0, 0, t->w, t->h);
        fn_80158048(arg0);
        *r1 = arg0->f20;
        *r2 = arg0->f20;
        *r3 = arg0->f20;
        fn_8013D68C(file + 0x30);
        GXSetScissor(2, 2, t->w - 4, t->h - 4);
        n = arg0->list;
        while (n != NULL) {
            fn_8014B3A4(n->f4, 0, 5, 0x4000000);
            n = n->next;
        }
        ret = fn_8014366C();
    }
    return ret;
}

void fn_80158308(void *arg0) {
    extern char lbl_801FF318;
    extern void fn_80157EEC(void *, u16, u16);
    extern void GXCopyTex(u32, int);
    extern void GXPixModeSync();
    extern void GXInvalidateTexAll();
    extern void fn_801586BC(void *);
    u32 *p;
    if (arg0 == NULL) {
        fn_801615F4(lbl_801A7218, 0x1F5, &lbl_801FF318);
    }
    p = *(u32 **)(*(u8 **)((u8 *)arg0 + 8) + 0x58);
    if (p[0] == 0) {
        fn_80157EEC(arg0, ((u16 *)p)[2], ((u16 *)p)[3]);
    }
    GXCopyTex(p[0], 1);
    GXPixModeSync();
    GXInvalidateTexAll();
    fn_801586BC(arg0);
}

void fn_80158390(s32 *arg0, void *arg1, f32 farg0) {
    M2C_UNK PSVECAdd(void *, void *, void *);
    M2C_UNK PSVECScale(void *, void *, f32);
    f32 PSVECMag(void *);
    M2C_UNK fn_8014206C(void *, void *);
    M2C_UNK fn_801436D0(s32, void *);
    M2C_UNK fn_80143814(s32, void *);
    extern M2C_UNK lbl_801FF318;
    extern M2C_UNK lbl_801FF320;
    extern M2C_UNK lbl_801FF328;
    extern f32 lbl_80201DB8;
    f32 sp2C[3];
    f32 sp20[3];
    f32 sp14[3];
    u8 *file = lbl_801A7218;

    if (arg0 == NULL) {
        fn_801615F4(file, 0x219, &lbl_801FF318);
    }
    if (arg1 == NULL) {
        fn_801615F4(file, 0x21A, &lbl_801FF320);
    }
    switch (M2C_FIELD(arg1, u16 *, 8) & 3) {
    case 1:
        if (!(farg0 > lbl_80201DB8)) {
            fn_801615F4(file, 0x21E, file + 0x11C);
        }
        fn_801436D0(arg0[1], sp20);
        fn_8014206C(arg1, sp14);
        PSVECScale(sp14, sp14, farg0 / PSVECMag(sp14));
        PSVECAdd(sp20, sp14, sp2C);
        fn_80143814(arg0[1], sp2C);
        break;
    case 2:
    case 3:
        fn_8014206C(arg1, sp2C);
        fn_80143814(arg0[1], sp2C);
        break;
    default:
        fn_801615F4(file, 0x22E, &lbl_801FF328);
        break;
    }
}

void fn_801584C4(char *obj, s32 val) {
    extern void fn_80157EEC(void *, u16, u16);
    extern char lbl_801FF318;
    if (obj == NULL) {
        fn_801615F4(lbl_801A7218, 0x244, &lbl_801FF318);
    }
    if (*(s32 *)(obj + 0x1c) != 0 && val != 0) {
        return;
    }
    if (*(s32 *)(obj + 0x1c) == 0 && val == 0) {
        return;
    }
    *(s32 *)(obj + 0x1c) = val;
    if (val != 0) {
        u32 *r = *(u32 **)(*(char **)(obj + 8) + 0x58);
        if (r[0] == 0) {
            fn_80157EEC(obj, ((u16 *)r)[2], ((u16 *)r)[3]);
        }
        fn_8013F254(*(void **)(obj + 8));
    } else {
        fn_8013F2B8(*(void **)(obj + 8));
    }
}

void fn_8015857C(void **head, void *item) {
    extern char lbl_801A7344[];
    extern char lbl_801A7350[];
    void **p;
    if (head != NULL && item != NULL) {
        for (p = *head; p != NULL; p = (void **)*p) {
            if (p[1] == item) {
                return;
            }
        }
        *head = fn_801579CC(*head, item);
        if (item != NULL) {
            u16 *cnt = (u16 *)((char *)item + 4);
            *cnt = *cnt + 1;
            if (*cnt == 0xFFFF) {
                fn_801615F4(lbl_801A7344, 0x5d, lbl_801A7350);
            }
        }
    }
}

void fn_80158628(void **arg0, void *arg1) {
    if (arg0 != 0) {
        if (arg1 != 0) {
            while (*arg0 != 0) {
                if (((void **)*arg0)[1] == arg1) {
                    fn_8014BAC8(arg1);
                    *arg0 = (void *)fn_80157B10((s32 *)*arg0);
                    return;
                }
                arg0 = (void **)*arg0;
            }
        } else {
            while (*arg0 != 0) {
                fn_8014BAC8(((void **)*arg0)[1]);
                *arg0 = (void *)fn_80157B10((s32 *)*arg0);
            }
        }
    }
}

extern void C_MTXLightFrustum(f32 *m, f32 t, f32 b, f32 l, f32 r, f32 n, f32 sx, f32 sy, f32 ox, f32 oy);
extern void C_MTXLightPerspective(f32 *m, f32 fov, f32 aspect, f32 a, f32 b, f32 c, f32 d);
extern void C_MTXLightOrtho(f32 m[4][4], f32 t, f32 b, f32 l, f32 r, f32 sS, f32 sT, f32 tS, f32 tT);
extern u8 lbl_801FF328;
void fn_801586BC(u8 *arg0) {
    f32 mtx[12];
    f32 pad[1];
    u8 *p = *(u8 **)(arg0 + 4);
    pad[0] = 0;
    switch (fn_8014504C(p)) {
    case 1:
        p = *(u8 **)(arg0 + 4);
        C_MTXLightPerspective(mtx, *(f32 *)(p + 0x40), *(f32 *)(p + 0x44), *(f32 *)(arg0 + 0xC), *(f32 *)(arg0 + 0x10), *(f32 *)(arg0 + 0x14), *(f32 *)(arg0 + 0x18));
        break;
    case 2:
        p = *(u8 **)(arg0 + 4);
        C_MTXLightFrustum(mtx, *(f32 *)(p + 0x40), *(f32 *)(p + 0x44), *(f32 *)(p + 0x48), *(f32 *)(p + 0x4C), *(f32 *)(p + 0x38), *(f32 *)(arg0 + 0xC), *(f32 *)(arg0 + 0x10), *(f32 *)(arg0 + 0x14), *(f32 *)(arg0 + 0x18));
        break;
    case 3:
        p = *(u8 **)(arg0 + 4);
        C_MTXLightOrtho((void *)mtx, *(f32 *)(p + 0x40), *(f32 *)(p + 0x44), *(f32 *)(p + 0x48), *(f32 *)(p + 0x4C), *(f32 *)(arg0 + 0xC), *(f32 *)(arg0 + 0x10), *(f32 *)(arg0 + 0x14), *(f32 *)(arg0 + 0x18));
        break;
    default:
        fn_801615F4(lbl_801A7218, 0x2BA, &lbl_801FF328);
        break;
    }
    PSMTXConcat(mtx, *(u8 **)(arg0 + 4) + 0x54, *(u8 **)(arg0 + 8) + 0x74);
}

extern u8 lbl_801A7218[];
extern u8 lbl_801FF32C;
extern f32 lbl_80201DD0;
extern f32 lbl_80201DD4;
void fn_801587CC(S801587CC *arg0, S801587CC *arg1, s32 arg2, void *arg3, s32 arg4) {
    V3 sp1C;
    void fn_801615F4(void *, int, void *);
    void PSVECSubtract(s32, void *, void *);
    void PSVECNormalize(void *, void *);
    f32 PSVECMag(void *);
    void PSVECCrossProduct(void *, void *, void *);

    if (arg0 == NULL) {
        fn_801615F4(lbl_801A7218, 0x31B, &lbl_801FF32C);
    }
    *(V3 *)arg0 = *(V3 *)arg1;
    PSVECSubtract(arg2, arg1, &arg0->v24);
    PSVECNormalize(&arg0->v24, &arg0->v30);
    PSVECNormalize(arg3, &sp1C);
    PSVECCrossProduct(&arg0->v30, &sp1C, &arg0->v18);
    PSVECCrossProduct(&arg0->v18, &arg0->v30, &arg0->v0C);
    arg0->f3C = PSVECMag(&arg0->v24);
    arg0->f40 = arg0->f4C = lbl_80201DD0;
    arg0->f44 = arg0->f48 = lbl_80201DD4;
    arg0->f50 = arg4;
}
