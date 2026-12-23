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
void fn_80121B38(void) {
    Pools *p = &lbl_801D3DD8;
    u16 *f;
    HEnt *e;
    u32 i;
    PNode *n;
    PNode *prev;
    lbl_801FFCBC = 0;
    lbl_801FFCB8 = 0;
    e = p->ents;
    f = p->fill;
    for (i = 0; i < 8; i++) {
        if (i == 0) {
            lbl_801FFCB4 = e;
            e->prev = 0;
        } else {
            e[-1].next = e;
            e->prev = ((Pools *)((u8 *)p + (i - 1) * 0x1868))->ents;
        }
        e->idx = i;
        e->state = 0;
        f[0] = 0xFFFF; f[1] = 0xFFFF; f[2] = 0xFFFF; f[3] = 0xFFFF;
        f[4] = 0xFFFF; f[5] = 0xFFFF; f[6] = 0xFFFF; f[7] = 0xFFFF;
        f[8] = 0xFFFF; f[9] = 0xFFFF; f[10] = 0xFFFF; f[11] = 0xFFFF;
        f[12] = 0xFFFF; f[13] = 0xFFFF; f[14] = 0xFFFF; f[15] = 0xFFFF;
        e++;
        f += 16;
    }
    p->ents[i - 1].next = 0;
    lbl_801FFCA4 = p->nodes;
    prev = 0;
    n = p->nodes;
    for (i = 0; i < 256; i++) {
        n->prev = prev;
        if (prev != 0) prev->next = n;
        prev = n;
        n++;
    }
    prev->next = 0;
    lbl_801FFCB0 = 0;
}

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
