// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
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

extern void fn_8013917C(void*);
extern u32* fn_80137DF8(u32);
int fn_80138F80(T* t) {
    u32 a, b;
    u32 i, j, k;
    u32 *p0, *p1, *p2;
    s32 pad[2];
    fn_8013917C(t);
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
    t->buf[0] = fn_80137DF8(t->w[0] * 0x280);
    t->buf[1] = fn_80137DF8(t->w[1] * 0x280);
    t->buf[2] = fn_80137DF8(t->w[2] * 0x280);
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
