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

void fn_801330B0(void) {
    Node* n;
    for (n = lbl_801FFDE0; n != NULL; n = n->next) {
        if (!(n->flags & 0x80000000)) {
            if (n->a->id != 0xFF && n->b->id != 0xFF) {
                f32 s = n->scale;
                u8 r = 255.0f * s;
                n->col[1] = n->unk1C * s;
                n->col[2] = 0;
                n->col[0] = r;
                if (n->flags & 1) {
                    n->col[3] = n->b->id;
                    fn_80125520(n->a->id, n->col);
                } else {
                    n->col[3] = n->a->id;
                    fn_80125520(n->b->id, n->col);
                }
                n->flags |= 0x80000000;
            }
        } else {
            u8 r4 = n->a->id;
            if (r4 == 0xFF || n->b->id == 0xFF) {
                if ((r4 != 0xFF && r4 == n->unk1D) || (n->b->id != 0xFF && n->b->id == n->unk1D)) {
                    fn_80125540(n->unk1D, n->col);
                }
                n->flags &= 0x7FFFFFFF;
            } else {
                f32 s = n->scale;
                u8 r = 255.0f * s;
                n->col[1] = n->unk1C * s;
                n->col[2] = 0;
                n->col[0] = r;
            }
        }
    }
}
