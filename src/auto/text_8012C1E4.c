/* Functions from 0x8012C1E4 to 0x8012C288, found by decomp-toolkit. */
#include "common.h"

typedef struct QNode {
    u8 pad0[0x44];
    struct QNode *next;
    struct QNode *prev;
    u8 pad4C[0x98 - 0x4C];
    u64 key;
} QNode;

extern QNode *lbl_801FFD58;

void fn_8012C1E4(QNode *arg0) {
    QNode *cur;
    QNode *prev;
    QNode *tmp;
    prev = NULL;
    for (cur = lbl_801FFD58; cur != NULL && cur->key < arg0->key; cur = cur->next) {
        prev = cur;
    }
    if (cur == NULL) {
        if (prev == NULL) {
            lbl_801FFD58 = arg0;
            arg0->next = NULL;
            arg0->prev = NULL;
            return;
        }
        prev->next = arg0;
        arg0->prev = prev;
        arg0->next = NULL;
        return;
    }
    arg0->next = cur;
    tmp = cur->prev;
    arg0->prev = tmp;
    if (tmp != NULL) {
        cur->prev->next = arg0;
    } else {
        lbl_801FFD58 = arg0;
    }
    cur->prev = arg0;
}
