/* MSL/s_ldexp.c: 0x800EFBDC-0x800EFBFC. Imported from Gauntlet Dark Legacy, source by sabishii-bit's decomp (MSL/s_ldexp.c), names as in this project. */
#include <types.h>


#define __HI(x) (((s32*) &(x))[0])
#define __LO(x) (((u32*) &(x))[1])

double scalbn(double x, int n);

double ldexp(double x, int n)
{
    return scalbn(x, n);
}
