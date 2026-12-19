/* Functions from 0x80137160 to 0x80137184, found by decomp-toolkit. */
#include "common.h"

void fn_80137160(void) {

}

extern s32 lbl_801FFDF4;
extern s32 lbl_801FFDF8;
void fn_80137164(void *arg0) {
    typedef struct { s32 a; s32 b; } P8;
    *(P8 *)&lbl_801FFDF4 = *(P8 *)arg0;
}

void fn_80137178(void) {
    extern s32 lbl_801FFDB4;
    lbl_801FFDB4 = 0;
}

