/* Functions from 0x80123878 to 0x801239C8, found by decomp-toolkit. */
#include "common.h"

typedef struct LNode { struct LNode *next; struct LNode *prev; u8 pad8; u8 bucket; u16 padA; } LNode;
extern char lbl_801E1618[];
extern u8 lbl_801FFCC1;

void fn_80123878(LNode *arg0, s32 kind, u32 arg2, LNode **head) {
    u32 idx = (arg2 >> 8) + lbl_801FFCC1;
    u32 b = idx & 0x1F;
    LNode **base = (LNode **)(lbl_801E1618 + b * 12 + 0x240);
    LNode *node = arg0;
    switch (kind) {
    case 0:
        if (((u8 *)node)[9] != 0xFF) {
            if (((u8 *)node)[9] == b) return;
            if (node->next) node->next->prev = node->prev;
            if (node->prev) node->prev->next = node->next;
            else *(LNode **)(lbl_801E1618 + ((u8 *)node)[9] * 12 + 0x240) = node->next;
        }
        head = base;
        break;
    case 1:
        node = arg0 + 1;
        if (((u8 *)node)[9] != 0xFF) {
            if (((u8 *)node)[9] == b) return;
            if (node->next) node->next->prev = node->prev;
            if (node->prev) node->prev->next = node->next;
            else *(LNode **)(lbl_801E1618 + ((u8 *)node)[9] * 12 + 0x248) = node->next;
        }
        head = (LNode **)((char *)base + 8);
        break;
    case 2:
        node = arg0 + 2;
        if (((u8 *)node)[9] != 0xFF) return;
        head = (LNode **)((char *)base + 4);
        break;
    }
    ((u8 *)node)[9] = b;
    node->next = *head;
    if (*head) (*head)->prev = node;
    node->prev = 0;
    *head = node;
}
