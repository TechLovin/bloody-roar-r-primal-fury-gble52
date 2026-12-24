// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

extern s16 lbl_801FFD08, lbl_801FFD0A, lbl_801FFD0C, lbl_801FFD0E, lbl_801FFD10, lbl_801FFD12;
typedef struct { s16 a, b; } P80128CEC;
extern P80128CEC lbl_801E9930[];
extern void fn_80137004(void);
void fn_80128CEC(void) {
    s32 i;
    s32 j;
    lbl_801FFD08 = 0;
    lbl_801FFD0A = 0;
    lbl_801FFD0C = 0;
    lbl_801FFD0E = 0;
    lbl_801FFD12 = 0;
    lbl_801FFD10 = 0;
    for (i = 0, j = 0; i < 0x200; i++) {
        lbl_801E9930[i].a = 0;
        lbl_801E9930[i].b = 0;
    }
    fn_80137004();
}
