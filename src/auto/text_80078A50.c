/* 0x80078A50-0x8007C6D4. Original file name unknown; boundaries from constant pools. */
#include "common.h"

extern void *memcpy(void *, const void *, unsigned long);
extern void fn_800A76F0(s16, s16);
extern void fn_800A711C(u8, u8, u8);
extern void fn_800A73DC(u32);
extern void fn_800A6B0C(u32);
extern void fn_800A6CD8(s32, s32);
extern void fn_800A6050(s32);
extern void *memcpy(void *, const void *, u32);

static inline void cp8003F018(u32 n, void *src, void *dst) {
    memcpy(dst, src, n);
}

typedef struct D8A4_Sub { u8 pad0[0x28]; u32 unk28; } D8A4_Sub;
typedef struct D8A4_Obj { u8 pad0[4]; s32 unk4; u8 pad8[0x24]; D8A4_Sub *unk2C; u8 pad30[0x18]; u32 unk48; u8 pad4C[0x8C]; u32 unkD8; u8 padDC[4]; u32 unkE0, unkE4, unkE8, unkEC; u8 padF0[0x58]; void *unk148; } D8A4_Obj;
extern u32 *fn_8006CC18(void *, void *, s32 **, u32 *);
void fn_800A5ED8(s32, s32);
void fn_800A5F34(s16 arg0, s32 arg1);
void fn_800A5F90(s8 a, s8 b, s8 c);
void fn_800A600C(s16 arg0, s16 arg1);
void fn_800A6038(s16 arg0, s16 arg1);
void fn_800A6218(void);
void *memcpy(void *, const void *, unsigned long);
void *memcpy(void *, const void *, unsigned long);
void fn_80023194(s32 arg0);
s32 fn_80023E8C(s32 arg0);
s32 fn_80023EA4(s32 arg0);
s32 fn_800240B4(void);
s32 fn_800240BC(void);
s32 fn_80024A30(void);
s32 fn_80024C8C(s32 arg0);
void fn_80024D64(s32 arg0);
extern void fn_80025E6C();
extern void fn_8003C6A4();
void fn_80025060(void);
s32 fn_80025064(void);
void fn_80025E6C(void);
extern void fn_800A76F0(s16, s16);
extern void fn_800A711C(u8, u8, u8);
extern void fn_800A73DC(u32);
extern void fn_800A6B0C(u32);
extern s32 fn_8002F7E4(u8 *, s32);
s32 fn_8002F7E4(u8 *arg, s32 b);
void fn_8002FB00(u8 *arg0, s32 arg1);
s32 fn_8002FD08(s32 *arg0);
void fn_8002FD90(u32 *arg0, u8 *arg1);
s32 fn_80030AFC(u8 *arg0);
s32 fn_80030E54(u32 *arg0, s32 arg1);
s32 fn_80030F18(u32 *arg0);
s32 fn_80030FA0(s32 *arg0);
s32 fn_800312F8(u8 *arg0);
s32 fn_800314B0(s32 *arg0, s32 arg1);
void fn_80035CF0(u8 *arg0);
void fn_8003B440(void *arg0, s32 arg1, s32 arg2);
void fn_800A7B30(u32);
void fn_800A73DC(u32);
void fn_800A71CC(u8, u8);
void fn_800A76F0(s16, s16);
void fn_800A7A8C(u32);
void fn_8003C6A4(u16 *arg);
void fn_8003CFB0(u8 *p, s32 arg1);
void fn_8003D19C(u8 *arg0);
void fn_8003D2A4(void *arg0);
void fn_8003D338(u32 *arg0);
void fn_8003D3A4(void *p, s32 arg1);
void fn_8003D4C4(u8 *a);
void fn_8003D618(void);
void fn_8003D61C(void *arg0);
void fn_8003D8A4(D8A4_Obj *obj);
s32 fn_8003D9D4(s32 a0, s32 arg1);
s32 fn_8003DB30(u32 arg0, s32 arg1);
void fn_8003DCBC(void *arg0, void *arg1);

#define memcpy(d, s, n) cp8003F018(n, s, d)

#undef memcpy

