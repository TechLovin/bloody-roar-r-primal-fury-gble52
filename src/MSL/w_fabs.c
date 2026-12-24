/* MSL/w_fabs.c: 0x800EF3BC-0x800EF3C4. Imported from Gauntlet Dark Legacy, source by sabishii-bit's decomp (MSL/w_fabs.c), names as in this project. */
#include <types.h>


#define __HI(x) (((s32*) &(x))[0])
#define __LO(x) (((u32*) &(x))[1])

double fabs(double x)
{
    return __fabs(x);
}
