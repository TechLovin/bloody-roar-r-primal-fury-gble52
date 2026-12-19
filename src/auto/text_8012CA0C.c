// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct LNode_8012CA0C { struct LNode_8012CA0C *next; struct LNode_8012CA0C *prev; s32 pad8; s32 c; } LNode_8012CA0C;
typedef struct { u8 pad[0xEC]; s32 ec; s32 f0; s32 f4; LNode_8012CA0C *f8; LNode_8012CA0C *fc; } Ent_8012CA0C;
typedef struct { u8 pad[0xEC]; s32 ec; s32 f0; u8 pad2[4]; LNode_8012CA0C *f8; LNode_8012CA0C *fc; u8 pad3[0x408 - 0x100]; } Slot_8012CA0C;
extern Slot_8012CA0C *lbl_801FFCE8;
extern LNode_8012CA0C *lbl_801FFD74;
extern LNode_8012CA0C *lbl_801FFD78;
extern void fn_8012DFCC(void *);
#define VALID_8012CA0C(x) ((u32)((x) + 0x10000) != 0xFFFF)
#define UNLINK_8012CA0C(f) \
    if ((f)->prev != NULL) { (f)->prev->next = (f)->next; } else { lbl_801FFD74 = (f)->next; } \
    if ((f)->next != NULL) { (f)->next->prev = (f)->prev; } \
    (f)->next = lbl_801FFD78; \
    if (lbl_801FFD78 != NULL) { lbl_801FFD78->prev = (f); } \
    (f)->prev = NULL; \
    lbl_801FFD78 = (f); \
    (f) = NULL;

void fn_8012CA0C(Ent_8012CA0C *e) {
    if (VALID_8012CA0C(e->f4)) {
        fn_8012DFCC(e);
        if (VALID_8012CA0C(e->f0)) {
            lbl_801FFCE8[(u8)e->f0].ec = e->ec;
            if (VALID_8012CA0C(e->ec)) {
                lbl_801FFCE8[(u8)e->ec].f0 = e->f0;
            }
            UNLINK_8012CA0C(e->f8)
        } else if (VALID_8012CA0C(e->ec)) {
            e->f8->c = e->ec;
            lbl_801FFCE8[(u8)e->ec].f0 = -1;
            lbl_801FFCE8[(u8)e->ec].fc = e->fc;
            if (e->f8 != e->fc) {
                UNLINK_8012CA0C(e->f8)
            }
            e->f8 = NULL;
            e->fc = NULL;
        } else if (e->f8 != e->fc) {
            UNLINK_8012CA0C(e->f8)
            UNLINK_8012CA0C(e->fc)
        } else {
            UNLINK_8012CA0C(e->f8)
            e->fc = NULL;
        }
    }
}
