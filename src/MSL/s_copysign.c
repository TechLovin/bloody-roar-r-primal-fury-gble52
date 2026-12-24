/* MSL/s_copysign.c: 0x800EFC7C-0x800EFCA8. Imported from Gauntlet Dark Legacy, source by sabishii-bit's decomp (MSL/s_copysign.c), names as in this project. */
#include <types.h>


#define __HI(x) (((s32*) &(x))[0])
#define __LO(x) (((u32*) &(x))[1])

double copysign(double x, double y)
{
    __HI(x) = (__HI(x) & 0x7fffffff) | (__HI(y) & 0x80000000);
    return x;
}
