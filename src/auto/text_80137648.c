/* Functions from 0x80137648 to 0x80137968, found by decomp-toolkit. */
#include "common.h"

typedef struct Node {
    struct Node *next;
    u32 size;
    u32 unk8;
    u32 unkC;
} Node;

typedef struct NodePool {
    u8 pad[0x280];
    Node nodes[64];
} NodePool;

extern NodePool lbl_801F7208;
extern Node lbl_801F7488[64];
extern s32 lbl_801FFE00;
extern s32 lbl_801FFE04;
extern s32 lbl_801FFE08;
extern Node *lbl_801FFE10;
extern Node *lbl_801FFE14;
extern Node *lbl_801FFE18;

void fn_80137648(s32 arg0, s32 arg1) {
    lbl_801FFE04 -= (arg1 + 0x1F) & 0xFFFFFFE0;
}

void fn_80137660(void) {
    s32 i;
    lbl_801FFE10 = NULL;
    lbl_801FFE14 = NULL;
    lbl_801FFE18 = lbl_801F7488;
    for (i = 0; i < 63; i++) {
        lbl_801F7488[i].next = &lbl_801F7488[i + 1];
    }
    lbl_801F7488[63].next = NULL;
    lbl_801FFE08 = lbl_801FFE00;
}

void fn_80137724(void) {

}

s32 fn_80137834(u8 arg0, u32 *arg1) {
    if (arg1 != NULL) {
        *arg1 = lbl_801F7488[arg0].unk8;
    }
    return lbl_801F7488[arg0].size;
}

void fn_8013786C(u8 arg0) {
    Node *node = &lbl_801F7488[arg0];
    Node *cur = lbl_801FFE10;
    Node *prev = NULL;
    Node *n;
    u32 min;
    u32 r;

    while (cur != NULL) {
        if (cur == node) {
            if (prev != NULL) {
                prev->next = node->next;
            } else {
                lbl_801FFE10 = node->next;
            }
            break;
        }
        prev = cur;
        cur = cur->next;
    }
    if (node->size == lbl_801FFE08) {
        min = -1;
        node->next = lbl_801FFE18;
        lbl_801FFE18 = node;
        for (n = lbl_801FFE10; n != NULL; n = n->next) {
            if (n->size <= min) {
                min = n->size;
            }
        }
        n = lbl_801FFE14;
        while (n != NULL) {
            Node *next = n->next;
            if (n->size < min) {
                lbl_801FFE14 = next;
                n->next = lbl_801FFE18;
                lbl_801FFE18 = n;
            }
            n = next;
        }
        if (min + 0x10000 != -1) {
            r = min;
        } else {
            r = lbl_801FFE00;
        }
        lbl_801FFE08 = r;
        return;
    }
    node->next = lbl_801FFE14;
    lbl_801FFE14 = node;
}