void fn_80040014(void *arg, s32 arg1);
s32 fn_8003D9D4(s32, s32);
s32 fn_8004FEA4(s32 *arg0);
s32 fn_8005082C(void);
s32 fn_800512BC(s32 *arg0, s32 arg1);
s32 fn_80051A00(int *p, s32 arg1);
u32 *fn_8006CC18(void *arg0, void *arg1, s32 **arg2, u32 *arg3);
u32 *fn_8006CDC0(void *arg0, void *arg1, s32 **arg2, s32 **arg3, u32 *arg4);
extern u32 *fn_8006CC18(void *, void *, s32 **, u32 *);
extern u32 *fn_8006CDC0(void *, void *, s32 **, s32 **, u32 *);
u32 *fn_80078A50(void *a0, u8 *a1, u32 *p) {
    extern u32 *fn_8006CC18(void *, void *, s32 **, u32 *);
    extern u32 *fn_8006CDC0(void *, void *, s32 **, s32 **, u32 *);
    extern void fn_800A6B0C(u32);
    extern void fn_800A6CD8(s32, s32);
    extern void fn_800A711C(s32, s32, s32);
    extern void fn_800A71CC(s32, s32);
    extern void fn_800A7268(s32);
    extern void fn_800A72F0(s32, s32 *, s32, s32 *);
    extern void fn_800A73DC(s32);
    extern void fn_800A7480(s32, s32, s32);
    extern void fn_800A7530(s32);
    extern void fn_800A75B8(s32);
    extern void fn_800A7640(s32, s32, s32);
    extern void fn_800A76F0(s32, s32);
    extern void fn_800A7850(s32);
    extern void fn_800A78D8(s32);
    extern void fn_800A7960(s32);
    extern void fn_800A79E8(s32);
    extern void fn_800A7A8C(s32);
    extern void fn_800A7B30(s32);
    extern void fn_800A7BD4(s32, s32, s32, s32);
    extern void fn_800A7CE0(s32, s32, s32);
    extern void fn_800A7DD0(s32, s32);
    extern void fn_800A7EA4(s32, s32);
    extern void fn_800A7F78(s32, s32);
    extern void fn_800A804C(s32, s32, s32, s32);
    extern void fn_800A8158(s32, s32, s32, s32);
    extern void fn_800A8278(s32, s32);
    extern void fn_800A834C(void);
    extern void fn_800A83C0(s32, s32, s32, s32, s32, s32, s32);
    s32 *a;
    s32 *b;
    s32 *t;
    s32 pad[3];
    switch ((*p >> 16) & 0xFF) {
    case 0:
        p++;
        fn_800A6B0C((u32)p);
        for (;;) {
            if (!(*p & 0xFF000000) || !(*p & 0xFF0000) || !(*p & 0xFF00) || !(*p & 0xFF)) {
                break;
            }
            p++;
        }
        p++;
        break;
    case 1:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        fn_800A6CD8(*a, *b);
        break;
    case 2:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        t = *(s32 **)(a1 + 0x5C);
        fn_800A711C((u8)*a, (u8)*b, (s8)*t);
        *(s32 **)(a1 + 0x5C) += 1;
        break;
    case 3:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        fn_800A71CC((u8)*a, (u8)*b);
        break;
    case 4:
        p = fn_8006CC18(a0, a1, &a, p);
        fn_800A7268((s8)*a);
        break;
    case 5:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        fn_800A72F0((s8)(*(s32 **)(a1 + 0x5C))[1], a, (*(s32 **)(a1 + 0x5C))[0], b);
        *(s32 **)(a1 + 0x5C) += 2;
        break;
    case 6:
        p = fn_8006CC18(a0, a1, &a, p);
        fn_800A73DC(*a);
        break;
    case 7:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        t = *(s32 **)(a1 + 0x5C);
        fn_800A7480((u8)*a, (u8)*b, (u8)*t);
        *(s32 **)(a1 + 0x5C) += 1;
        break;
    case 8:
        p = fn_8006CC18(a0, a1, &a, p);
        fn_800A7530((u8)*a);
        break;
    case 9:
        p = fn_8006CC18(a0, a1, &a, p);
        fn_800A75B8((u8)*a);
        break;
    case 10:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        t = *(s32 **)(a1 + 0x5C);
        fn_800A7640((u8)*a, (u8)*b, (u8)*t);
        *(s32 **)(a1 + 0x5C) += 1;
        break;
    case 11:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        fn_800A76F0((u16)*a, (u16)*b);
        break;
    case 12:
        p = fn_8006CC18(a0, a1, &a, p);
        fn_800A7850((s8)*a);
        break;
    case 13:
        p = fn_8006CC18(a0, a1, &a, p);
        fn_800A78D8((s8)*a);
        break;
    case 14:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        fn_800A7850((s8)*a);
        fn_800A78D8((s8)*b);
        break;
    case 15:
        p = fn_8006CC18(a0, a1, &a, p);
        fn_800A7960((u8)*a);
        break;
    case 16:
        p = fn_8006CC18(a0, a1, &a, p);
        fn_800A79E8(*a);
        break;
    case 17:
        p = fn_8006CC18(a0, a1, &a, p);
        fn_800A7A8C(*a);
        break;
    case 18:
        p = fn_8006CC18(a0, a1, &a, p);
        fn_800A7A8C(~*a);
        break;
    case 19:
        p = fn_8006CC18(a0, a1, &a, p);
        fn_800A7B30(*a);
        break;
    case 20:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        t = *(s32 **)(a1 + 0x5C);
        fn_800A7BD4((s16)*a, (s16)*b, (s16)t[1], (s16)t[0]);
        *(s32 **)(a1 + 0x5C) += 2;
        break;
    case 21:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        fn_800A7CE0(*(*(s32 **)(a1 + 0x5C)), (s16)*a, (s16)*b);
        *(s32 **)(a1 + 0x5C) += 1;
        break;
    case 22:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        fn_800A7DD0(*a, *b);
        break;
    case 23:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        fn_800A7EA4(*a, *b);
        break;
    case 24:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        fn_800A7F78(*a, *b);
        break;
    case 25:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        t = *(s32 **)(a1 + 0x5C);
        fn_800A804C((s16)*a, (s16)*b, (s16)t[1], (s16)t[0]);
        *(s32 **)(a1 + 0x5C) += 2;
        break;
    case 26:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        t = *(s32 **)(a1 + 0x5C);
        fn_800A8158((s16)*a, (s16)*b, (s16)t[1], (s16)t[0]);
        *(s32 **)(a1 + 0x5C) += 2;
        break;
    case 27:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        fn_800A8278((u16)*a, (u16)*b);
        break;
    case 28:
        fn_800A834C();
        p++;
        break;
    case 29:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        t = *(s32 **)(a1 + 0x5C);
        fn_800A83C0((u16)*a, (s16)*b, (s16)t[4], t[3], (s16)t[2], (s16)t[1], t[0]);
        *(s32 **)(a1 + 0x5C) += 5;
        break;
    case 30: {
        s32 *q;
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        q = *(s32 **)((u8 *)a0 + 0x10);
        q = (s32 *)(*(u8 **)((u8 *)q + 0x5C) + *p);
        if ((u32)*b != 0) {
            fn_800A7850((s8)q[0]);
            fn_800A78D8((s8)q[1]);
        } else {
            fn_800A76F0((u16)q[0], (u16)q[1]);
            fn_800A711C((u8)q[2], (u8)q[3], (s8)q[4]);
            fn_800A73DC(q[5]);
            fn_800A7B30(q[6]);
            if ((u32)*a != 0) {
                fn_800A6CD8(q[7], q[8]);
            } else {
                fn_800A6B0C((u32)&q[7]);
            }
            fn_800A7A8C(~q[6]);
        }
        p++;
        break;
    }
    }
    return p;
}

