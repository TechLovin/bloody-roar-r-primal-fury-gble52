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

typedef struct List {
    u8 pad0[0x48];
    Node *head;
    u8 pad4C[0xBC - 0x4C];
} List;

extern List lbl_801EFB48[];
extern void fn_8013218C(Node *);
