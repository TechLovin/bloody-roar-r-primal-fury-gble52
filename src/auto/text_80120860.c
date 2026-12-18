/* Functions from 0x80120860 to 0x80120B90, found by decomp-toolkit. */
#include "common.h"

typedef struct Node { struct Node *next; struct Node *prev; u32 key; } Node;
typedef struct List { char pad[0x1c]; Node *head; } List;

static inline s16 sext(s16 v, int n) {
    return (s16)(v << n) >> n;
}

u8 *fn_80120860(u8 *p, s16 *a, s16 *b) {
    s16 t;
    int n;
    u8 c0 = p[0];
    u8 c1 = p[1];
    if (c0 == 0x80 && c1 == 0) {
        return NULL;
    }
    if (c0 & 0x80) {
        *a = ((c0 << 8) & 0x7F00) | c1;
        p += 2;
    } else {
        *a = c0;
        p += 1;
    }
    c0 = p[0];
    c1 = p[1];
    if (c0 & 0x80) {
        n = 1;
        t = ((c0 << 8) & 0x7F00) | c1;
        t <<= n;
        t >>= n;
        *b = t;
        p += 2;
    } else {
        n = 9;
        t = c0;
        t <<= n;
        t >>= n;
        *b = t;
        p += 1;
    }
    return p;
}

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