static inline u32 *applyTexState(u32 *q, u32 *d, u32 alt) {
    extern void fn_800A5ED8(s32, s32);
    extern void fn_800A5F34(s32, s32);
    extern void fn_800A5F90(s32, s32, s32);
    extern void fn_800A5FAC(s32);
    extern void fn_800A600C(s32, s32);
    extern void fn_800A6038(s32, s32);
    extern void fn_800A6050(s32);
    extern void fn_800A60AC(f32);
    extern void fn_800A60C0(f32);
    extern void fn_800A6150(void *);
    extern void fn_800A6218(void);
    if (alt != 0) {
        fn_800A5F34((u16)d[0], d[1]);
    } else {
        fn_800A5ED8((u16)d[0], d[1]);
    }
    fn_800A5F90((u8)d[2], (u8)d[3], (u8)d[4]);
    fn_800A600C((s16)d[5], (s16)d[6]);
    fn_800A6038((s16)d[7], (s16)d[8]);
    fn_800A6050(d[9]);
    fn_800A60AC(((f32 *)d)[10]);
    fn_800A60C0(((f32 *)d)[11]);
    fn_800A5FAC(d[12]);
    if (d[12] & 0x1000) {
        fn_800A6150(d + 13);
    }
    fn_800A6218();
    return q + 1;
}

