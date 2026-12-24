/* Functions from 0x80125560 to 0x8012562C, found by decomp-toolkit. */
#include "common.h"

typedef struct { char pad[0x210]; u8 count; } Hdr;
typedef struct { char pad[8]; u8 flag; char pad2[0x57]; } Ent;

extern Hdr lbl_801E19D8;
extern Ent lbl_801E2730[];
extern u8 lbl_801FFD00;
extern u8 lbl_801FFD01;
extern s32 lbl_801FFD04;
#pragma peephole off
void fn_80125560(void) {
    int i;
    lbl_801FFD00 = 0;
    lbl_801FFD01 = 3;
    for (i = 0; i < lbl_801E19D8.count; i++) {
        lbl_801E2730[i].flag = 0;
    }
    lbl_801FFD04 = 0;
}
#pragma peephole reset
void fn_80125628(void) {

}
