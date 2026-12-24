// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct Node {
    struct Node *next;
    u8 unk4[4];
    u8 unk8;
    u8 unk9;
} Node;

extern u8 *lbl_801FFCE8;
void fn_80123A98(Node **arg0, void (*arg1)()) {
    Node *p = *arg0;
    Node *next;
    while (p != NULL) {
        next = p->next;
        p->unk9 = 0xFF;
        p = (Node *)p->unk8;
        if (lbl_801FFCE8[(u32)p * 0x408 + 0x11C] == 0) {
            arg1();
        }
        p = next;
    }
    *arg0 = NULL;
}
