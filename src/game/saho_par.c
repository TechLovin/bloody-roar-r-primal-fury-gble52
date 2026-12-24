/* 0x800C9390-0x800C9C24. Original file name, from an assert; boundaries from constant pools. */
#include "common.h"

extern u32 HSD_Rand();
typedef struct PoolEnt { s32 a; f32 *p; f32 x, y, z; } PoolEnt;
typedef struct Obj88 { u8 pad[0x10]; u8 *m10; } Obj88;
typedef struct Obj90 { u8 pad0[0x20]; u8 *m20; u8 pad24[6]; u16 m2A; u8 pad2C[0x5C]; Obj88 *m88; u8 pad8c[4]; PoolEnt *m90; } Obj90;
typedef struct GSt { s32 pad0[4]; s32 f10; u8 pad14[0x40]; s32 f54; } GSt;
extern GSt lbl_801AAFF8;
extern f32 lbl_802013A8;
typedef struct BndA { u8 p0[0x30]; f32 f30; u8 p34[0x10]; f32 f44; } BndA;
typedef struct BndB { u8 p0[0x154]; f32 f154; } BndB;
typedef struct BndD { u8 p0[0x28]; f32 *f28; } BndD;
typedef struct BndC { u8 p0[0x20]; u8 *f20; u8 p24[0x64]; BndD *f88; u8 p8c[4]; f32 *f90; } BndC;
extern s32 GObj_Create(s32, s32, s32);
extern void fn_801631CC(s32, s32, s32);
extern char lbl_801A8760[];
extern int fn_80007870();
s32 *fn_80007F88(s32, void *, s32);
extern void fn_800C9700(void);
void fn_800C9660(void);
typedef struct { int pad; int state; } St588;
extern u8 lbl_801A8D78[];
extern s16 lbl_801AA1F8[];
void *memset(void *, int, unsigned long);
void fn_800077F8();
int fn_80007870();
s32 *fn_80007F88(s32 arg0, void *arg1, s32 arg2);
s32 fn_80008544(s32 arg0, s32 arg1, s32 arg2);
void fn_800085D0();
extern void fn_800077F8(void *, s32);
extern M2C_UNK GObj_InitUserData(void *, s32, void *, void *);
extern void *memset(void *, int, u32);
extern u32 HSD_Rand();
extern u32 HSD_Rand();
extern u8 lbl_8020000B;
extern void fn_800085D0();
extern s32 *fn_80007F88(s32, void *, s32);
void fn_800C9390(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 lbl_801FF828;
    extern s32 *lbl_801FF82C;
    extern char lbl_8019A860[];
    M2C_UNK fn_8016553C();
    M2C_UNK fn_80169FE4(s32);
    M2C_UNK psInitAppSRT(s32, s32);
    M2C_UNK fn_80166184(void *);
    M2C_UNK HSD_JObjSetSPtclCallback(void *);
    M2C_UNK HSD_JObjSetDPtclCallback(void *);
    M2C_UNK fn_8014D934(void *);
    M2C_UNK fn_8016C2C8();
    M2C_UNK fn_8016BBD8();
    M2C_UNK fn_80165EF0();
    M2C_UNK fn_800C9588();
    void *fn_80007F88(s32, void *, s32);
    void *memset(void *, s32, u32);
    lbl_801FF828 = 1;
    fn_8016553C();
    fn_80169FE4(arg1);
    psInitAppSRT(arg2, 0xA4);
    fn_80166184(lbl_8019A860);
    HSD_JObjSetSPtclCallback(fn_8016C2C8);
    HSD_JObjSetDPtclCallback(fn_8016BBD8);
    fn_8014D934(fn_80165EF0);
    lbl_801FF82C = fn_80007F88(0x10, fn_800C9588, 0x14);
    memset(lbl_801FF82C, 0, 0x14);
    lbl_801FF82C[0] = 1;
    lbl_801FF82C[1] = 0;
}

void fn_800C9458(char *arg0) {
    extern s32 lbl_801FF828;
    extern void psDispParticles(int, int);
    if (lbl_801FF828 != 0 && (*(unsigned long long *)(arg0 + 0x20) & 0x40000000ULL) != 0) {
        psDispParticles(0xFFFF, 0);
        psDispParticles(0xFFFF, 1);
        psDispParticles(0xFFFF, 2);
    }
}

void fn_800C94D8(void) {
    extern s32 lbl_801FF82C;
    M2C_UNK fn_800C9700(s32);
    M2C_UNK fn_80165D98();
    M2C_UNK fn_8016A2A4();
    M2C_UNK fn_8016569C();
    M2C_UNK fn_8016A07C();
    M2C_UNK fn_801705B0();
    fn_800C9700(lbl_801FF82C);
    fn_80165D98();
    fn_8016A2A4();
    fn_8016569C();
    fn_8016A07C();
    fn_801705B0();
}

