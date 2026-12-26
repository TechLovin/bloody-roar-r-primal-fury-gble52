/* MSL/logf.c: 0x800F0F64-0x800F10D0. Metrowerks C library; the file name is a GUESS. A file of its own: its constant pool
 * repeats a double of math.c. */
#include "common.h"
#include "MSL/float_tables.h"

struct LogCoef { f32 a, b; };
static const struct LogCoef coef = { -0.50000286f, 0.33332986f };
static const union { u32 u; f32 f; } nan = { 0x7FFFFFFF }, inf = { 0x7F800000 };

f32 logf(f32 x) {
    switch (*(s32 *)&x & 0x7F800000) {
    default: {
        f32 lo, hi;
        struct LogCoef c = coef;
        f32 r;
        s32 m;
        u32 bits;
        s32 e, idx;
        f32 d;
        bits = *(u32 *)&x;
        m = bits & 0x7FFFFF;
        e = (bits >> 23) - 0x7F;
        idx = (bits >> 16) & 0x7F;
        if ((bits & 0xFFFF) != 0) {
            *(u32 *)&lo = (bits & 0x7F0000) | 0x3F800000;
            *(u32 *)&hi = m | 0x3F800000;
            if (bits & 0x8000) {
                idx += 1;
                *(u32 *)&lo += 0x10000;
            }
            d = hi - lo;
            d *= recipTable[idx];
            r = d * d * (d * c.b + c.a);
            return 0.6931472f * (f32)e + lnTable[idx] + (d + r);
        }
        return 0.6931472f * (f32)e + lnTable[idx];
    }
    case 0x7F800000:
        if (*(s32 *)&x & 0x7FFFFF) return x;
        if (*(s32 *)&x & 0x80000000) return nan.f;
        return inf.f;
    case 0:
        return -inf.f;
    }
}
