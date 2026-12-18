/* Functions from 0x80120860 to 0x80120B90, found by decomp-toolkit. */
#include "common.h"

typedef struct Node { struct Node *next; struct Node *prev; u32 key; } Node;
typedef struct List { char pad[0x1c]; Node *head; } List;

void fn_80120B1C(List *list, Node *n) {
    Node *cur = list->head;
    Node *prev = NULL;
    while (cur != NULL) {
        if (cur->key > n->key) {
            n->next = cur;
            n->prev = prev;
            if (prev != NULL) {
                prev->next = n;
            } else {
                list->head = n;
            }
            cur->prev = n;
            return;
        }
        prev = cur;
        cur = cur->next;
    }
    n->prev = prev;
    if (prev != NULL) {
        prev->next = n;
    } else {
        list->head = n;
    }
    n->next = NULL;
}