extern void *lbl_801FCDC8[16];
void fn_80165CC0();
void fn_800C9510(u32 lo, u32 hi) {
    void *next;
    void *n;
    s32 i;
    for (i = 0; i < 16; i++) {
        n = lbl_801FCDC8[i];
        while (n != NULL) {
            u8 k = *(u8 *)((u8 *)n + 8);
            next = *(void **)n;
            if (k >= lo && k <= hi) {
                fn_80165CC0();
            }
            n = next;
        }
    }
}

s32 fn_800C9588(St588 *arg0, u32 arg1) {
    if (arg1 != 0) {
        if (arg1 & 1) {
            arg0->state = 0xF0;
            return 1;
        }
        if ((arg1 & 0x800) && *(s32 *)(lbl_801A8D78 + 0x58) == 0x3E9) {
            fn_800C9660();
            return 1;
        }
        return 0;
    }
    switch (arg0->state) {
    case 0:
        arg0->state = 1;
    case 1:
        if (lbl_801AA1F8[0] != 0) {
            return 0;
        }
        fn_80169EEC(0);
        fn_8016B984(0);
        break;
    case 0xF0:
    case 0xF1:
        fn_800C9700();
        break;
    }
    return 0;
}

extern void *lbl_801FCDC8[];
extern void *lbl_8020007C;
extern void fn_80165CC0();
extern void fn_8016A200();
extern void fn_800C9700(void);
void fn_800C9660(void) {
    void *next;
    s32 i;
    void *n;
    void *m;
    for (i = 0; i < 16; i++) {
        for (n = lbl_801FCDC8[i]; n != NULL; n = next) {
            next = *(void **)n;
            if (*((u8 *)n + 8) < 0x1C) {
                fn_80165CC0();
            }
        }
    }
    for (m = lbl_8020007C; m != NULL; m = next) {
        next = *(void **)m;
        if (*((u8 *)m + 0x18) < 0x1C) {
            fn_8016A200();
        }
    }
}

void fn_800C9700(void) {
    M2C_UNK fn_800085D0();
    extern s32 lbl_801FF828;
    if ((s32) lbl_801FF828 != 0) {
        fn_800085D0();
        lbl_801FF828 = 0;
    }
}

s32 fn_800C9734(Obj90 *arg0) {
    extern void **lbl_801FF838;
    void **pool = lbl_801FF838;
    void **head = (void **)*pool;
    PoolEnt *e;
    if (head == NULL) {
        e = NULL;
    } else {
        e = (PoolEnt *)(head + 1);
        *pool = *head;
    }
    if (e != NULL) {
        u8 *t;
        f32 *q;
        arg0->m90 = e;
        t = arg0->m20;
        t[0] = 0xE1;
        t[1] = 2;
        e->a = arg0->m2A;
        e->p = (f32 *)(arg0->m88->m10 + 0x44);
        q = e->p;
        e->x = q[3];
        e->y = q[7];
        e->z = q[11];
    }
    return 0;
}

s32 fn_800C97B4(Obj90 *arg0) {
    extern void **lbl_801FF838;
    void **pool;
    void **p;
    if (arg0->m90 != NULL) {
        pool = lbl_801FF838;
        p = (void **)((u8 *)arg0->m90 - 4);
        *p = *pool;
        *pool = p;
        arg0->m90 = NULL;
    }
    return 0;
}

s32 fn_800C97E4(BndC *a, u8 idx, f32 val) {
    if (a->f90 != NULL) {
        *(f32 *)((u8 *)a->f90 + idx) = val;
    }
    return 0;
}

s32 fn_800C9800(BndC *a) {
    u8 *q;
    a->f90 = a->f88->f28;
    q = a->f20;
    q[0] = 0xE1;
    q[1] = 4;
    return 0;
}

s32 fn_800C9828(BndA *a) {
    BndB *p = *(BndB **)((char *)&lbl_801AAFF8 + 0x668);
    f32 v;
    if (p == NULL) {
        v = lbl_802013A8;
    } else {
        v = p->f154;
    }
    if (a->f44 < v) {
        a->f44 = v;
        a->f30 = -a->f30;
    }
    return 0;
}

extern f32 lbl_802013A8;
s32 fn_800C986C(BndA *a) {
    BndB *p = *(BndB **)((char *)&lbl_801AAFF8 + 0x66c);
    f32 v;
    if (p == NULL) {
        v = lbl_802013A8;
    } else {
        v = p->f154;
    }
    if (a->f44 < v) {
        a->f44 = v;
        a->f30 = -a->f30;
    }
    return 0;
}

