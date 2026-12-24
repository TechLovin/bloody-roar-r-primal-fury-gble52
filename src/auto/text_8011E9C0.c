/* Functions from 0x8011E9C0 to 0x8011EB90. */
#include "common.h"

typedef struct LN { struct LN *next; struct LN *prev; u32 pad8; s32 key; u8 type; u8 idx; } LN;
typedef struct LE { char pad[0x30]; u8 b30; char pad31[7]; } LE;
typedef struct LH { char pad[0xE64]; LN *head[3]; char pad2[0x14E8 - 0xE70]; LE tbl[1]; } LH;
extern LH *lbl_801FFCA0;
extern LN *lbl_801FFCA4;

#pragma push
#pragma auto_inline on
#pragma inline_depth(2)
#pragma dont_inline on
void fn_8011E9C0(LH *h) {
    LN *z = 0;
    LH *h2 = (LH *)((u8 *)h + 4);
    LN *p;
    LN *q;
    if ((p = h->head[0]) != 0) {
        while ((q = p->next) != 0) p = q;
        if (lbl_801FFCA4 != 0) {
            p->next = lbl_801FFCA4;
            lbl_801FFCA4->prev = p;
        }
        lbl_801FFCA4 = h->head[0];
        h->head[0] = z;
    }
    if ((p = h->head[1]) != 0) {
        while ((q = p->next) != 0) p = q;
        if (lbl_801FFCA4 != 0) {
            p->next = lbl_801FFCA4;
            lbl_801FFCA4->prev = p;
        }
        lbl_801FFCA4 = h2->head[0];
        h2->head[0] = z;
    }
    if ((p = h->head[2]) != 0) {
        while ((q = p->next) != 0) p = q;
        if (lbl_801FFCA4 != 0) {
            p->next = lbl_801FFCA4;
            lbl_801FFCA4->prev = p;
        }
        lbl_801FFCA4 = h->head[2];
        h->head[2] = 0;
    }
}
#pragma pop

#pragma push
#pragma auto_inline on
#pragma inline_depth(2)
#pragma dont_inline on
LN *fn_8011EA9C(s32 arg0, u8 arg1) {
    LN *cur;
    LN *prev;
    LN *n;
    if ((n = lbl_801FFCA4) != 0) {
        if ((lbl_801FFCA4 = n->next) != 0) lbl_801FFCA4->prev = 0;
        n->key = arg0;
        n->type = arg1;
        prev = 0;
        n->idx = lbl_801FFCA0->tbl[arg1].b30;
        cur = lbl_801FFCA0->head[n->idx];
        while (cur != 0) {
            if (cur->key > n->key) {
                n->next = cur;
                n->prev = prev;
                if (prev != 0) prev->next = n;
                else lbl_801FFCA0->head[n->idx] = n;
                cur->prev = n;
                return n;
            }
            prev = cur;
            cur = cur->next;
        }
        n->prev = prev;
        if (prev != 0) prev->next = n;
        else lbl_801FFCA0->head[n->idx] = n;
        n->next = 0;
    }
    return n;
}
#pragma pop
