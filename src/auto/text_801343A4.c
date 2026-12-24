/* Functions from 0x801343A4 to 0x8013452C, found by decomp-toolkit. */
#include "common.h"

#pragma fp_contract off
void fn_801343A4(f32 *m, f32 *v, f32 *out) {
    out[0] = m[9] + (m[2] * v[2] + (m[0] * v[0] + m[1] * v[1]));
    out[1] = m[10] + (m[5] * v[2] + (m[3] * v[0] + m[4] * v[1]));
    out[2] = m[11] + (m[8] * v[2] + (m[6] * v[0] + m[7] * v[1]));
}
static inline f32 my_sqrtf(f32 *v) {
    extern f32 lbl_80201A28;
    extern f64 lbl_80201A30;
    extern f64 lbl_80201A38;
    f32 x = v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
    if (x > lbl_80201A28) {
        volatile f32 y;
        f64 r = __frsqrte(x);
        r = lbl_80201A30 * r * (lbl_80201A38 - ((f64) x * (r * r)));
        r = lbl_80201A30 * r * (lbl_80201A38 - ((f64) x * (r * r)));
        r = lbl_80201A30 * r * (lbl_80201A38 - ((f64) x * (r * r)));
        y = (f32) ((f64) x * r);
        return y;
    }
    return x;
}
void fn_80134450(f32 *v) {
    extern f32 lbl_80201A28;
    extern f64 lbl_80201A30;
    extern f64 lbl_80201A38;
    f32 d = v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
    f32 len = d;
    if (d > lbl_80201A28) {
        f32 y;
        f64 r = __frsqrte(d);
        r = lbl_80201A30 * r * (lbl_80201A38 - ((f64) d * (r * r)));
        r = lbl_80201A30 * r * (lbl_80201A38 - ((f64) d * (r * r)));
        r = lbl_80201A30 * r * (lbl_80201A38 - ((f64) d * (r * r)));
        y = (f32) ((f64) d * r);
        len = y;
    }
    v[0] = v[0] / len;
    v[1] = v[1] / len;
    v[2] = v[2] / len;
}

void fn_80134504(u8 a, u8 b, u32 c) {
    extern u32 lbl_801F6F48[][16];
    lbl_801F6F48[b][a] |= c;
}
