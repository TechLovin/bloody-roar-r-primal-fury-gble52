/* musyx/runtime/StdReverb/reverb.c: 0x80137F40-0x80138D94. MusyX, the sound library; file and function names from the public MusyX source (AxioDL/musyx), whose compiled code matches (docs/library_functions.tsv). */
#include "common.h"

typedef struct Delay {
    s32 r;
    s32 w;
    s32 len;
    s32 *buf;
    f32 val;
} Delay;
typedef struct Reverb {
    Delay a[9];
    Delay b[9];
    f32 f168;
    f32 g[9];
    f32 h[3];
    f32 f19c;
    f32 f1a0;
    s32 f1a4;
    f32 f1a8;
    s32 *bufs[3];
    s32 *bufs2[3];
} Reverb;
extern s32 lbl_801A5380[];
extern f32 powf(f32, f32);
extern void *salMalloc(s32);
static inline void DelayInit(Delay *d, s32 n) {
    s32 m = n + 2;
    d->len = m * 4;
    d->buf = salMalloc(m * 4);
    memset(d->buf, 0, m * 4);
    d->val = 0.0f;
    d->w = d->r - (m >> 1) * 4;
    while (d->w < 0) {
        d->w += d->len;
    }
    d->r = 0;
    d->w = 0;
    d->w = d->r - n * 4;
    while (d->w < 0) {
        d->w += d->len;
    }
}

s32 ReverbHICreate(Reverb *rv, f32 f0, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5) {
    u8 i;
    u8 j;
    u8 k;
    s32 pad[2];
    f32 z;
    f32 s;
    if (f0 < 0.0f || f0 > 1.0f || f1 < 0.01f || f1 > 10.0f || f2 < 0.0f || f2 > 1.0f ||
        f5 < 0.0f || f5 > 1.0f || f3 < 0.0f || f3 > 1.0f || f4 < 0.0f || f4 > 0.1f) {
        return 0;
    }
    memset(rv, 0, 0x1C4);
    z = 0.0f;
    s = 32000.0f * f1;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            DelayInit(&rv->b[i * 3 + j], lbl_801A5380[j]);
            rv->g[i * 3 + j] = powf(10.0f, (f32)(lbl_801A5380[j] * -3) / s);
        }
        for (j = 0; j < 2; j++) {
            DelayInit(&rv->a[i * 3 + j], lbl_801A5380[j + 3]);
        }
        DelayInit(&rv->a[i * 3 + 2], lbl_801A5380[i + 5]);
        rv->h[i] = z;
    }
    rv->f168 = f0;
    rv->f19c = f2;
    rv->f1a8 = f5;
    rv->f1a0 = f3;
    if (rv->f1a0 < 0.05f) {
        rv->f1a0 = 0.05f;
    }
    rv->f1a0 = 1.0f - (0.05f + 0.8f * rv->f1a0);
    if (z != f4) {
        rv->f1a4 = (s32)(32000.0f * f4);
        for (k = 0; k < 3; k++) {
            rv->bufs[k] = salMalloc(rv->f1a4 * 4);
            memset(rv->bufs[k], 0, rv->f1a4 * 4);
            rv->bufs2[k] = rv->bufs[k];
        }
    } else {
        rv->f1a4 = 0;
        rv->bufs2[0] = 0;
        rv->bufs[0] = 0;
        rv->bufs2[1] = 0;
        rv->bufs2[2] = 0;
        rv->bufs[1] = 0;
        rv->bufs[2] = 0;
    }
    return 1;
}

