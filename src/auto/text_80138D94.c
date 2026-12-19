/* Functions from 0x80138D94 to 0x80138F80, found by decomp-toolkit. */
#include "common.h"
typedef struct {
    u32 mod[3];
    u32 idx[3];
    s32 a[3];
    s32 b[3];
    s32 *buf[3];
} Fn80138D94Ctx;

void fn_80138D94(u8 type, s32 **src, Fn80138D94Ctx *ctx) {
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
