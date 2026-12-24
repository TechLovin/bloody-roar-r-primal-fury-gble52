/* MSL/w_pow.c: 0x800EFEBC-0x800EFEDC. Metrowerks C library. */
#include "common.h"

f64 __ieee754_pow(f64 x, f64 y);

#pragma push
#pragma ppc_unroll_speculative on
void pow(void) {
    M2C_UNK __ieee754_pow();
    __ieee754_pow();
}
#pragma pop