u32 *fn_80079284(void *a0, u8 *a1, u32 *p) {
    extern u32 *fn_8006CC18(void *, void *, u32 **, u32 *);
    extern u32 *fn_8006CDC0(void *, void *, u32 **, u32 **, u32 *);
    static f32 lbl_801AC888[4][2];
    extern void fn_800A5ED8(s32, s32);
    extern void fn_800A5F34(s32, s32);
    extern void fn_800A5F90(s32, s32, s32);
    extern void fn_800A5FF8(s32);
    extern void fn_800A5FAC(s32);
    extern void fn_800A5FDC(s32);
    extern void fn_800A5FC0(s32);
    extern void fn_800A600C(s32, s32);
    extern void fn_800A6024(s32);
    extern void fn_800A6038(s32, s32);
    extern void fn_800A6050(s32);
    extern void fn_800A6064(s32, s32, s32);
    extern void fn_800A608C(s32);
    extern void fn_800A60AC(f32);
    extern void fn_800A60C0(f32);
    extern void fn_800A60EC(s32, f32);
    extern void fn_800A6150(void *);
    extern void fn_800A6218(void);
    extern void fn_800A5D7C(s32);
    extern void fn_800A5DA8(void);
    extern void fn_800AB298(s32, s32, u32, s32);
    extern void fn_800AB388(void);
    extern void fn_800AAD70(s32);
    extern void fn_800AADC8(s32);
    extern void *memcpy(void *, const void *, u32);
    u32 *d;
    u32 *q;
    u32 *t;
    u32 *a;
    u32 *b;
    f32 pad[3];
    switch ((u8)(*p >> 16)) {
    case 0:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        fn_800A5ED8((u16)a[0], b[0]);
        break;
    case 1:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        fn_800A5F34((u16)a[0], b[0]);
        break;
    case 2:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        t = *(u32 **)(a1 + 0x5C);
        fn_800A5F90((u8)a[0], (u8)b[0], (u8)t[0]);
        *(u32 **)(a1 + 0x5C) += 1;
        break;
    case 3:
        p = fn_8006CC18(a0, a1, &a, p);
        fn_800A5FF8((u8)a[0]);
        break;
    case 4:
        p = fn_8006CC18(a0, a1, &a, p);
        fn_800A5FAC(a[0]);
        break;
    case 5:
        p = fn_8006CC18(a0, a1, &a, p);
        fn_800A5FDC(a[0]);
        break;
    case 6:
        p = fn_8006CC18(a0, a1, &a, p);
        fn_800A5FC0(a[0]);
        break;
    case 7:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        fn_800A600C((s16)a[0], (s16)b[0]);
        break;
    case 8:
        p = fn_8006CC18(a0, a1, &a, p);
        fn_800A6024((s16)a[0]);
        break;
    case 9:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        fn_800A6038((s16)a[0], (s16)b[0]);
        break;
    case 10:
        p = fn_8006CC18(a0, a1, &a, p);
        fn_800A6050(a[0]);
        break;
    case 11:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        t = *(u32 **)(a1 + 0x5C);
        fn_800A6064((u8)a[0], (u8)b[0], (u8)t[0]);
        *(u32 **)(a1 + 0x5C) += 1;
        break;
    case 12:
        p = fn_8006CC18(a0, a1, &a, p);
        fn_800A608C((u8)a[0]);
        break;
    case 13:
        p = fn_8006CC18(a0, a1, &a, p);
        fn_800A60AC(((f32 *)a)[0]);
        break;
    case 14:
        p = fn_8006CC18(a0, a1, &a, p);
        fn_800A60C0(((f32 *)a)[0]);
        break;
    case 15: {
        f32 fa;
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        fa = ((f32 *)a)[0];
        fn_800A60EC(b[0], fa);
        break;
    }
    case 16:
        q = fn_8006CDC0(a0, a1, &a, &b, p);
        lbl_801AC888[*q][0] = ((f32 *)a)[0];
        lbl_801AC888[*q][1] = ((f32 *)b)[0];
        fn_800A6150(lbl_801AC888);
        p = q + 1;
        break;
    case 17:
        p = fn_8006CC18(a0, a1, &a, p);
        memcpy(lbl_801AC888, a, sizeof(lbl_801AC888));
        fn_800A6150(lbl_801AC888);
        break;
    case 18:
        fn_800A6218();
        p += 1;
        break;
    case 19:
        p = fn_8006CC18(a0, a1, &a, p);
        fn_800A5D7C(a[0]);
        break;
    case 20:
        fn_800A5DA8();
        p += 1;
        break;
    case 21: {
        u16 size;
        u32 count;
        u32 vtxFmt;
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        t = *(u32 **)(a1 + 0x5C);
        size = t[0];
        vtxFmt = a[0];
        count = b[0];
        fn_800AB298((u8)vtxFmt, (u8)count, t[1], size);
        *(u32 **)(a1 + 0x5C) += 2;
        break;
    }
    case 22:
        fn_800AB388();
        p += 1;
        break;
    case 23:
        p = fn_8006CC18(a0, a1, &a, p);
        fn_800AAD70((u16)a[0]);
        break;
    case 24:
        p = fn_8006CC18(a0, a1, &a, p);
        fn_800AADC8((u16)a[0]);
        break;
    case 25:
        q = fn_8006CC18(a0, a1, &a, p);
        p = q + 1;
        d = (u32 *)(*(u8 **)(*(u8 **)((u8 *)a0 + 0x10) + 0x5C) + p[-1]);
        if (a[0] != 0) {
            fn_800A5F34((u16)d[0], d[1]);
        } else {
            fn_800A5ED8((u16)d[0], d[1]);
        }
        fn_800A5F90((u8)d[2], (u8)d[3], (u8)d[4]);
        fn_800A600C((s16)d[5], (s16)d[6]);
        fn_800A6038((s16)d[7], (s16)d[8]);
        fn_800A6050(d[9]);
        fn_800A60AC(((f32 *)d)[10]);
        fn_800A60C0(((f32 *)d)[11]);
        fn_800A5FAC(d[12]);
        if (d[12] & 0x1000) {
            fn_800A6150(d + 13);
        }
        fn_800A6218();
        p = q + 1;
        break;
    }
    return p;
}

