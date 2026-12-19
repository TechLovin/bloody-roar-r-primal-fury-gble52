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
