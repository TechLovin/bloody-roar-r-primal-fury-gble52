/* Functions from 0x8011FA7C to 0x8011FAE0, found by decomp-toolkit. */
#include "common.h"
typedef struct Node {
    struct Node *next;
    struct Node *prev;
    char state;
} Node;

extern Node *lbl_801FFCB8;
extern Node *lbl_801FFCBC;
void fn_8011FA7C(Node *n) {
    Node *h;
    if (n->prev != 0) {
        n->prev->next = n->next;
    } else {
        lbl_801FFCBC = n->next;
    }
    if (n->next != 0) {
        n->next->prev = n->prev;
    }
    h = lbl_801FFCB8;
    n->next = h;
    if (h != 0) {
        lbl_801FFCB8->prev = n;
    }
    n->prev = 0;
    lbl_801FFCB8 = n;
    n->state = 2;
}