u32 *fn_8007989C(void *a, void *b, u32 *c) { return c; }

s32 *fn_80089318(s32 *arg0, s32 arg1, s32 arg2, s32 arg3);
u32 *fn_8007A388(void *a0, u8 *a1, u32 *p) {
    extern u32 *fn_8006CC18(void *, void *, s32 **, u32 *);
    extern u32 *fn_8006CDC0(void *, void *, s32 **, u32 **, u32 *);
    extern void fn_800897FC(void *);
    extern void fn_800A3C58(s32, s32);
    extern void fn_800A3EA8(void);
    s32 *a;
    u32 *b;
    s32 r;
    u32 *q;
    s32 *t;
    u32 *e;
    u8 *e8;
    s32 pad[5];
    pad[0] = 0;
    switch ((u8)(*p >> 16)) {
    case 0:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        t = (s32 *)(*(s32 *)(*(u8 **)((u8 *)a0 + 0x10) + 0x5C) + *p);
        r = (s32)fn_80089318(t, (s32)a0, (s32)a, *b);
        *a = r;
        *(s32 *)(a1 + 0x4C) = r;
        p++;
        break;
    case 1:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        t = (s32 *)*a;
        r = *(s32 *)(*(u8 **)((u8 *)a0 + 0x10) + 0x5C) + *p;
        t[5] = r;
        t[4] = r;
        t[6] = 0;
        if (*b != 0) {
            fn_800897FC(t);
        }
        p++;
        break;
    case 2:
        p = fn_8006CC18(a0, a1, &a, p);
        ((s32 *)*a)[5] = 0;
        break;
    case 3:
        p = fn_8006CC18(a0, a1, &a, p);
        *(s32 *)*a = 0xF0;
        break;
    case 4:
        q = fn_8006CDC0(a0, a1, &a, &b, p);
        e = (u32 *)*a;
        switch (*q) {
        case 0: e[1] = *b; break;
        case 1: e[18] = *b; break;
        case 2: e[2] = *b; break;
        }
        p = q + 1;
        break;
    case 5:
        q = fn_8006CDC0(a0, a1, &a, &b, p);
        e = (u32 *)*a;
        switch (*q) {
        case 0: e[1] |= *b; break;
        case 1: e[18] |= *b; break;
        case 2: e[2] |= *b; break;
        }
        p = q + 1;
        break;
    case 6:
        q = fn_8006CDC0(a0, a1, &a, &b, p);
        e = (u32 *)*a;
        switch (*q) {
        case 0: e[1] &= *b; break;
        case 1: e[18] &= *b; break;
        case 2: e[2] &= *b; break;
        }
        p = q + 1;
        break;
    case 7:
        q = fn_8006CDC0(a0, a1, &a, &b, p);
        e = (u32 *)*a;
        switch (*q) {
        case 0: e[1] &= ~*b; break;
        case 1: e[18] &= ~*b; break;
        case 2: e[2] &= ~*b; break;
        }
        p = q + 1;
        break;
    case 8:
        q = fn_8006CC18(a0, a1, &a, p);
        p = q + 3;
        e8 = (u8 *)*a;
        e8[0xE8] = q[0];
        e8[0xE9] = q[1];
        e8[0xEA] = q[2];
        break;
    case 9:
        p = fn_8006CC18(a0, a1, &a, p);
        *(u32 **)((u8 *)*a + 0xDC) = p;
        for (;;) {
            if (!(*p & 0xFF000000) || !(*p & 0xFF0000) || !(*p & 0xFF00) || !(*p & 0xFF)) {
                break;
            }
            p++;
        }
        p++;
        break;
    case 10:
        p = fn_8006CC18(a0, a1, &a, p);
        fn_800A3C58((u16)*a, 0);
        break;
    case 11:
        fn_800A3EA8();
        p++;
        break;
    }
    return p;
}

