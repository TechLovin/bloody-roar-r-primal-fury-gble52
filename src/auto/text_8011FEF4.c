/* Functions from 0x8011FEF4 to 0x80120190, found by decomp-toolkit. */
#include "common.h"
typedef struct HNode { struct HNode *next; u8 pad4[5]; u8 idx; u8 padA[2]; u32 key; } HNode;
extern HNode *lbl_801FFCB8;
extern HNode *lbl_801FFCBC;
extern char lbl_801D3DD8[];

static inline s32 findHandle(u32 h) {
    HNode *p;
    u32 k = h & 0x7FFFFFFF;
    for (p = lbl_801FFCBC; p != 0; p = p->next) {
        if (p->key == k) return p->idx | (h & 0x80000000);
    }
    for (p = lbl_801FFCB8; p != 0; p = p->next) {
        if (p->key == k) return p->idx | (h & 0x80000000);
    }
    return -1;
}
