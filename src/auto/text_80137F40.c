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

static void DelayInit(Delay *d, s32 n) {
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
