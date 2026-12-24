/* dolphin/odenotstub/odenotstub.c: 0x800F6420-0x800F6428. Imported from Gauntlet Dark Legacy, source by sabishii-bit's decomp (dolphin/db/odemustubs.c), names as in this project. */
/*
 * odenotstub.c - Hu_IsStub returns FALSE: the real ODEMU driver (OdemuExi2) is linked.
 */
#include <dolphin/odenotstub/odenotstub.h>

int Hu_IsStub(void)
{
    return 0;
}
