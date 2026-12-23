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
    u32 i;
    Node *p = lbl_801F7488;
    lbl_801FFE10 = NULL;
    lbl_801FFE14 = NULL;
    lbl_801FFE18 = p;
    for (i = 1; i < 64; i++) {
        p[i - 1].next = &p[i];
    }
    p[i - 1].next = NULL;
    lbl_801FFE08 = lbl_801FFE00;
}

void fn_80137724(void) {

}

u8 fn_80137728(s32 arg0) {
    Node *cur = lbl_801FFE14;
    Node *best = NULL;
    Node *prev = NULL;
    u32 min = -1;
    u32 size = (arg0 + 0x1F) & 0xFFFFFFE0;

    while (cur != NULL) {
        if (cur->unkC == size) {
            best = cur;
            goto found;
        }
        if (cur->unkC > size && min > cur->unkC) {
            best = cur;
            min = cur->unkC;
        }
        prev = cur;
        cur = cur->next;
    }
found:
    if (best == NULL) {
        prev = lbl_801FFE18;
        if (prev != NULL && (u32)(lbl_801FFE08 - size) >= (u32)lbl_801FFE04) {
            best = prev;
            lbl_801FFE18 = prev->next;
            prev->unkC = size;
            prev->unk8 = size;
            lbl_801FFE08 -= size;
            prev->size = lbl_801FFE08;
            prev->next = lbl_801FFE10;
            lbl_801FFE10 = prev;
        }
    } else {
        if (prev != NULL) {
            prev->next = best->next;
        } else {
            lbl_801FFE14 = best->next;
        }
        best->unk8 = size;
        best->next = lbl_801FFE10;
        lbl_801FFE10 = best;
    }
    if (best == NULL) {
        return 0xFF;
    }
    return best - lbl_801F7488;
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
    u32 min;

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
        Node *n;
        min = -1;
        node->next = lbl_801FFE18;
        lbl_801FFE18 = node;
        for (n = lbl_801FFE10; n != NULL; n = n->next) {
            if (n->size <= min) {
                min = n->size;
            }
        }
        prev = lbl_801FFE14;
        while (prev != NULL) {
            cur = prev->next;
            if (prev->size < min) {
                lbl_801FFE14 = cur;
                prev->next = lbl_801FFE18;
                lbl_801FFE18 = prev;
            }
            prev = cur;
        }
        lbl_801FFE08 = (min + 0x10000 != 0xFFFF) ? min : lbl_801FFE00;
        return;
    }
    node->next = lbl_801FFE14;
    lbl_801FFE14 = node;
}

