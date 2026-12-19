// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct Ref {
    u8 pad[0x1c];
    u8 id;
} Ref;

typedef struct Node {
    struct Node* next;
    u8 pad4[0x10];
    f32 scale;
    u8 unk18[4];
    u8 unk1C;
    u8 unk1D;
    u8 pad1E[2];
    Ref* a;
    Ref* b;
    u32 flags;
    u8 pad2C[8];
    u8 col[4];
} Node;

extern Node* lbl_801FFDE0;
extern void fn_80125520(u8, void*);
extern void fn_80125540(u8, void*);