extern f32 lbl_80201A58;
extern f32 lbl_80201A5C;
extern f32 lbl_80201A60;
extern f32 lbl_80201A64;
extern f32 lbl_80201A70;
extern f32 lbl_80201A74;
extern f32 lbl_80201A80;
extern void salFree(s32);
s32 ReverbHIModify(u8 *p, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f) {
    extern s32 ReverbHICreate(void *, f32, f32, f32, f32, f32, f32);
    u8 i;
    f32 t;
    if (a < lbl_80201A58 || a > lbl_80201A5C || b < lbl_80201A60 || b > lbl_80201A64
        || c < lbl_80201A58 || c > lbl_80201A5C || f < lbl_80201A58 || f > lbl_80201A5C
        || d < lbl_80201A58 || d > lbl_80201A5C || e < lbl_80201A58 || e > lbl_80201A80) {
        return 0;
    }
    *(f32 *)(p + 0x168) = a;
    *(f32 *)(p + 0x19C) = c;
    *(f32 *)(p + 0x1A8) = f;
    *(f32 *)(p + 0x1A0) = d;
    if (*(f32 *)(p + 0x1A0) < lbl_80201A70) {
        *(f32 *)(p + 0x1A0) = lbl_80201A70;
    }
    t = lbl_80201A74 * *(f32 *)(p + 0x1A0);
    *(f32 *)(p + 0x1A0) = lbl_80201A5C - (lbl_80201A70 + t);
    for (i = 0; i < 9; i++) {
        salFree(*(s32 *)(p + i * 0x14 + 0xC));
    }
    for (i = 0; i < 9; i++) {
        salFree(*(s32 *)(p + i * 0x14 + 0xC0));
    }
    if (*(s32 *)(p + 0x1A4) != 0) {
        for (i = 0; i < 3; i++) {
            salFree(*(s32 *)(p + i * 4 + 0x1AC));
        }
    }
    return ReverbHICreate(p, a, b, c, d, e, f);
}