u32 *fn_8007A804(void *a, void *b, u32 *c) {
    u32 op = (*c >> 16) & 0xFF;
    if (op < 100) {
        return c;
    }
    return c;
}

s32 fn_8007BD7C(s32 arg0, s32 arg1, s32 arg2) {
    return arg2;
}

s32 fn_8007BD84(s32 arg0, s32 arg1, s32 arg2) {
    return arg2;
}

s32 fn_8007BD8C(s32 arg0, s32 arg1, s32 arg2) {
    return arg2;
}

s32 fn_8007BD94(s32 arg0, s32 arg1, s32 arg2) {
    return arg2;
}

s32 fn_8007BD9C(s32 arg0, s32 arg1, s32 arg2) {
    return arg2;
}

u32 *fn_8007BDA4(void *a0, u8 *a1, u32 *p) {
    extern u32 *fn_8006CC18(void *, void *, s32 **, u32 *);
    extern u32 *fn_8006CDC0(void *, void *, s32 **, s32 **, u32 *);
    extern void fn_80023194(s32);
    extern void fn_80025E6C(s32);
    extern s32 fn_80023E8C(s32);
    extern void fn_80024D64(s32);
    extern s32 fn_800240BC(s32);
    extern s32 fn_80023EA4(s32);
    extern s32 fn_800240B4(s32);
    extern void fn_80025060(s32, s32);
    extern s32 fn_80025064(void);
    extern s32 fn_80024A30(s32);
    extern s32 fn_80024C8C(s32);
    extern s32 fn_8004FEA4(s32, s32);
    extern s32 fn_800512BC(s32, s32);
    extern s32 fn_80051A00(s32, s32);
    extern s32 fn_8005082C(s32, s32);
    s32 *a;
    s32 *b;
    s32 r;
    switch ((u8)(*p >> 16)) {
    case 0:
        p = fn_8006CC18(a0, a1, &a, p);
        fn_80023194(*a);
        break;
    case 1:
        p = fn_8006CC18(a0, a1, &a, p);
        fn_80025E6C(*a);
        break;
    case 2:
        p = fn_8006CC18(a0, a1, &a, p);
        r = fn_80023E8C(*a);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 3:
        p = fn_8006CC18(a0, a1, &a, p);
        fn_80024D64(*a);
        break;
    case 4:
        p = fn_8006CC18(a0, a1, &a, p);
        r = fn_800240BC(*a);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 5:
        p = fn_8006CC18(a0, a1, &a, p);
        r = fn_80023EA4(*a);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 6:
        p = fn_8006CC18(a0, a1, &a, p);
        r = fn_800240B4(*a);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 7:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        fn_80025060(*a, *b);
        break;
    case 8:
        p++;
        r = fn_80025064();
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 9:
        p = fn_8006CC18(a0, a1, &a, p);
        r = fn_80024A30(*a);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 10:
        p = fn_8006CC18(a0, a1, &a, p);
        r = fn_80024C8C(*a);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 20:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        r = fn_8004FEA4(*a, *b);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 21:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        r = fn_800512BC(*a, *b);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 22:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        r = fn_80051A00(*a, *b);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 23:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        r = fn_8005082C(*a, *b);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    }
    return p;
}

