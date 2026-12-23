// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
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
extern f32 fn_800F073C(f32, f32);
extern void *fn_80137DF8(s32);

static inline void DelayInit(Delay *d, s32 n) {
    s32 m = n + 2;
    d->len = m * 4;
    d->buf = fn_80137DF8(m * 4);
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

s32 fn_80137F40(Reverb *rv, f32 f0, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5) {
    u8 i;
    u8 j;
    u8 k;
    s32 n;
    s32 *tp;
    s32 *tq;
    Delay *d;
    f32 *g;
    f32 z;
    f32 s;
    if (f0 < 0.0f || f0 > 1.0f || f1 < 0.01f || f1 > 10.0f || f2 < 0.0f || f2 > 1.0f ||
        f5 < 0.0f || f5 > 1.0f || f3 < 0.0f || f3 > 1.0f || f4 < 0.0f || f4 > 0.1f) {
        return 0;
    }
    memset(rv, 0, 0x1C4);
    z = 0.0f;
    s = 32000.0f * f1;
    n = 0;
    tp = lbl_801A5380;
    for (i = 0; i < 3; i++) {
        tq = lbl_801A5380;
        d = &rv->b[n];
        g = &rv->g[n];
        for (j = 0; j < 3; j++) {
            DelayInit(d, *tq);
            *g = fn_800F073C(10.0f, (f32)(*tq * -3) / s);
            tq++;
            g++;
            d++;
        }
        tq = lbl_801A5380;
        d = &rv->a[n];
        for (j = 0; j < 2; j++) {
            DelayInit(d, tq[3]);
            tq++;
            d++;
        }
        DelayInit(&rv->a[n + 2], tp[5]);
        rv->h[i] = z;
        n += 3;
        tp++;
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
            rv->bufs[k] = fn_80137DF8(rv->f1a4 * 4);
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
