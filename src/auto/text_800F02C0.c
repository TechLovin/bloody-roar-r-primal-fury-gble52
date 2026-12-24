/* Functions from 0x800F02C0 to 0x800F0344. */
#include "common.h"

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