s32 fn_800C98B0(u8 *arg0) {
    u8 *p = *(u8 **)(arg0 + 0x90);
    f32 *m = *(f32 **)(p + 4);
    f32 *pos = (f32 *)(arg0 + 0x40);
    f32 *old = (f32 *)(p + 8);
    f32 cur[3];
    f32 d[3];
    f32 t;
    s32 i;
    cur[0] = m[3];
    cur[1] = m[7];
    cur[2] = m[11];
    t = (f32)*(u16 *)(arg0 + 0x2A) / (f32)*(s32 *)p;
    for (i = 0; i < 3; i++) {
        d[i] = cur[i] - old[i];
    }
    for (i = 0; i < 3; i++) {
        d[i] *= t;
    }
    for (i = 0; i < 3; i++) {
        pos[i] += d[i];
    }
    for (i = 0; i < 3; i++) {
        old[i] = cur[i];
    }
    return 0;
}

s32 fn_800C99C0(f32 *arg0) {
    u16 HSD_Rand();
    extern f32 lbl_802013C0;
    if (arg0[0x44 / 4] < arg0[0x90 / 4]) {
        if ((s32) (HSD_Rand() * 0x64) / 65536 < 0x28) {
            *(s32 *)(lbl_801A8D78 + 0x54) = 0;
            *(s32 *)(lbl_801A8D78 + 0x58) = 0x17;
            *(f32 *)(lbl_801A8D78 + 0x464) = lbl_802013C0;
            *(f32 *)(lbl_801A8D78 + 0xF60) = arg0[0x40 / 4];
            *(f32 *)(lbl_801A8D78 + 0xF64) = arg0[0x44 / 4];
            *(f32 *)(lbl_801A8D78 + 0xF68) = arg0[0x48 / 4];
            fn_80008544(0x10, 0x800, 1);
        }
        return -1;
    }
    return 0;
}

void fn_800C9A68(void) {

}

void fn_800C9A6C(void) {

}

void fn_800C9A70(void) {
    M2C_UNK fn_800C9390(M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK fn_800C9AD4();
    M2C_UNK fn_800C9C24();
    fn_800C9C24();
    fn_800C9390(0x4B0, 0x78, 0x78);
    fn_800C9AD4();
}

void fn_800C9AA4(void) {
    M2C_UNK fn_800C94D8();
    M2C_UNK fn_800C9D50();
    extern void *lbl_801FF830;
    HSD_GObjFree(M2C_FIELD(lbl_801FF830, s32 *, 4));
    fn_800C94D8();
    fn_800C9D50();
}

void fn_800C9AD4(void) {
    extern char lbl_8019A8F0[];
    extern char lbl_801A8760[];
    extern s32 *lbl_801FF830;
    extern u8 lbl_8020000B;
    s32 *a;
    s32 *b;
    s32 n;
    void *GObj_Create(s32, s32, s32);
    s32 HSD_CObjLoadDesc(void *);
    M2C_UNK fn_801631CC(void *, u8, s32);
    M2C_UNK GObj_SetupGXLinkMax(void *, void *, s32);
    M2C_UNK fn_800C9B9C();
    M2C_UNK fn_800C9BF8();
    void *fn_80007870(void *, s32);
    M2C_UNK GObj_InitUserData(void *, s32, void *, void *);
    void *memset(void *, s32, u32);
    a = GObj_Create(0xA06E, 0xA, 0);
    n = HSD_CObjLoadDesc(lbl_8019A8F0);
    fn_801631CC(a, lbl_8020000B, n);
    GObj_SetupGXLinkMax(a, fn_800C9B9C, 0xE);
    a[9] = 0;
    a[8] = 0x1000;
    b = fn_80007870(lbl_801A8760, 8);
    memset(b, 0, 8);
    b[1] = (s32)a;
    GObj_InitUserData(a, 0x14, fn_800C9BF8, b);
    lbl_801FF830 = b;
}

void fn_800C9B9C(void *arg0) {
    M2C_UNK HSD_StateInvalidate(M2C_UNK);
    s32 HSD_CObjSetCurrent(s32);
    M2C_UNK HSD_CObjEndCurrent();
    M2C_UNK fn_8016351C(void *, M2C_UNK);
    s32 temp_r31;
    s32 pad[2];

    temp_r31 = M2C_FIELD(arg0, s32 *, 0x28);
    HSD_StateInvalidate(-1);
    if (HSD_CObjSetCurrent(temp_r31) != 0) {
        fn_8016351C(arg0, 7);
        HSD_CObjEndCurrent();
    }
}

void fn_800C9BF8(s32 arg0) {
    extern char lbl_801A8760[];
    void fn_800077F8(void *, s32);
    fn_800077F8(lbl_801A8760, arg0);
}
