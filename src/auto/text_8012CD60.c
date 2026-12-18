/* Functions from 0x8012CD60 to 0x8012CFA0, found by decomp-toolkit. */
#include "common.h"

typedef struct Node {
    struct Node *next;
    struct Node *prev;
    u32 key;
    s32 val;
} Node;

extern u32 lbl_801FFD70;
extern Node *lbl_801FFD74;
extern Node *lbl_801FFD78;
extern u16 lbl_801FFD7C;
extern u8 lbl_801EE588[];

s32 fn_8012CD60(void *arg0) {
    M2C_FIELD(arg0, void **, 0xFC) = (void *) M2C_FIELD(arg0, void **, 0xF8);
    return M2C_FIELD(M2C_FIELD(arg0, void **, 0xF8), s32 *, 8);
}

extern u32 lbl_801FFD70;
extern Node *lbl_801FFD74;
extern Node *lbl_801FFD78;
extern u16 lbl_801FFD7C;
extern u8 lbl_801EE588[];
s32 fn_8012CE70(u32 key) {
    Node *n;
    if (key == -1) {
        return -1;
    }
    n = lbl_801FFD74;
    while (n != NULL) {
        if (n->key == key) {
            break;
        }
        if (n->key > key) {
            n = NULL;
            break;
        }
        n = n->next;
    }
    if (n != NULL) {
        return n->val;
    }
    return -1;
}

