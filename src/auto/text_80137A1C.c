// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

extern int OSDisableInterrupts(void);
extern int OSEnableInterrupts(void);
extern void (*lbl_801FFE20)(void);
extern volatile s32 lbl_801FFE28;
extern volatile u32 lbl_801FFE2C;
extern volatile u32 lbl_801FFE30;
void fn_80137A1C(void) {
    int en;
    lbl_801FFE28 = 1;
    if (lbl_801FFE2C != 0) {
        lbl_801FFE2C = 0;
        if (lbl_801FFE30 == 0) {
            lbl_801FFE30 = 1;
            en = OSEnableInterrupts();
            lbl_801FFE20();
            OSDisableInterrupts();
            lbl_801FFE30 = 0;
        }
    }
}
