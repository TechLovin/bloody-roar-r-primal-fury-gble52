/* Functions from 0x80123878 to 0x801239C8, found by decomp-toolkit. */
#include "common.h"

typedef struct LNode { struct LNode *next; struct LNode *prev; u8 pad8; u8 bucket; u16 padA; } LNode;
extern char lbl_801E1618[];
extern u8 lbl_801FFCC1;
typedef struct LBucket { LNode *h[3]; } LBucket;
typedef struct LTable { char pad[0x240]; LBucket b[32]; } LTable;

void fn_80123878(LNode *arg0, s32 kind, u32 arg2) {
    LNode **t = (LNode **)(lbl_801E1618 + 0x240);
    u32 idx = (arg2 >> 8) + lbl_801FFCC1;
    u32 b = idx & 0x1F;
    LNode **head;
    LNode **base = &t[b * 3];
    LNode *node;
    LNode *first;
    switch (kind) {
    case 0:
        node = arg0;
        if (node->bucket != 0xFF) {
            if (node->bucket == b) return;
            if (node->next) node->next->prev = node->prev;
            if (node->prev) node->prev->next = node->next;
            else t[node->bucket * 3] = node->next;
        }
        head = base;
        break;
    case 1:
        node = arg0 + 1;
        if (node->bucket != 0xFF) {
            if (node->bucket == b) return;
            if (node->next) node->next->prev = node->prev;
            if (node->prev) node->prev->next = node->next;
            else t[node->bucket * 3 + 2] = node->next;
        }
        head = base + 2;
        break;
    case 2:
        node = arg0 + 2;
        if (node->bucket != 0xFF) return;
        head = base + 1;
        break;
    }
    node->bucket = idx & 0x1F;
    first = *head;
    node->next = first;
    if (first) (*head)->prev = node;
    node->prev = 0;
    *head = node;
}