u32 *fn_8007C098(void *x, void *y, u32 *p) {
    extern u32 *fn_8006CDC0(void *, void *, s32 **, s32 **, u32 *);
    extern void fn_8003B440(s32, s32, s32);
    extern void fn_8003C6A4(s32, s32);
    extern void fn_80040014(s32, s32);
    s32 *a;
    s32 *b;
    switch ((u8)(*p >> 16)) {
    case 0:
        p = fn_8006CDC0(x, y, &a, &b, p);
        fn_8003B440(*a, *b, 0);
        break;
    case 1:
        p = fn_8006CDC0(x, y, &a, &b, p);
        fn_8003C6A4(*a, *b);
        break;
    case 2:
        p = fn_8006CDC0(x, y, &a, &b, p);
        fn_80040014(*a, *b);
        break;
    case 3:
        break;
    }
    return p;
}

u32 *fn_8007C170(void *a0, u8 *a1, u32 *p) {
    extern u32 *fn_8006CDC0(void *, void *, s32 **, s32 **, u32 *);
    extern void fn_8002FB00(s32, s32);
    extern s32 fn_8002FD08(s32, s32);
    extern s32 fn_800312F8(s32, s32);
    extern s32 fn_80030FA0(s32, s32);
    extern s32 fn_80030AFC(s32, s32);
    extern s32 fn_80030E54(s32, s32);
    extern s32 fn_8002F7E4(s32, s32);
    extern s32 fn_800314B0(s32, s32);
    extern s32 fn_8002FD90(s32, s32);
    extern s32 fn_80030F18(s32, s32);
    s32 *a;
    s32 *b;
    s32 r;
    switch ((u8)(*p >> 16)) {
    case 0:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        fn_8002FB00(*a, *b);
        break;
    case 1:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        r = fn_8002FD08(*a, *b);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 2:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        r = fn_800312F8(*a, *b);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 3:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        r = fn_80030FA0(*a, *b);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 4:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        r = fn_80030AFC(*a, *b);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 5:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        r = fn_80030E54(*a, *b);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 6:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        r = fn_8002F7E4(*a, *b);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 7:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        r = fn_800314B0(*a, *b);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        if (*(s32 *)(a1 + 0x54) != 0) {
            p = 0;
        }
        break;
    case 8:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        r = fn_8002FD90(*a, *b);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 9:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        r = fn_80030F18(*a, *b);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 10:
        break;
    }
    return p;
}

u32 *fn_8007C404(void *a0, u8 *a1, u32 *p) {
    extern u32 *fn_8006CDC0(void *, void *, s32 **, s32 **, u32 *);
    extern u32 *fn_8006CC18(void *, void *, s32 **, u32 *);
    extern void fn_8003CFB0();
    extern void fn_8003D19C();
    extern void fn_8003D2A4();
    extern void fn_8003D338();
    extern void fn_8003D3A4();
    extern void fn_8003D4C4();
    extern void fn_8003D618();
    extern void fn_8003D8A4();
    extern void fn_8003D61C();
    extern s32 fn_8003D9D4();
    extern s32 fn_8003DB30();
    extern void fn_8003DCBC();
    extern void fn_80035CF0();
    s32 *a;
    s32 *b;
    s32 r;
    switch ((u8)(*p >> 16)) {
    case 0:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        fn_8003CFB0(*a, *b);
        break;
    case 1:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        fn_8003D19C(*a, *b);
        break;
    case 2:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        fn_8003D2A4(*a, *b);
        break;
    case 3:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        fn_8003D338(*a, *b);
        break;
    case 4:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        fn_8003D3A4(*a, *b);
        break;
    case 5:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        fn_8003D4C4(*a, *b);
        break;
    case 6:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        fn_8003D618(*a, *b);
        break;
    case 7:
        p = fn_8006CC18(a0, a1, &a, p);
        fn_8003D8A4(*a);
        break;
    case 8:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        fn_8003D61C(*a, *b);
        break;
    case 9:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        r = fn_8003D9D4(*a, *b);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 10:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        r = fn_8003DB30(*a, *b);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 11:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        fn_8003DCBC(*a, *b);
        break;
    case 12:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        fn_80035CF0(*a, *b);
        break;
    }
    return p;
}
