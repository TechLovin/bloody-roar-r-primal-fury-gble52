/* musyx/runtime/Delay/delay_fx.c: 0x80138D94-0x801391C8. MusyX, the sound library; file and function names from the public MusyX source (AxioDL/musyx), whose compiled code matches (docs/library_functions.tsv). */
#include "common.h"

typedef struct {
    u32 mod[3];
    u32 idx[3];
    s32 a[3];
    s32 b[3];
    s32 *buf[3];
} Fn80138D94Ctx;
void sndAuxCallbackDelay(u8 type, s32 **src, Fn80138D94Ctx *ctx) {
    s32 *d0, *d1, *d2;
    s32 *s0, *s1, *s2;
    s32 i;
    switch (type) {
    case 0:
        s0 = src[0];
        s1 = src[1];
        s2 = src[2];
        d0 = ctx->buf[0] + ctx->idx[0] * 160;
        d1 = ctx->buf[1] + ctx->idx[1] * 160;
        d2 = ctx->buf[2] + ctx->idx[2] * 160;
        for (i = 0; i < 160; i++) {
            s32 x = *d0;
            s32 y = *d1;
            s32 z = *d2;
            *d0 = *s0 + ((x * ctx->a[0]) >> 7);
            *d1 = *s1 + ((y * ctx->a[1]) >> 7);
            *d2 = *s2 + ((z * ctx->a[2]) >> 7);
            *s0 = (x * ctx->b[0]) >> 7;
            *s1 = (y * ctx->b[1]) >> 7;
            *s2 = (z * ctx->b[2]) >> 7;
            d0++; d1++; d2++;
            s0++; s1++; s2++;
        }
        ctx->idx[0] = (ctx->idx[0] + 1) % ctx->mod[0];
        ctx->idx[1] = (ctx->idx[1] + 1) % ctx->mod[1];
        ctx->idx[2] = (ctx->idx[2] + 1) % ctx->mod[2];
        break;
    case 1:
        break;
    }
}

typedef struct T {
    u32 w[3];
    u32 z[3];
    u32 x[3];
    u32 y[3];
    u32* buf[3];
    u32 h[3];
    u32 p[3];
    u32 q[3];
} T;
extern u32* salMalloc(u32);
int sndAuxCallbackUpdateSettingsDelay(T* t) {
    extern void sndAuxCallbackShutdownDelay(void*);
    u32 a, b;
    u32 i, j, k;
    u32 *p0, *p1, *p2;
    s32 pad[2];
    sndAuxCallbackShutdownDelay(t);
    t->w[0] = ((t->h[0] - 5) * 32 + 0x9F) / 160;
    t->z[0] = 0;
    t->x[0] = (t->p[0] << 7) / 100;
    t->y[0] = (t->q[0] << 7) / 100;
    t->w[1] = ((t->h[1] - 5) * 32 + 0x9F) / 160;
    t->z[1] = 0;
    t->x[1] = (t->p[1] << 7) / 100;
    t->y[1] = (t->q[1] << 7) / 100;
    t->w[2] = ((t->h[2] - 5) * 32 + 0x9F) / 160;
    t->z[2] = 0;
    t->x[2] = (t->p[2] << 7) / 100;
    t->y[2] = (t->q[2] << 7) / 100;
    t->buf[0] = salMalloc(t->w[0] * 0x280);
    t->buf[1] = salMalloc(t->w[1] * 0x280);
    t->buf[2] = salMalloc(t->w[2] * 0x280);
    p0 = t->buf[0]; p1 = t->buf[1]; p2 = t->buf[2];
    for (i = 0; i < t->w[0] * 0xA0; i++) *p0++ = 0;
    j = 0;
    a = j;
    for (; j < t->w[1] * 0xA0; j++) *p1++ = a;
    k = 0;
    b = k;
    for (; k < t->w[2] * 0xA0; k++) *p2++ = b;
    return 1;
}

void sndAuxCallbackPrepareDelay(void *arg0) {
    M2C_UNK sndAuxCallbackUpdateSettingsDelay();
    M2C_FIELD(arg0, s32 *, 0x30) = 0;
    sndAuxCallbackUpdateSettingsDelay();
}

extern void salFree(void *);
int sndAuxCallbackShutdownDelay(void **p) {
    if (p[0x30 / 4] != 0) {
        salFree(p[0x30 / 4]);
        salFree(p[0x34 / 4]);
        salFree(p[0x38 / 4]);
    }
    return 1;
}
