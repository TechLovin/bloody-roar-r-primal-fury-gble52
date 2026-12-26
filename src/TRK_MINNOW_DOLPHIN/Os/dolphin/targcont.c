/* TRK_MINNOW_DOLPHIN/Os/dolphin/targcont.c: 0x800F593C-0x800F5970. Split from src/auto/text_800DE928.c by address (file boundaries from sabishii-bit's Gauntlet decomp). */
#include "common.h"
void TRKSwapAndGo(void);
s32 TRKTargetContinue(void);
void TRKTargetSetStopped(s32 stop);
void TRKTargetSetStopped(s32 arg0);
void ReserveEXI2Port(void);
void UnreserveEXI2Port(void);
void TRKSwapAndGo(void);
s32 TRKTargetContinue(void) {
    TRKTargetSetStopped(0);
    UnreserveEXI2Port();
    TRKSwapAndGo();
    ReserveEXI2Port();
    return 0;
}
