/* Functions from 0x80137648 to 0x80137968, found by decomp-toolkit. */
#include "common.h"

typedef struct Node {
    struct Node *next;
    u32 size;
    u32 unk8;
    u32 unkC;
} Node;

extern Node lbl_801F7488[64];
extern s32 lbl_801FFE00;
extern s32 lbl_801FFE04;
extern s32 lbl_801FFE08;
extern Node *lbl_801FFE10;
extern Node *lbl_801FFE14;
extern Node *lbl_801FFE18;

void fn_80137648(s32 arg1) {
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

