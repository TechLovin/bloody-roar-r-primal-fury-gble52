/* MSL/trigf.c: 0x800F02C0-0x800F06AC. Imported from Gauntlet Dark Legacy, source by sabishii-bit's decomp (MSL/sincos.c), names as in this project. */
#include "common.h"
#include <types.h>

f32 cosf(void);
f32 sinf(f32 x);
#pragma push
#pragma ppc_unroll_speculative on
f32 tanf(f32 x) {
    f32 d = cosf();
    return sinf(x) / d;
}

#pragma pop
#pragma push
#pragma ppc_unroll_speculative on
f32 cosf(void) {
    f32 cos();
    return cos();
}

#pragma pop
#pragma push
#pragma ppc_unroll_speculative on
f32 sinf(f32 x) {
    f32 sin();
    return sin();
}

#pragma pop
/* MSL/trigf.c: 0x800F0344-0x800F06AC. Imported from Gauntlet Dark Legacy, source by sabishii-bit's decomp (MSL/sincos.c), names as in this project. */
/*
 * trigf.c - MSL float sin/cos (quadrant-table algorithm), named sin/cos
 * in this SDK vintage. Reference: melee MSL trigf.c.
 */
#define __HI(x) (((s32*) &(x))[0])
#define M_PI 3.141592653589793
f32 fabsf(f32 x);
static const f32 tmp_float[] = { 0.25f, 0.0232393741608f, 1.70555722434e-7f,
                                 1.86736494323e-11f };
f32 __four_over_pi_m1[] = { 0.0f, 0.0f, 0.0f, 0.0f };
/* In another file in this game (.rodata 0x8017AD80, after the tables of powf). */
extern f32 __sincos_on_quadrant[];
extern f32 __sincos_poly[];
f32 cos(f32 x)
{
    int n;
    f32 y;
    f32 ysq;
    f32 z;

    z = (2.0f / (f32) M_PI) * x;
    n = (__HI(x) & 0x80000000) ? (int) (z - 0.5f) : (int) (z + 0.5f);

    y = x - n * 2 + __four_over_pi_m1[0] * x + __four_over_pi_m1[1] * x +
        __four_over_pi_m1[2] * x + __four_over_pi_m1[3] * x;
    n &= 3;
    if (fabsf(y) < 3.45266983e-4f) {
        n <<= 1;
        return __sincos_on_quadrant[n + 1] - y * __sincos_on_quadrant[n];
    }

    ysq = y * y;
    if (n & 1) {
        n <<= 1;
        z = -((((__sincos_poly[1] * ysq + __sincos_poly[3]) * ysq +
                __sincos_poly[5]) *
                   ysq +
               __sincos_poly[7]) *
                  ysq +
              __sincos_poly[9]) *
            y;
        return z * __sincos_on_quadrant[n];
    } else {
        n <<= 1;
        z = (((__sincos_poly[0] * ysq + __sincos_poly[2]) * ysq +
              __sincos_poly[4]) *
                 ysq +
             __sincos_poly[6]) *
                ysq +
            __sincos_poly[8];
        return z * __sincos_on_quadrant[n + 1];
    }
}

f32 sin(f32 x)
{
    int n;
    f32 y;
    f32 ysq;
    f32 z;

    z = (2.0f / (f32) M_PI) * x;
    n = (__HI(x) & 0x80000000) ? (int) (z - 0.5f) : (int) (z + 0.5f);

    y = x - n * 2 + __four_over_pi_m1[0] * x + __four_over_pi_m1[1] * x +
        __four_over_pi_m1[2] * x + __four_over_pi_m1[3] * x;
    n &= 3;

    if (fabsf(y) < 3.45266983e-4f) {
        n <<= 1;
        return __sincos_on_quadrant[n] +
               (__sincos_on_quadrant[n + 1] * y * __sincos_poly[9]);
    }

    ysq = y * y;
    if (n & 1) {
        n <<= 1;
        z = (((__sincos_poly[0] * ysq + __sincos_poly[2]) * ysq +
              __sincos_poly[4]) *
                 ysq +
             __sincos_poly[6]) *
                ysq +
            __sincos_poly[8];

        return z * __sincos_on_quadrant[n];
    } else {
        n <<= 1;
        z = ((((__sincos_poly[1] * ysq + __sincos_poly[3]) * ysq +
               __sincos_poly[5]) *
                  ysq +
              __sincos_poly[7]) *
                 ysq +
             __sincos_poly[9]) *
            y;
        return z * __sincos_on_quadrant[n + 1];
    }
}

void __sinit_trigf_c(void)
{
    __four_over_pi_m1[0] = tmp_float[0];
    __four_over_pi_m1[1] = tmp_float[1];
    __four_over_pi_m1[2] = tmp_float[2];
    __four_over_pi_m1[3] = tmp_float[3];
}

__declspec(section ".ctors") void* const __sinit_trigf_c_reference = (void*) __sinit_trigf_c;
