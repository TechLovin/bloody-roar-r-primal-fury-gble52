/* Functions from 0x800EFEBC to 0x800EFEDC. */
#include "common.h"

f64 __ieee754_pow(f64 x, f64 y);

#pragma push
#pragma ppc_unroll_speculative on
void pow(void) {
    M2C_UNK __ieee754_pow();
    __ieee754_pow();
}
#pragma pop
