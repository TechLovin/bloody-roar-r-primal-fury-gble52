// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct Node {
    u8 pad0[0xC];
    struct Node *next;
    struct Node *prev;
    u8 pad14[0x24 - 0x14];
    u32 flags;
    u8 pad28[0xE8 - 0x28];
    u8 active;
    u8 unkE9;
    u8 idx;
} Node;

typedef struct ListSub {
    Node *head;
    u8 pad4[0xBC - 0x4C];
} ListSub;

typedef struct List {
    u8 pad0[0x48];
    union {
        Node *head;
        ListSub sub;
    };
} List;

extern List lbl_801EFB48[];
extern void fn_8013218C(Node *);

void fn_801320EC(Node *arg0, u8 arg1) {
    List *l;
    Node *h;
    if (arg0->active != 0) {
        fn_8013218C(arg0);
        arg0->flags |= 0x20;
    }
    arg0->unkE9 = 0;
    l = &lbl_801EFB48[arg1];
    h = l->head;
    arg0->next = h;
    if (h != NULL) {
        arg0->next->prev = arg0;
    }
    arg0->prev = NULL;
    l->head = arg0;
    arg0->active = 1;
    arg0->idx = arg1;
}
