/* Functions from 0x8012D65C to 0x8012D98C, found by decomp-toolkit. */
#include "common.h"

typedef struct { u8 a; u8 b; u16 c; } Ent_8012D65C;
typedef struct {
    u8 pad0[0x8C0];
    Ent_8012D65C ent[64];
    u8 head[0x100];
    u8 pad_AC0[0x400];
    Ent_8012D65C link[64];
} Tbl_8012D65C;
extern Tbl_8012D65C lbl_801EE588;
extern u8 lbl_801E19D8[];
extern u16 lbl_801FFD7C;
extern u8 lbl_801FFD7E;
extern u8 lbl_801FFD7F;
extern u8 lbl_801FFD80;
extern u8 lbl_801FFD81;

void fn_8012D65C(void) {
    u32 i;
    u32 j;
    u32 k;
    u8 n = lbl_801E19D8[0x210];
    lbl_801EE588.head[0] = 0;
    for (i = 0; i < n; i++) {
        lbl_801EE588.link[i].a = i - 1;
        lbl_801EE588.link[i].b = i + 1;
        lbl_801EE588.link[i].c = 1;
    }
    lbl_801EE588.link[0].a = 0xFF;
    lbl_801EE588.link[lbl_801E19D8[0x210] - 1].b = 0xFF;
    lbl_801FFD81 = 0;
    lbl_801FFD80 = lbl_801E19D8[0x210] - 1;
    for (j = 0; j < lbl_801E19D8[0x210]; j++) {
        lbl_801EE588.ent[j].c = 0;
    }
    for (k = 0; k < 0x100; k++) {
        lbl_801EE588.head[k] = 0xFF;
    }
    lbl_801FFD7F = 0;
    lbl_801FFD7C = 0xFFFF;
    lbl_801FFD7E = 0;
}
