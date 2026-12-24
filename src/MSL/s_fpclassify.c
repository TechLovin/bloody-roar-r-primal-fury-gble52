/* MSL/s_fpclassify.c: 0x800EFBFC-0x800EFC7C. Imported from Gauntlet Dark Legacy, source by sabishii-bit's decomp (MSL/s_fpclassify.c), names as in this project. */
#include <types.h>


#define __HI(x) (((s32*) &(x))[0])
#define __LO(x) (((u32*) &(x))[1])

int __fpclassifyd(double x)
{
    switch (__HI(x) & 0x7ff00000) {
    case 0x7ff00000:
        if ((__HI(x) & 0x000fffff) || ((s32) __LO(x) != 0)) {
            return 1;
        }
        return 2;
    case 0x00000000:
        if ((__HI(x) & 0x000fffff) || ((s32) __LO(x) != 0)) {
            return 5;
        }
        return 3;
    default:
        return 4;
    }
}