typedef struct Rev80138790 {
    s32 i0, i1, lim0;
    u8 *buf0;
    f32 last0;
    s32 j0, j1, lim1;
    u8 *buf1;
    f32 last1;
    s32 k0, k1, lim2;
    u8 *buf2;
    f32 last2;
} Rev80138790;
typedef struct Obj80138790 {
    Rev80138790 b[3];
    u8 pad0xB4[0xB4];
    f32 unk168;
    f32 coef[3][3];
    f32 st[3];
    f32 unk19C;
    f32 unk1A0;
    s32 unk1A4;
    u8 pad1A8[4];
    f32 *start[3];
    f32 *cur[3];
} Obj80138790;
extern f32 lbl_80201A90;
extern f32 lbl_80201A94;
void HandleReverb(s32 *buf, Obj80138790 *o, s32 idx) {
    f32 k = o->unk168;
    f32 g = o->unk1A0;
    f32 mix = o->unk19C * lbl_80201A90;
    f32 inv = lbl_80201A90 - mix;
    Rev80138790 *a = (Rev80138790 *)((u8 *)o + 0xB4) + idx;
    Rev80138790 *b = &o->b[0] + idx;
    f32 c0 = o->coef[idx][0];
    f32 c1 = o->coef[idx][1];
    f32 c2 = o->coef[idx][2];
    f32 s = o->st[idx];
    s32 n = o->unk1A4;
    s32 ai0 = a->i0, ai1 = a->i1, aj0 = a->j0, aj1 = a->j1, ak0 = a->k0, ak1 = a->k1;
    f32 al0 = a->last0, al1 = a->last1, al2 = a->last2;
    s32 bi0 = b->i0, bi1 = b->i1, bj0 = b->j0, bj1 = b->j1, bk0 = b->k0, bk1 = b->k1;
    f32 bl0 = b->last0, bl1 = b->last1, bl2 = b->last2;
    s32 i;
    for (i = 0; i < 160; i++) {
        f32 in = (f32)buf[i];
        f32 x = in;
        f32 r, t, v, sum, y;
        if (n != 0) {
            f32 *p = o->cur[idx];
            x = *p;
            *p = in;
            p++;
            if (p == o->start[idx] + (n - 1)) {
                p = o->start[idx];
            }
            o->cur[idx] = p;
        }
        *(f32 *)(a->buf0 + ai0) = c0 * al0 + x;
        ai0 += 4;
        *(f32 *)(a->buf1 + aj0) = c1 * al1 + x;
        al0 = *(f32 *)(a->buf0 + ai1);
        ai1 += 4;
        al1 = *(f32 *)(a->buf1 + aj1);
        aj0 += 4;
        aj1 += 4;
        if (ai0 == a->lim0) ai0 = 0;
        if (ai1 == a->lim0) ai1 = 0;
        if (aj0 == a->lim1) aj0 = 0;
        if (aj1 == a->lim1) aj1 = 0;
        sum = al0 + al1;
        *(f32 *)(a->buf2 + ak0) = c2 * al2 + x;
        ak0 += 4;
        al2 = *(f32 *)(a->buf2 + ak1);
        ak1 += 4;
        sum += al2;
        if (ak0 == a->lim2) ak0 = 0;
        if (ak1 == a->lim2) ak1 = 0;

        v = k * bl0 + sum;
        *(f32 *)(b->buf0 + bi0) = v;
        bi0 += 4;
        t = bl0 - k * v;
        bl0 = *(f32 *)(b->buf0 + bi1);
        bi1 += 4;
        if (bi0 == b->lim0) bi0 = 0;
        if (bi1 == b->lim0) bi1 = 0;
        v = k * bl1 + t;
        *(f32 *)(b->buf1 + bj0) = v;
        bj0 += 4;
        t = bl1 - k * v;
        bl1 = *(f32 *)(b->buf1 + bj1);
        bj1 += 4;
        if (bj0 == b->lim1) bj0 = 0;
        if (bj1 == b->lim1) bj1 = 0;
        r = g * s + t * lbl_80201A94;
        v = k * bl2 + r;
        s = r;
        *(f32 *)(b->buf2 + bk0) = v;
        bk0 += 4;
        y = bl2 - k * v;
        bl2 = *(f32 *)(b->buf2 + bk1);
        bk1 += 4;
        if (bk0 == b->lim2) bk0 = 0;
        if (bk1 == b->lim2) bk1 = 0;
        buf[i] = (s32)(mix * y + inv * in);
    }
    a->i0 = ai0; a->i1 = ai1; a->j0 = aj0; a->j1 = aj1; a->k0 = ak0; a->k1 = ak1;
    a->last0 = al0; a->last1 = al1; a->last2 = al2;
    b->i0 = bi0; b->i1 = bi1; b->j0 = bj0; b->j1 = bj1; b->k0 = bk0; b->k1 = bk1;
    b->last0 = bl0; b->last1 = bl1; b->last2 = bl2;
    o->st[idx] = s;
}

#pragma push
typedef struct Obj80138C9C {
    u8 pad0[0x1A8];
    f32 unk1A8;
} Obj80138C9C;
extern f32 lbl_80201A98;
void DoCrossTalk(void *, void *, f32, f32);
#pragma optimization_level 1
void ReverbHICallback(void *arg0, void *arg1, void *arg2, Obj80138C9C *arg3) {
    extern void HandleReverb(void *, Obj80138C9C *, s32);
    u8 i;
    f32 k5C = lbl_80201A5C;
    f32 k98 = lbl_80201A98;
    f32 k58 = lbl_80201A58;
    for (i = 0; i < 3; i++) {
        switch (i) {
        case 0:
            if (k58 != arg3->unk1A8) {
                f32 t = k98 * arg3->unk1A8;
                DoCrossTalk(arg0, arg1, t, k5C - t);
            }
            HandleReverb(arg0, arg3, 0);
            break;
        case 1:
            HandleReverb(arg1, arg3, 1);
            break;
        case 2:
            HandleReverb(arg2, arg3, 2);
            break;
        }
    }
}

#pragma optimization_level reset
#pragma pop
