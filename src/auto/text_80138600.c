/* Functions from 0x80138600 to 0x80138C9C, found by decomp-toolkit. */
#include "common.h"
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
void fn_80138790(s32 *buf, Obj80138790 *o, s32 idx) {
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
