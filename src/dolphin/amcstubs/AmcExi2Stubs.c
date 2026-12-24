/* dolphin/amcstubs/AmcExi2Stubs.c: 0x800F5970-0x800F59A0. Imported from Gauntlet Dark Legacy, source by sabishii-bit's decomp (dolphin/db/AmcExi2Stubs.c), names as in this project. */
/*
 * AmcExi2Stubs.c - AMC EXI2 stub library (Dolphin SDK).
 * Reference: melee extern/dolphin/src/dolphin/amcstubs/AmcExi2Stubs.c
 */
#include <dolphin/amcstubs/AmcExi2Stubs.h>

void EXI2_Init(volatile unsigned char** inputPendingPtrRef, AmcEXICallback monitorCallback)
{
}

void EXI2_EnableInterrupts(void)
{
}

int EXI2_Poll(void)
{
    return 0;
}

AmcExiError EXI2_ReadN(void* bytes, unsigned long length)
{
    return 0;
}

AmcExiError EXI2_WriteN(const void* bytes, unsigned long length)
{
    return 0;
}

void EXI2_Reserve(void)
{
}

void EXI2_Unreserve(void)
{
}

int AMC_IsStub(void)
{
    return 1;
}
