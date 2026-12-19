/* Functions from 0x80121B38 to 0x80121DE4, found by decomp-toolkit. */
#include "common.h"

typedef struct HEnt { struct HEnt *next; struct HEnt *prev; u8 state; u8 idx; u8 pad[0x1868 - 0xA]; } HEnt;
typedef struct PNode { struct PNode *next; struct PNode *prev; u8 pad[0xC]; } PNode;
typedef struct Pools { PNode nodes[0x100]; HEnt ents[8]; u16 fill[128]; } Pools;
extern Pools lbl_801D3DD8;
extern HEnt *lbl_801FFCB4;
extern s32 lbl_801FFCB8;
extern s32 lbl_801FFCBC;
extern PNode *lbl_801FFCA4;
extern s32 lbl_801FFCB0;
extern u32 lbl_801E1618[][16];
void fn_80121D68(u32 arg0, u8 arg1, u8 arg2) {
    u32 t;
    if (arg1 == 0xFF) {
        arg1 = 8;
    }
    t = arg0 * 8;
    lbl_801E1618[arg1][arg2] = (t * 0x600) / 240;
}

u32 fn_80121DB0(u8 *arg0) {
    u32 idx = arg0[0x122] == 0xFF ? 8 : arg0[0x122];
    return lbl_801E1618[idx][arg0[0x123]];
}
